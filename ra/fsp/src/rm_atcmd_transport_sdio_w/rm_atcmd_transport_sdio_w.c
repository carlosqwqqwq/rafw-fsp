/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "rm_atcmd_w_core.h"
#if (ATCMD_TRANSPORT_SDIO_W == 1)

 #include "r_sdemmc_w.h"
 #include "r_gpio_w.h"
 #include "rm_atcmd_transport_sdio_w.h"
 #include "FreeRTOS.h"
 #include "task.h"
 #include "semphr.h"
 #include "common_data.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Definitions of Open flag "ATSD" */
 #define ATCMD_SDIO_TRANSFER_SIZE        (SDEMMC_W_MAX_BLOCK_SIZE * 16 + 512)
 #define ATCMD_SDIO_INPUT_BUFFER_COUNT   (4)

 #define ATCMD_TRANSPORT_SDIO_W_OPEN     (0x41545344U)
 #define ATCMD_TRANSPORT_SDIO_W_CLOSE    (0x00U)
 #define AT_WAIT_TRANS_COMP_TIMEOUT_MS   (400)
 #define AT_WAIT_HOST_INIT_TIMEOUT_MS    (40)

 #define ESC_RESP_OK                     (0x20)
 #define ESC_RESP_ERR                    (0xFF)
 #define ESC_BUFF_OK                     (0x00000000)
 #define ESC_BUFF_ERR                    (0xFFFFFFFF)

 #define STR_LEN(x)                      (sizeof(x) - 1)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global variables (to be accessed by other files)
 **********************************************************************************************************************/
extern atcmd_transport_sdio_w_instance_ctrl_t g_atcmd_transport_ctrl;

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
sdmmc_device_t g_sdmmc_sdio_device;

atcmd_transport_w_api_t const g_atcmd_transport_on_sdio =
{
    .open                    = RM_ATCMD_TRANSPORT_SDIO_W_Open,
    .close                   = RM_ATCMD_TRANSPORT_SDIO_W_Close,
    .atCommandSendThreadSafe = RM_ATCMD_TRANSPORT_SDIO_W_AtCmdSendThreadSafe,
    .atCommandSend           = RM_ATCMD_TRANSPORT_SDIO_W_AtCmdSend,
    .giveMutex               = RM_ATCMD_TRANSPORT_SDIO_W_GiveMutex,
    .takeMutex               = RM_ATCMD_TRANSPORT_SDIO_W_TakeMutex,
    .bufferRecv              = RM_ATCMD_TRANSPORT_SDIO_W_BufferRecv,
    .statusGet               = RM_ATCMD_TRANSPORT_SDIO_W_StatusGet,
};

static volatile uint32_t  wr_data_status          = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
static bsp_io_port_pin_t  gs_trigger_gpio         = BSP_IO_PORT_00_PIN_00; /* Updated when Open() */
static uint32_t           gs_prev_send_len        = 0;
static volatile uint16_t  gs_rx_buffer_head       = 0; /*  Receive buffer head */
static volatile uint16_t  gs_rx_buffer_tail       = 0; /*  Receive buffer tail */
static volatile bool      gs_rx_paused            = false;
static volatile bool      gs_host_func1_enabled   = false;
static volatile fsp_err_t gs_tx_completion_result = FSP_SUCCESS;
static uint8_t            gs_response_header[ATCMD_SDIO_TRANSFER_HEADER_SIZE] = {0};
static uint8_t            gs_rx_buffer[ATCMD_SDIO_INPUT_BUFFER_COUNT][ATCMD_SDIO_TRANSFER_SIZE]
                          __attribute__((aligned(4)))                         = {0};
static uint8_t            gs_tx_buffer[ATCMD_W_RESP_LEN_MAX]
                          __attribute__((aligned(4)))                         = {0};
static uint16_t           gs_rx_buffer_len[ATCMD_SDIO_INPUT_BUFFER_COUNT]     = { };

void rm_atcmd_transport_sdio_w_cb(sdmmc_callback_args_t * p_args);

/***********************************************************************************************************************
 * Function Prototypes
 **********************************************************************************************************************/
void rm_atcmd_transport_sdio_w_cb (sdmmc_callback_args_t * p_args)
{
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = &g_atcmd_transport_ctrl;
    sdemmc_w_transfer_result_t result;

    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    BaseType_t xResult;

    if (p_args->event & SDMMC_EVENT_SDIO)
    {
        if (p_args->event & SDEMMC_W_PRIV_EVENT_SDIO_FN1_ENABLED)
        {
            gs_host_func1_enabled = true;

            xResult = xSemaphoreGiveFromISR(p_instance_ctrl->sdio_func1_en_sem,
                                            &xHigherPriorityTaskWoken);
            if (xResult == pdPASS)
            {
                portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            }
        }

        if (p_args->event & SDEMMC_W_PRIV_EVENT_SDIO_FN1_WR_OVR)
        {
            sdmmc_instance_t * p_sdio = p_instance_ctrl->sdio_instance_objects[0];
            uint32_t block            = ATCMD_SDIO_TRANSFER_SIZE / SDEMMC_W_MAX_BLOCK_SIZE;

            if (0 != (ATCMD_SDIO_TRANSFER_SIZE % SDEMMC_W_MAX_BLOCK_SIZE))
            {
                block = block + 1;
            }

            R_SDEMMC_W_ResultGet(p_sdio->p_ctrl, &result);
            gs_rx_buffer_len[gs_rx_buffer_head] = result.sdio_blk_size * result.sdio_blk_count;

            /* Wake up the processing task */
            xResult = xSemaphoreGiveFromISR(p_instance_ctrl->rx_sem, &xHigherPriorityTaskWoken);

            if (xResult != pdPASS)
            {
                gs_rx_paused = true; /* Unexpectedly full. Won't make a reservation next time. */
            }
            else
            {
                gs_rx_buffer_head = (gs_rx_buffer_head + 1U) % ATCMD_SDIO_INPUT_BUFFER_COUNT;

                if (ATCMD_SDIO_INPUT_BUFFER_COUNT == uxSemaphoreGetCountFromISR(p_instance_ctrl->rx_sem))
                {
                    gs_rx_paused = true;
                }
                else if (FSP_SUCCESS != p_sdio->p_api->readIoExt(p_sdio->p_ctrl,
                                                                 gs_rx_buffer[gs_rx_buffer_head],
                                                                 1,
                                                                 0,
                                                                 &block,
                                                                 SDMMC_IO_MODE_TRANSFER_BLOCK,
                                                                 SDMMC_IO_ADDRESS_MODE_FIXED))
                {
                    gs_rx_paused = true;
                }
            }

            if (xResult != pdFAIL)
            {
                portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            }
        }

        if (p_args->event & SDEMMC_W_PRIV_EVENT_SDIO_FN1_RD_OVR)
        {
            sdmmc_instance_t * p_sdio = p_instance_ctrl->sdio_instance_objects[0];

            if (ATCMD_TRANSPORT_SDIO_W_SEND_STAT_HDR == wr_data_status)
            {
                /* Send data via writeIoExt in callback after header transfer complete */
                bool      use_block     = (gs_prev_send_len > SDEMMC_W_MAX_BLOCK_SIZE);
                uint32_t  count         = use_block ?
                                            (gs_prev_send_len + SDEMMC_W_MAX_BLOCK_SIZE - 1) / SDEMMC_W_MAX_BLOCK_SIZE
                                            : gs_prev_send_len;
                uint32_t  transfer_mode = use_block ? SDMMC_IO_MODE_TRANSFER_BLOCK : SDMMC_IO_MODE_TRANSFER_BYTE;
                fsp_err_t err;

                wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_DATA;

                err = p_sdio->p_api->writeIoExt(p_sdio->p_ctrl,
                                                (uint8_t *) gs_tx_buffer,
                                                1,
                                                0,
                                                count,
                                                transfer_mode,
                                                SDMMC_IO_ADDRESS_MODE_FIXED);
                if (FSP_SUCCESS != err)
                {
                    wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
                }
                gs_tx_completion_result = err;

                xResult = xSemaphoreGiveFromISR(p_instance_ctrl->sdio_write_sem, &xHigherPriorityTaskWoken);

                if (xResult == pdPASS)
                {
                    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
                }
            }
            else if (ATCMD_TRANSPORT_SDIO_W_SEND_STAT_DATA == wr_data_status)
            {
                wr_data_status          = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
                gs_tx_completion_result = FSP_SUCCESS;

                xResult = xSemaphoreGiveFromISR(p_instance_ctrl->sdio_write_sem, &xHigherPriorityTaskWoken);

                if (xResult == pdPASS)
                {
                    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
                }
            }
        }
    }

    if (p_args->event & SDEMMC_W_PRIV_EVENT_TRANSFER_ERROR)
    {
        if (ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE != wr_data_status)
        {
            wr_data_status          = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
            gs_tx_completion_result = FSP_ERR_ABORTED;

            xResult = xSemaphoreGiveFromISR(p_instance_ctrl->sdio_write_sem, &xHigherPriorityTaskWoken);
            if (xResult == pdPASS)
            {
                portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            }
        }
    }
}

static fsp_err_t wait_for_sdio_wr_transfer_complete (atcmd_transport_w_ctrl_t * p_ctrl)
{
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;

    if (pdTRUE != xSemaphoreTake(p_instance_ctrl->sdio_write_sem, pdMS_TO_TICKS(AT_WAIT_TRANS_COMP_TIMEOUT_MS)))
    {
        wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
        return FSP_ERR_TIMEOUT;
    }

    if (FSP_SUCCESS != gs_tx_completion_result)
    {
        wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
    }

    return gs_tx_completion_result;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_Open (atcmd_transport_w_ctrl_t            * p_ctrl,
                                          atcmd_transport_w_cfg_t const * const p_cfg)
{
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t          err    = FSP_SUCCESS;
    sdmmc_instance_t * p_sdio = NULL;
    atcmd_sdio_transport_w_extended_cfg_t const * p_transport_extended_cfg = NULL;
    uint32_t i;
    uint32_t block = ATCMD_SDIO_TRANSFER_SIZE / SDEMMC_W_MAX_BLOCK_SIZE;

    if (0 != (ATCMD_SDIO_TRANSFER_SIZE % SDEMMC_W_MAX_BLOCK_SIZE))
    {
        block = block + 1;
    }

#if (ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED == 1)
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ATCMD_TRANSPORT_SDIO_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
    FSP_ERROR_RETURN(NULL != p_cfg->p_extend, FSP_ERR_INVALID_ARGUMENT);
#endif

    p_transport_extended_cfg = (atcmd_sdio_transport_w_extended_cfg_t const *) p_cfg->p_extend;
    gs_host_func1_enabled    = false;
    
#if (ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED == 1)
    FSP_ERROR_RETURN(1U == p_transport_extended_cfg->num_sdios, FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(NULL != p_transport_extended_cfg->sdio_instances[0], FSP_ERR_INVALID_ARGUMENT);
#endif

    /* Update control structure from configuration values */
    p_instance_ctrl->p_cfg   = p_cfg;
    gs_rx_buffer_head        = 0;
    gs_rx_buffer_tail        = 0;
    gs_rx_paused             = false;

    for (i = 0; i < p_transport_extended_cfg->num_sdios; i++)
    {
        p_instance_ctrl->sdio_instance_objects[i] = (sdmmc_instance_t *) p_transport_extended_cfg->sdio_instances[i];
    }

    gs_trigger_gpio = p_transport_extended_cfg->gpio_pin;

    /* Open sdio port */
    p_instance_ctrl->tx_mutex = xSemaphoreCreateMutexStatic(&p_instance_ctrl->tx_mutex_data);
    p_instance_ctrl->rx_mutex = xSemaphoreCreateMutexStatic(&p_instance_ctrl->rx_mutex_data);
    p_instance_ctrl->rx_sem   = xSemaphoreCreateCountingStatic(ATCMD_SDIO_INPUT_BUFFER_COUNT,
                                                               0,
                                                               &p_instance_ctrl->rx_sem_data);

    p_instance_ctrl->sdio_write_sem    = xSemaphoreCreateBinaryStatic(&p_instance_ctrl->sdio_write_sem_data);
    p_instance_ctrl->sdio_func1_en_sem = xSemaphoreCreateBinaryStatic(&p_instance_ctrl->sdio_func1_en_sem_data);

    /* The GPIO register configuration in rm_atcmd_transport_sdio_w_iomux_setup has been moved to r_sdemmc_w. */
    p_sdio = p_instance_ctrl->sdio_instance_objects[0];

    err = p_sdio->p_api->open(p_sdio->p_ctrl, p_sdio->p_cfg);
    if (err != FSP_SUCCESS)
    {
        goto RM_ATCMD_TRANSPORT_SDIO_W_Open_error;
    }

    err = p_sdio->p_api->mediaInit(p_sdio->p_ctrl, &g_sdmmc_sdio_device);
    if (err != FSP_SUCCESS)
    {
        goto RM_ATCMD_TRANSPORT_SDIO_W_Open_error;
    }

    err = p_sdio->p_api->readIoExt(p_sdio->p_ctrl,
                                   gs_rx_buffer[gs_rx_buffer_head],
                                   1,
                                   0,
                                   &block,
                                   SDMMC_IO_MODE_TRANSFER_BLOCK,
                                   SDMMC_IO_ADDRESS_MODE_FIXED);
    if (err != FSP_SUCCESS)
    {
        goto RM_ATCMD_TRANSPORT_SDIO_W_Open_error;
    }

    R_BSP_PinWrite(gs_trigger_gpio, BSP_IO_LEVEL_HIGH);
    if (!gs_host_func1_enabled)
    {
        (void) xSemaphoreTake(p_instance_ctrl->sdio_func1_en_sem, pdMS_TO_TICKS(AT_WAIT_HOST_INIT_TIMEOUT_MS));
    }

    R_BSP_PinWrite(gs_trigger_gpio, BSP_IO_LEVEL_LOW);

    if (!gs_host_func1_enabled)
    {
        printf("SDIO Open: Function 1 enable not detected\r\n");
    }

    p_instance_ctrl->open = ATCMD_TRANSPORT_SDIO_W_OPEN;

    return FSP_SUCCESS;

RM_ATCMD_TRANSPORT_SDIO_W_Open_error:

    p_sdio->p_api->close(p_sdio->p_ctrl);

    vSemaphoreDelete(p_instance_ctrl->sdio_write_sem);
    vSemaphoreDelete(p_instance_ctrl->sdio_func1_en_sem);
    vSemaphoreDelete(p_instance_ctrl->rx_sem);
    vSemaphoreDelete(p_instance_ctrl->tx_mutex);
    vSemaphoreDelete(p_instance_ctrl->rx_mutex);

    return err;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_Close (atcmd_transport_w_ctrl_t * const p_ctrl)
{
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;
    sdmmc_instance_t * p_sdio = NULL;
    fsp_err_t err;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    FSP_ASSERT(p_instance_ctrl != NULL);
    FSP_ASSERT(p_instance_ctrl->sdio_instance_objects[0] != NULL);
    FSP_ERROR_RETURN(ATCMD_TRANSPORT_SDIO_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_sdio = p_instance_ctrl->sdio_instance_objects[0];

    /* Serialize shutdown with AtCmdSend before changing its lifecycle state. */
    xSemaphoreTake(p_instance_ctrl->tx_mutex, portMAX_DELAY);

    /* Reject new transfers before waking tasks that are blocked in the transport. */
    p_instance_ctrl->open = ATCMD_TRANSPORT_SDIO_W_CLOSE;

    /* tx_mutex excludes the header phase. Wait at most 300 ms for an active
     * DATA transfer, then continue shutdown even if its callback is absent. */
    if (ATCMD_TRANSPORT_SDIO_W_SEND_STAT_DATA == wr_data_status)
    {
        (void) xSemaphoreTake(p_instance_ctrl->sdio_write_sem, pdMS_TO_TICKS(AT_WAIT_TRANS_COMP_TIMEOUT_MS));
    }

    wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
    while (pdTRUE == xSemaphoreTake(p_instance_ctrl->sdio_write_sem, 0))
    {
        /* Discard completion notifications before a later Open(). */
    }

    /* Wake the BufferRecv call that owns rx_mutex and waits for input. */
    xSemaphoreGive(p_instance_ctrl->rx_sem);

    /* Keep both mutexes locked until SDIO is stopped. */
    xSemaphoreTake(p_instance_ctrl->rx_mutex, portMAX_DELAY);

    err = p_sdio->p_api->close(p_sdio->p_ctrl);

    xSemaphoreGive(p_instance_ctrl->rx_mutex);
    xSemaphoreGive(p_instance_ctrl->tx_mutex);

    vSemaphoreDelete(p_instance_ctrl->sdio_write_sem);
    vSemaphoreDelete(p_instance_ctrl->sdio_func1_en_sem);
    vSemaphoreDelete(p_instance_ctrl->rx_sem);
    vSemaphoreDelete(p_instance_ctrl->tx_mutex);
    vSemaphoreDelete(p_instance_ctrl->rx_mutex);

    return err;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_AtCmdSendThreadSafe (atcmd_transport_w_ctrl_t * const p_ctrl,
                                                         atcmd_transport_w_data_t       * p_at_cmd)
{
    FSP_PARAMETER_NOT_USED(p_at_cmd);
    fsp_err_t err = FSP_SUCCESS;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;

    FSP_ASSERT(p_instance_ctrl != NULL);
    FSP_ERROR_RETURN(ATCMD_TRANSPORT_SDIO_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    return err;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_AtCmdSend (atcmd_transport_w_ctrl_t * const p_ctrl,
                                               atcmd_transport_w_data_t       * p_at_cmd)
{
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t          err    = FSP_SUCCESS;
    sdmmc_instance_t * p_sdio = NULL;
    uint32_t           buff_address;
    uint16_t           buff_len;
    uint8_t            resp_id;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    FSP_ASSERT(p_instance_ctrl != NULL);
    FSP_ASSERT(p_instance_ctrl->sdio_instance_objects[0] != NULL);
    FSP_ASSERT(p_at_cmd != NULL);
    FSP_ASSERT(p_at_cmd->at_cmd_string_length != 0);
    FSP_ERROR_RETURN(p_at_cmd->at_cmd_string_length != 0, FSP_ERR_INVALID_SIZE);
    FSP_ERROR_RETURN(ATCMD_TRANSPORT_SDIO_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_sdio = p_instance_ctrl->sdio_instance_objects[0];

    xSemaphoreTake(p_instance_ctrl->tx_mutex, portMAX_DELAY);

    if (ATCMD_TRANSPORT_SDIO_W_OPEN != p_instance_ctrl->open)
    {
        xSemaphoreGive(p_instance_ctrl->tx_mutex);
        return FSP_ERR_NOT_OPEN;
    }

    if (ATCMD_TRANSPORT_SDIO_W_SEND_STAT_DATA == wr_data_status)
    {
        err = wait_for_sdio_wr_transfer_complete(p_ctrl);
        if (FSP_SUCCESS != err)
        {
            xSemaphoreGive(p_instance_ctrl->tx_mutex);
            return err;
        }
    }

    if (p_at_cmd->at_cmd_string_length > ATCMD_W_RESP_LEN_MAX)
    {
        p_at_cmd->at_cmd_string_length = ATCMD_W_RESP_LEN_MAX;
    }

    if ((gs_prev_send_len > p_at_cmd->at_cmd_string_length) && (gs_prev_send_len <= ATCMD_W_RESP_LEN_MAX))
    {
        memset(&gs_tx_buffer[p_at_cmd->at_cmd_string_length], 0x00, gs_prev_send_len - p_at_cmd->at_cmd_string_length);
    }

    memcpy(gs_tx_buffer, p_at_cmd->p_at_cmd_string, p_at_cmd->at_cmd_string_length);

    /* read response */
    if (AT_CMD_ESC_KEY_CHAR == gs_tx_buffer[0])
    {
        /* ESC OK */
        if (strncmp((char *) gs_tx_buffer, ATCMD_ESC_OK, STR_LEN(ATCMD_ESC_OK)) == 0)
        {
            resp_id      = ESC_RESP_OK;
            buff_address = ESC_BUFF_OK;
            memset(gs_tx_buffer, 0x00, p_at_cmd->at_cmd_string_length);
            p_at_cmd->at_cmd_string_length = STR_LEN("\r\nOK\r\n");
            strncpy((char *) gs_tx_buffer, "\r\nOK\r\n", p_at_cmd->at_cmd_string_length);
        }
        /* ESC ERROR */
        else if (strncmp((char *) gs_tx_buffer, ATCMD_ESC_ERROR, STR_LEN(ATCMD_ESC_ERROR)) == 0)
        {
            /* \e\r\nERROR:0x%0X\r\n */
            resp_id      = ESC_RESP_ERR;
            buff_address = ESC_BUFF_ERR;

            /* delete '\e' */
            memmove(gs_tx_buffer, gs_tx_buffer + 1, p_at_cmd->at_cmd_string_length - 1);
            gs_tx_buffer[p_at_cmd->at_cmd_string_length - 1] = '\0';
        }
        /* Others */
        else
        {
            buff_address = 0;
            resp_id      = ATCMD_SDIO_DEVICE_READ_RES;
        }

        buff_len = (uint16_t) p_at_cmd->at_cmd_string_length;

        gs_response_header[0] = (uint8_t) (buff_address & 0xFF);
        gs_response_header[1] = (uint8_t) ((buff_address >> 8) & 0xFF);
        gs_response_header[2] = (uint8_t) ((buff_address >> 16) & 0xFF);
        gs_response_header[3] = (uint8_t) ((buff_address >> 24) & 0xFF);
        gs_response_header[4] = (uint8_t) ((buff_len) & 0xFF);
        gs_response_header[5] = (uint8_t) ((buff_len >> 8) & 0xFF);
        gs_response_header[6] = resp_id;
        gs_response_header[7] = ATCMD_SDIO_DEVICE_PADDING;
    }
    else
    {
        /* AT */
        buff_address = 0;
        buff_len     = (uint16_t) p_at_cmd->at_cmd_string_length;

        resp_id = ATCMD_SDIO_DEVICE_READ_RES;

        gs_response_header[0] = (uint8_t) (buff_address & 0xFF);
        gs_response_header[1] = (uint8_t) ((buff_address >> 8) & 0xFF);
        gs_response_header[2] = (uint8_t) ((buff_address >> 16) & 0xFF);
        gs_response_header[3] = (uint8_t) ((buff_address >> 24) & 0xFF);
        gs_response_header[4] = (uint8_t) ((buff_len) & 0xFF);
        gs_response_header[5] = (uint8_t) ((buff_len >> 8) & 0xFF);
        gs_response_header[6] = resp_id;
        gs_response_header[7] = ATCMD_SDIO_DEVICE_PADDING;
    }

    while (pdTRUE == xSemaphoreTake(p_instance_ctrl->sdio_write_sem, 0))
    {
        /* To eliminate the possibility that interruption notifications from `Close()` or */
        /* completion notifications from the previous operation might remain. */
    }

    gs_prev_send_len        = p_at_cmd->at_cmd_string_length;
    gs_tx_completion_result = FSP_SUCCESS;
    wr_data_status          = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_HDR;

    err = p_sdio->p_api->writeIoExt(p_sdio->p_ctrl, (uint8_t *) gs_response_header, 1, 0,
                                    ATCMD_SDIO_TRANSFER_HEADER_SIZE,
                                    SDMMC_IO_MODE_TRANSFER_BYTE,
                                    SDMMC_IO_ADDRESS_MODE_FIXED);

    if (FSP_SUCCESS != err)
    {
        wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
        xSemaphoreGive(p_instance_ctrl->tx_mutex);

        return err;
    }

    /* Trigger GPIO interrupt line to high */
    R_BSP_PinWrite(gs_trigger_gpio, BSP_IO_LEVEL_HIGH);

    /* Wait only until the callback has started the data transfer. */
    err = wait_for_sdio_wr_transfer_complete(p_ctrl);

    /* Reset GPIO interrupt line to low (default value) */
    R_BSP_PinWrite(gs_trigger_gpio, BSP_IO_LEVEL_LOW);

    if (FSP_SUCCESS != err)
    {
        wr_data_status = ATCMD_TRANSPORT_SDIO_W_SEND_STAT_IDLE;
        xSemaphoreGive(p_instance_ctrl->tx_mutex);

        return err;
    }

    xSemaphoreGive(p_instance_ctrl->tx_mutex);

    return err;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_GiveMutex (atcmd_transport_w_ctrl_t * const p_ctrl, uint32_t mutex_flag)
{
    (void) mutex_flag;
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t err = FSP_SUCCESS;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    FSP_ASSERT(p_instance_ctrl != NULL);
#endif

    if (!p_instance_ctrl->open)
    {
        err = FSP_ERR_NOT_OPEN;
    }

    return err;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_TakeMutex (atcmd_transport_w_ctrl_t * const p_ctrl, uint32_t mutex_flag)
{
    (void) mutex_flag;
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t err = FSP_SUCCESS;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    FSP_ASSERT(p_instance_ctrl != NULL);
#endif

    if (!p_instance_ctrl->open)
    {
        err = FSP_ERR_NOT_OPEN;
    }

    return err;
}

fsp_err_t RM_ATCMD_TRANSPORT_SDIO_W_StatusGet (atcmd_transport_w_ctrl_t * const p_ctrl,
                                               atcmd_transport_w_status_t     * p_status)
{
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    FSP_ASSERT(p_instance_ctrl != NULL);
    FSP_ASSERT(p_status != NULL);
#endif

    p_status->open = (ATCMD_TRANSPORT_SDIO_W_OPEN == p_instance_ctrl->open);

    return FSP_SUCCESS;
}

size_t RM_ATCMD_TRANSPORT_SDIO_W_BufferRecv (atcmd_transport_w_ctrl_t * const p_ctrl,
                                             char                           * p_data,
                                             uint32_t                         length,
                                             uint32_t                         rx_timeout)
{
    size_t                                   recv_len        = 0;
    atcmd_transport_sdio_w_instance_ctrl_t * p_instance_ctrl = (atcmd_transport_sdio_w_instance_ctrl_t *) p_ctrl;

#if ATCMD_TRANSPORT_W_CFG_PARAM_CHECKING_ENABLED
    FSP_ERROR_RETURN(p_instance_ctrl != NULL, 0);
    FSP_ERROR_RETURN(p_data != NULL, 0);
    FSP_ERROR_RETURN(length != 0, 0);
    FSP_ERROR_RETURN(ATCMD_TRANSPORT_SDIO_W_OPEN == p_instance_ctrl->open, 0);
#endif

    /* Lock SDIO until the reception is complete */
    xSemaphoreTake(p_instance_ctrl->rx_mutex, portMAX_DELAY);

    if (ATCMD_TRANSPORT_SDIO_W_OPEN != p_instance_ctrl->open)
    {
        xSemaphoreGive(p_instance_ctrl->rx_mutex);

        return 0;
    }

    /* There is no buffered messages available. Wait for the external event */
    if (pdFALSE == xSemaphoreTake(p_instance_ctrl->rx_sem, rx_timeout))
    {
        /* RX waiting timeout. */
        xSemaphoreGive(p_instance_ctrl->rx_mutex);

        return 0;
    }

    if (ATCMD_TRANSPORT_SDIO_W_OPEN != p_instance_ctrl->open)
    {
        /* We've closed the transport from another thread - perform graceful exit. */
        xSemaphoreGive(p_instance_ctrl->rx_mutex);

        return 0;
    }

    recv_len = MIN(gs_rx_buffer_len[gs_rx_buffer_tail], length);
    memcpy((void *) p_data, gs_rx_buffer[gs_rx_buffer_tail], recv_len);

    /* Update read index */
    gs_rx_buffer_tail = (gs_rx_buffer_tail + 1) % ATCMD_SDIO_INPUT_BUFFER_COUNT;

    if (gs_rx_paused)
    {
        sdmmc_instance_t * p_sdio = p_instance_ctrl->sdio_instance_objects[0];
        uint32_t block = ATCMD_SDIO_TRANSFER_SIZE / SDEMMC_W_MAX_BLOCK_SIZE;

        if (0U != (ATCMD_SDIO_TRANSFER_SIZE % SDEMMC_W_MAX_BLOCK_SIZE))
        {
            block++;
        }

        if (FSP_SUCCESS == p_sdio->p_api->readIoExt(p_sdio->p_ctrl,
                                                    gs_rx_buffer[gs_rx_buffer_head],
                                                    1,
                                                    0,
                                                    &block,
                                                    SDMMC_IO_MODE_TRANSFER_BLOCK,
                                                    SDMMC_IO_ADDRESS_MODE_FIXED))
        {
            gs_rx_paused = false;
        }
    }

    /* SDIO is now available for other read requests */
    xSemaphoreGive(p_instance_ctrl->rx_mutex);

    return recv_len;
}

#endif                                 /* (ATCMD_TRANSPORT_SDIO_W == 1) */
