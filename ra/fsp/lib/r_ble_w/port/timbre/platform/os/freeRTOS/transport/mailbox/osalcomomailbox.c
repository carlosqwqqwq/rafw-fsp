/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "osalcom.h"

#undef PRINT_HCI_TO_CONSOLE
#if defined(PRINT_HCI_TO_CONSOLE)
 #include <stdarg.h>
extern void console_putsf(const char * p_format, ...);

#endif

#include "hci_mbox_hci_defs.h"
#include "hci_mailbox.h"

#include "FreeRTOS.h"
#include "task.h"
#include "bsp_cmac.h"
#include "sdk_defs.h"

/**************************************************************************************************
 *  Defines
 **************************************************************************************************/
#define NOTIF_RX_DONE        0x00000002
#define NOTIF_CLOSE          0x00000004

#define DEBUG_HCI_PACKETS    0

#define EVENT_CMAC_READY     (1UL << 1UL)
#define EVENT_COM_WRITE      (1UL << 2UL)

// These are macros to help with debugging
#define STATS

// #define BYPASS_LE_ENCRYPT_CMD

#if defined(BYPASS_LE_ENCRYPT_CMD)
const uint8_t response[] =
{
    0x04, 0x0e, 0x14, 0x01, 0x17, 0x20, 0x00, 0x2e, 0x2b, 0x34, 0xca, 0x59, 0xfa, 0x4c, 0x88, 0x3b, 0x2c, 0x8a, 0xef,
    0xd4, 0x4b, 0xe9, 0x66
};
const uint8_t response2[] = {0x04, 0x0e, 0x04, 0x01, 0x35, 0x20, 0x00};
const uint8_t response3[] = {0x04, 0x0e, 0x04, 0x01, 0x38, 0x20, 0x00};
#endif

/**************************************************************************************************
 *  Structures
 **************************************************************************************************/
typedef struct
{
    osalThreadFunction_t threadFunction;
    void               * data;
    TaskHandle_t         threadHandle;
} osalThreadContext_t;

#if defined(STATS)
typedef struct
{
    volatile uint32_t hci_packets_sent;
    volatile uint32_t hci_packets_received;
    volatile uint32_t hci_packets_delivered_to_upper_layer;
} stats_t;
#endif

/**************************************************************************************************
 *  Tables
 **************************************************************************************************/

/**************************************************************************************************
 *  Static local variables
 **************************************************************************************************/

/* Variables for Generic MultiPort */
static osalThreadContext_t * osalcom_task;

static uint8_t osalcom_buffer[1024];

static osalComCallback_t osalcom_callback;

static uint8_t cmac_ready_bytes = 0;

static osalEvent_t osalComWriteEvent = NULL;
static osalEvent_t cmacReadyEvent    = NULL;

#if defined(STATS)
stats_t stats = {0, 0, 0};
#endif

#if defined(PRINT_HCI_TO_CONSOLE)
static char hci_print_buffer[1024];
#endif

/**************************************************************************************************
 *  Internal functions
 **************************************************************************************************/

static void mailbox_write_completed_cb(uint8_t status);
static void mailbox_read_cb(uint8_t status);
static void hci_shim_read_complete_cb(const uint8_t * hci_pkt, uint16_t pkt_len);
static void cmac_start(void);

static void cmac_start (void)
{
    extern cmac_irq_ctx_t cmac_irq_ctx;

    /* Freeze both watchdogs. */
    GPREG->SET_FREEZE_REG_b.FRZ_CMAC_WDOG = 1;
    GPREG->SET_FREEZE_REG_b.FRZ_SYS_WDOG  = 1;

    /* Start CMAC. */
    bsp_cmac_start();

    /* Enable interrupts. */
    bsp_cmac_cmac2sys_enable(&cmac_irq_ctx);

    uint32_t ms_timeout = 100;

    while ((false == bsp_cmac_is_active()) && ms_timeout)
    {
        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
        ms_timeout--;
    }

    ASSERT_ERROR(ms_timeout);
    R_BSP_SoftwareDelay(200, BSP_DELAY_UNITS_MILLISECONDS);
}

static void mailbox_write_completed_cb (uint8_t status)
{
    (void) status;

    ASSERT_ERROR(osalComWriteEvent != NULL);

    // At this point the original code was checking if the event is signaled
    // from an interrupt or not.However the OsalSetEvent code already checks
    // if this is the case or not.
    (void) OsalSetEvent(osalComWriteEvent, EVENT_COM_WRITE);
}

__attribute__((unused)) static void mailbox_read_cb (uint8_t status)
{
    (void) status;

    // OS_TASK_NOTIFY_FROM_ISR(osalcom_task, NOTIF_RX_DONE, OS_NOTIFY_SET_BITS);
    return;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (xPortIsInsideInterrupt())
    {
        xTaskNotifyFromISR(osalcom_task->threadHandle, NOTIF_RX_DONE, eSetBits, &xHigherPriorityTaskWoken);
    }
    else
    {
        xTaskNotify(osalcom_task->threadHandle, NOTIF_RX_DONE, eSetBits);
    }
}

static uint16_t _rec_data_len = 0;

static void hci_shim_read_complete_cb (const uint8_t * hci_pkt, uint16_t pkt_len)
{
    (void) hci_pkt;
    _rec_data_len = pkt_len;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    // OS_TASK_NOTIFY_FROM_ISR(osalcom_task, NOTIF_RX_DONE, OS_NOTIFY_SET_BITS);
    if (xPortIsInsideInterrupt())
    {
        xTaskNotifyFromISR(osalcom_task->threadHandle, NOTIF_RX_DONE, eSetBits, &xHigherPriorityTaskWoken);
    }
    else
    {
        xTaskNotify(osalcom_task->threadHandle, NOTIF_RX_DONE, eSetBits);
    }
}

#if defined(BYPASS_LE_ENCRYPT_CMD)
static bool bypass_le_encrypt_cmd = false;
#endif

static void osalcomm_task_func (osalThread_t threadHandle, void * param)
{
    (void) threadHandle;
    (void) (param);
    static uint16_t dataLen;
    (void) cmac_ready_bytes;

    // Just notify that controller is ready
    (void) OsalSetEvent(cmacReadyEvent, EVENT_CMAC_READY);

    static uint8_t state = 0;

    // OS_TASK_NOTIFY(osalcom_task, NOTIF_RX_DONE, OS_NOTIFY_SET_BITS);

    xTaskNotify(osalcom_task->threadHandle, NOTIF_RX_DONE, eSetBits);

    while (true)
    {
        uint32_t notif;

        // OS_TASK_NOTIFY_WAIT(0, (unsigned) -1, &notif, OS_TASK_NOTIFY_FOREVER);
        xTaskNotifyWait(0, (unsigned) (-1), &notif, portMAX_DELAY);
#if (0)
        if (bypass_le_encrypt_cmd)
        {
            bypass_le_encrypt_cmd = false;
            state                 = 1;
        }
#endif
        if (notif & NOTIF_RX_DONE)
        {
            if (state == 1)
            {
                dataLen       = _rec_data_len;
                _rec_data_len = 0;
                ASSERT_ERROR(dataLen < sizeof(osalcom_buffer));
                ASSERT_ERROR(osalcom_callback != NULL);

#if defined(PRINT_HCI_TO_CONSOLE)
                console_putsf("C-->H:");
                memset(hci_print_buffer, (int) 0, sizeof(hci_print_buffer));
                for (int i = 0, n = 0; i < dataLen; i++)
                {
                    n += sprintf(hci_print_buffer + n, "%02X", osalcom_buffer[i]);
                }
                console_putsf("%s\r\n", hci_print_buffer);
#endif

                if (osalcom_callback)
                {
                    // Provide data to upper layer
                    osalcom_callback(dataLen, &osalcom_buffer[0]);
#if defined(STATS)
                    stats.hci_packets_delivered_to_upper_layer++;
#endif
                }

                state = 0;
            }

            if (state == 0)
            {
                // READ HCI event / ACL Rx packet
                hci_mbox_host_read(MBOX_PROTO_BT, (uint8_t *) &osalcom_buffer[0], hci_shim_read_complete_cb);
#if defined(STATS)
                stats.hci_packets_received++;
#endif
                state = 1;
            }
        }

        if (notif & NOTIF_CLOSE)
        {
            break;
        }
    }

    ASSERT_ERROR(0);
}

/**************************************************************************************************
 *  Public API functions
 **************************************************************************************************/

/*************************************************************************************************/

/*!
 *  \brief  Open the Specified Com port at the specified baud rate.  The port is described using
 *          the 'port' parameter or the 'portName', depending on the system needs.
 *
 *  \param  port        Port number to open (used on Windows platforms)
 *  \param  pPortName   Pointer to a character string that defines the device, (i.e. \dev\ttyS0)
 *  \param  baudRate    Baud Rate to use for the Port
 *  \param  callback    Function to call with data received on the Port
 *
 *  \return Result      Returns Zero on success or a negative number on failure.
 */

/*************************************************************************************************/
int OsalComOpen (uint8_t port, char * pPortName, uint32_t baudRate, osalComCallback_t callback)
{
    (void)port;      /* unused */
    (void)pPortName; /* unused */
    (void)baudRate;  /* unused */

    // Load and start CMAC
	cmac_start();

    // Initialize mailbox
    hci_mbox_host_init(MBOX_PROTO_BT, NULL);

    if (NULL == callback)
    {
        return OSAL_COM_ERROR_INVALID_PARAMETER;
    }

    cmacReadyEvent = OsalCreateEvent();
    if (NULL == cmacReadyEvent)
    {
        return OSAL_COM_ERROR_INSUFFICIENT_RESOURCES;
    }

    taskENTER_CRITICAL();

    // Note 1:
    // The taskENTER_CRITICAL/taskEXIT_CRITICAL were not part of the original Indium file that
    // was converted to this one. The problem here was that the task started execution before the
    // OsalCreateThread returned.Therefore the osalcom_task was NULL and the call to
    // xTaskNotify(osalcom_task,NOTIF_RX_DONE,eSetBits) in osalcomm_task_func hits an
    // assertion.

    // Note 2:
    // The return value of that is returned from the OsalCreateThread call is not a TaskHandle_t,
    // it is an OsalThreadContext_t.The TaskHandle_t can be retrieved by the struct
    osalcom_task = OsalCreateThread(osalThreadPriNormal, 768, osalcomm_task_func, NULL);
    if (NULL == osalcom_task)
    {
        OsalCloseEvent(cmacReadyEvent);

        return OSAL_COM_ERROR_INSUFFICIENT_RESOURCES;
    }

    taskEXIT_CRITICAL();
    osalcom_callback = callback;

    uint32_t event_flg = 0;

    (void) OsalWaitEvent(cmacReadyEvent, EVENT_CMAC_READY, &event_flg, TRUE, OSAL_TIMEOUT_INFINITE);

    // FIXME: This is a workaround for issue [BTIPDEV-4219].
    //        Delay the upper host a bit before sending the first HCI command to give CMAC enough time to initialize.
    //        A proper init synchronization mechanism will be implemented in the future.
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    return OSAL_COM_ERROR_SUCCESS;
}

#if 0
int OsalComOpenEx (uint8_t port, char * pPortName, uint32_t baudRate, uint8_t flags, osalComCallback_t callback)
{
    // The library calls OsalComOpen which in turn calls OsalComOpenEx
    // We do not need the call to OsalComOpenEx as everything should be handled by the library
    ASSERT_ERROR(0);

    return OsalComOpen(port, pPortName, baudRate, callback);
}

#endif

/*************************************************************************************************/

/*!
 *  \brief  Updates a COM port to the specified baud rate.
 *
 *  \param  portId    Port ID returned from a successful call to OsalComOpen()
 *  \param  baudRate  Baud rate to use.
 *
 *  \return Result  Zero upon success or a negative number upon failure.
 */

/*************************************************************************************************/
int OsalComUpdateBaud (int portId, uint32_t baudRate)
{
    (void)portId;   /* unused */
    (void)baudRate; /* unused */

    ASSERT_ERROR(0);

    return OSAL_COM_ERROR_INVALID_PARAMETER;
}

/*************************************************************************************************/

/*!
 *  \brief  Closes an open Port.
 *
 *  \param  portId    Port ID returned from a successful call to OsalComOpen().
 *
 *  \return None
 */

/*************************************************************************************************/
void OsalComClose (int portId)
{
    (void)portId; /* unused */
}

/*************************************************************************************************/

/*!
 *  \brief  Request a read operation from the specific port
 *
 *  \param  portId         Port ID returned from a successful call to OsalComOpen().
 *  \param  dataLength     Number of Bytes to read on the Port
 *  \param  dataPointer    Pointer to a buffer to receive the data the data
 *  \param  callback       Callback to call when the requested amount of data have been read.
 *
 *  \return None
 */

/*************************************************************************************************/

// This function is never called in SUotA

void OsalComRead (int portId, uint16_t dataLength, uint8_t * dataPtr, osalComReadCallback_t callback)
{
    (void)portId;     /* unused */
    (void)dataLength; /* unused */
    (void)dataPtr;    /* unused */
    (void)callback;   /* unused */

    /* Do nothing as we are providing every received byte by callback
     * from OsalComOpen function.Originally this functions was not used but
     * the api needs to be checked again.
     */
}

/*************************************************************************************************/

/*!
 *  \brief  Writes data to the Open Port
 *
 *  \param  portId         Port ID returned from a successful call to OsalComOpen().
 *  \param  dataLength     Number of Bytes to write on the Port
 *  \param  dataPointer    Pointer to a buffer that contains the data to write
 *
 *  \return Result         Returns the number of byte written on success or a negative number on
 *                         failure.
 */

/*************************************************************************************************/

int OsalComWrite (int portId, uint16_t dataLength, uint8_t * dataPtr)
{
    (void)portId; /* unused */

    if (osalComWriteEvent == NULL)
    {
        osalComWriteEvent = OsalCreateEvent();
        if (NULL == osalComWriteEvent)
        {
            return OSAL_COM_ERROR_INSUFFICIENT_RESOURCES;
        }
    }

#if defined(BYPASS_LE_ENCRYPT_CMD)
    if ((dataLength == 36) && (dataPtr[1] == 0x17) && (dataPtr[2] == 0x20))
    {
        bypass_le_encrypt_cmd = true;

        // hci_shim_read_complete_cb(response, sizeof(response));
        osalcom_callback(sizeof(response), response);

        return dataLength;
    }

 #if 0
    else if ((dataLength == 11) && (dataPtr[1] == 0x35) && (dataPtr[2] == 0x20))
    {
        bypass_le_encrypt_cmd = true;

        // hci_shim_read_complete_cb(response2, sizeof(response2));
        osalcom_callback(sizeof(response2), response2);

        return dataLength;
    }
    else if ((dataLength == 31) && (dataPtr[1] == 0x38) && (dataPtr[2] == 0x20))
    {
        bypass_le_encrypt_cmd = true;

        osalcom_callback(sizeof(response3), response3);

        // hci_shim_read_complete_cb(response3, sizeof(response3));
        return dataLength;
    }
 #endif
#endif

    uint8_t  pktBuf[2];
    uint8_t  hdrLen  = 0;
    uint16_t dataLen = 0;

    if (*dataPtr == HCI_CMD_TYPE)      // HCI_CMD
    {
        // [HCI_CMD_TYPE: 1byte] [HCI_CMD_OPCODE:2bytes] [HCI_CMD_LEN:1byte] [HCI_CMD_PARAM:n bytes]
        hdrLen  = HCI_CMD_HDR_LEN;
        dataLen = dataPtr[3];
    }
    else if (*dataPtr == HCI_ACL_TYPE) // HCI_ACL
    {
        hdrLen = HCI_ACL_HDR_LEN;
        dataLen = (uint16_t) (dataPtr[3] + (dataPtr[4] << 8));
    }
    else if (*dataPtr == HCI_ISO_TYPE) // HCI_ISO
    {
        hdrLen = HCI_ISO_HDR_LEN;
        dataLen = (uint16_t) (dataPtr[3] + (dataPtr[4] << 8));
    }
    /*else if (*dataPtr == HCI_SCO_TYPE) // HCI_SCO
     * {
     *      hdrLen  = HCI_SCO_HDR_LEN;
     *      dataLen = dataPtr[3];
     * }*/
    else
    {
        ASSERT_ERROR(0);
    }

    *((uint16_t*) pktBuf) = (uint16_t) (1 + hdrLen + dataLen);

    hci_mbox_host_write(MBOX_PROTO_BT, dataPtr, dataLength, mailbox_write_completed_cb);
#if defined(PRINT_HCI_TO_CONSOLE)
    console_putsf("H-->C:");
    memset(hci_print_buffer, (int) 0, sizeof(hci_print_buffer));
    for (int i = 0, n = 0; i < dataLength; i++)
    {
        n += sprintf(hci_print_buffer + n, "%02X", dataPtr[i]);
    }
    console_putsf("%s\r\n", hci_print_buffer);
#endif
#if defined(STATS)
    stats.hci_packets_sent++;
#endif

    uint32_t event_flg = 0;

    (void) OsalWaitEvent(osalComWriteEvent, EVENT_COM_WRITE, &event_flg, TRUE, OSAL_TIMEOUT_INFINITE);

    return dataLength;
}
