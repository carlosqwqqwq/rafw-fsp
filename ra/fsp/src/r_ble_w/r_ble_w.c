/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <string.h>
#include <stdlib.h>

#include "r_ble_api.h"

#include "fsp_common_api.h"

#if (BSP_CFG_RTOS == 1)
 #include "tx_api.h"
#elif (BSP_CFG_RTOS == 2)
 #include "FreeRTOS.h"
 #include "task.h"
 #if (BLE_CFG_SYNCHRONIZATION_TYPE == 0)
  #include "semphr.h"
 #else
  #include "event_groups.h"
 #endif
#endif

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#if (BSP_CFG_RTOS == 2)
 #if (BLE_CFG_SYNCHRONIZATION_TYPE == 1)
  #define BLE_EVENT_PATTERN    (0x0A0A)
 #endif
#endif

#define BLE_IN_ISR_FALSE       (0U)
#define BLE_IN_ISR_TRUE        (1U)

/***********************************************************************************************************************
 * Local Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global functions
 **********************************************************************************************************************/

void    r_ble_rf_control_error(uint32_t err_no);
uint8_t r_ble_rf_power_save_mode(void);
void    r_ble_get_device_unique_number(uint32_t * p_unique_number);

#if (BSP_CFG_RTOS == 1) || (BSP_CFG_RTOS == 2)
void    r_ble_wake_up_task(void * EventGroupHandle);
void    r_ble_wake_up_task_from_isr(void * EventGroupHandle);
uint8_t r_ble_is_in_isr(void);

#endif

/*** platform control functions added start ***/

void r_ble_rf_control_error (uint32_t err_no)
{
    FSP_PARAMETER_NOT_USED(err_no);
}

uint8_t r_ble_rf_power_save_mode (void)
{
    uint8_t ret = BLE_CFG_RF_DEEP_SLEEP_EN;

    return ret;
}

/*** platform control functions end ***/

void r_ble_get_device_unique_number (uint32_t * p_unique_number)
{
#ifdef BSP_FEATURE_BSP_UNIQUE_ID_POINTER
 #define BLE_DEV_UNIQUE_NUM    (BSP_FEATURE_BSP_UNIQUE_ID_POINTER)
#else                                  /* BSP_FEATURE_BSP_UNIQUE_ID_POINTER */
    static const uint32_t device_unique_number_value[4] = {0x12345678, 0x12345678, 0x12345678, 0x12345678};
 #define BLE_DEV_UNIQUE_NUM    (&device_unique_number_value[0])
#endif /* BSP_FEATURE_BSP_UNIQUE_ID_POINTER */

    uint32_t * p_unique_num;
    uint32_t   count;

    p_unique_num = (uint32_t *) BLE_DEV_UNIQUE_NUM;

    for (count = 0; count < 4; count++)
    {
        p_unique_number[count] = p_unique_num[count];
    }
}

#if (BSP_CFG_RTOS == 1)
void r_ble_wake_up_task (void * EventGroupHandle)
{
    if (NULL != EventGroupHandle)
    {
        tx_semaphore_put((TX_SEMAPHORE *) EventGroupHandle);
    }
}

void r_ble_wake_up_task_from_isr (void * EventGroupHandle)
{
    if (NULL != EventGroupHandle)
    {
        tx_semaphore_put((TX_SEMAPHORE *) EventGroupHandle);
    }
}

uint8_t r_ble_is_in_isr (void)
{
    return (TX_THREAD_GET_SYSTEM_STATE()) ? BLE_IN_ISR_TRUE : BLE_IN_ISR_FALSE;
}

#elif (BSP_CFG_RTOS == 2)
void r_ble_wake_up_task (void * EventGroupHandle)
{
 #if (BLE_CFG_SYNCHRONIZATION_TYPE == 0)

    /* Semaphore notifications */
    SemaphoreHandle_t semaphore_handle = (SemaphoreHandle_t) EventGroupHandle;

    if (NULL != EventGroupHandle)
    {
        xSemaphoreGive(semaphore_handle);
    }
 #else
    EventGroupHandle_t event_group_handle = (EventGroupHandle_t) EventGroupHandle;

    /* Event flag notifications */

    if (event_group_handle != NULL)
    {
        xEventGroupSetBits(event_group_handle, (EventBits_t) BLE_EVENT_PATTERN);
        portYIELD();
    }
 #endif
}

void r_ble_wake_up_task_from_isr (void * EventGroupHandle)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
 #if (BLE_CFG_SYNCHRONIZATION_TYPE == 0)

    /* Semaphore notifications */
    SemaphoreHandle_t semaphore_handle = (SemaphoreHandle_t) EventGroupHandle;

    if (NULL != EventGroupHandle)
    {
        xSemaphoreGiveFromISR(semaphore_handle, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
 #else

    /* Event flag notifications */
    EventGroupHandle_t event_group_handle = (EventGroupHandle_t) EventGroupHandle;

    if (event_group_handle != NULL)
    {
        xEventGroupSetBitsFromISR(event_group_handle, (EventBits_t) BLE_EVENT_PATTERN, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
 #endif
}

uint8_t r_ble_is_in_isr (void)
{
    return (xPortIsInsideInterrupt()) ? BLE_IN_ISR_TRUE : BLE_IN_ISR_FALSE;
}

#endif
