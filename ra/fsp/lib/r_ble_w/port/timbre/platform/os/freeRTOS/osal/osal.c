/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "osal.h"
#include "hal.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "timers.h"
#include "event_groups.h"

/**************************************************************************************************
*  Defines
**************************************************************************************************/
#ifndef DEBUG_PREFIX
   #define DEBUG_PREFIX            ""
#endif

#define DEBUG_MSG_MAX_LENGTH       256
#define MAX_DBG_DUMP_BYTES         0x2000
#define OSAL_DEFAULT_STACK_SIZE    (600)
/**************************************************************************************************
*  Structures
**************************************************************************************************/
/*! \brief Internal timer context type.
 */
typedef struct
{
  osalTimerFunction_t timerFunction;
  void               *data;
  TickType_t          delay;
  osalTimerType_t     type;
  bool_t              started;
  TimerHandle_t       timerHandle;
} osalTimerContext_t;

/*! \brief Internal thread context type.
 */
typedef struct
{
  osalThreadFunction_t threadFunction;
  void                *data;
  TaskHandle_t         threadHandle;
} osalThreadContext_t;

/*! \brief Internal event context type.
 */
typedef struct
{
  osalMutex_t EventMutex;
} osalEventContext_t;

#ifdef T2_FREERTOS
uint32_t SystemCoreClock = 100;
#endif

/**************************************************************************************************
*  Local Variables
**************************************************************************************************/
static uint8_t debugState = 0;

/**************************************************************************************************
*  Local Function Prototypes
**************************************************************************************************/
static void osalTimerCallback(TimerHandle_t xTimer);
static void osalThreadFunction(void *data);
static UBaseType_t osalConvertThreadPriority(osalThreadPriority_t priority);

/*! \brief OSAL Timer callback function. Adapts the OSAL timers to the platform timer by
 *         calling the OSAL timer handler function from the platform timer handler function.
 *
 * \param xTimer  TimerHandle_t structure that contains info for the timer
 *
 * \return        None
 */
static void osalTimerCallback(TimerHandle_t xTimer)
{
  osalTimerContext_t *context;

  context = (osalTimerContext_t *)pvTimerGetTimerID(xTimer);

  if(context)
  {
    if(context->type == osalTimerOneShot)
    {
      /* Flag one shot timers as stopped once they have fired. */
      context->started = FALSE;
    }

    if(context->timerFunction)
    {
      (*context->timerFunction)((osalTimer_t)context, context->data);
    }
  }
}

/*! \brief Internal utility function to reformat the native thread prototype to that
 *        of the osal prototype.
 *
 * \param data  Pointer to a osalThreadContext_t structure that contains info for
 *              the thread
 *
 * \return      None
 */
static void osalThreadFunction(void *data)
{
  osalThreadContext_t *context;

  context = (osalThreadContext_t *)data;

  /* Check the parameters.  */
  if(context)
  {
    if(context->threadFunction)
    {
      /* Call the thread function.  */
      (*context->threadFunction)((osalThread_t)context, context->data);
    }

    /* Free the context allocated in OsalCreateThread.  */
    OsalFree(context);
  }
}

/*! \brief Converts an OSAL priority to a OS-specific priority.
 *
 * \param priority  OSAL priority
 *
 * \return  OS-specific priority
 */
static UBaseType_t osalConvertThreadPriority(osalThreadPriority_t priority)
{
  UBaseType_t result;

  result = (UBaseType_t)priority;

  /* Floor to the maximum priority. */
  if(priority > configMAX_PRIORITIES)
  {
    result = (UBaseType_t)configMAX_PRIORITIES;
  }

  return(result);
}

/*! \brief Critical Section Entry.
 *
 *  \return None
 */
void OsalEnterCriticalSection(void)
{
  vPortEnterCritical();
}

/*! \brief Critical Section Exit
 *
 *  \return None
 */
void OsalExitCriticalSection(void)
{
  vPortExitCritical();
}

/*! \brief Allocates heap memory.
 *
 *  \param size Size of the memory to allocate.
 *
 *  \return Pointer to the memory allocated or NULL upon failure.
 */
void *OsalMalloc(size_t size)
{
  void *result;

  result = pvPortMalloc(size);

  return(result);
}

/*! \brief Frees heap memory.
 *
 *  \param ptr Pointer to the memory that was allocated in a call to
 *                OsalMalloc().
 */
void OsalFree(void *ptr)
{
  vPortFree(ptr);
}

/*! \brief Sets buffer entries to a value.
 *
 *  \param ptr   Pointer to the buffer to set.
 *  \param value Value to set the buffer to.
 *  \param num   Size of the buffer.
 *
 *  \return Pointer to the input buffer.
 */
void *OsalMemset(void *ptr, int value, size_t num)
{
  void *result;

  result = memset(ptr, value, num);

  return(result);
}

/*! \brief Copies data from one buffer to another.
 *
 *  \param dst Copy destination buffer.
 *  \param src Copy source buffer.
 *  \param num Size of the data to copy.
 *
 *  \return Pointer to the destination buffer.
 */
void *OsalMemcpy(void *dst, const void *src, size_t num)
{
  void *result;

  result = memcpy(dst, src, num);

  return(result);
}

/*! \brief Compares data between two buffers.
 *
 *  \param ptr1 Pointer to first buffer.
 *  \param ptr2 Pointer to second buffer.
 *  \param num  Size of the data to compare.
 *
 *  \return < 0 if the first non-matching byte has a lower value in ptr1 than in ptr2.
 *          > 0 if the first non-matching byte has a greater value in ptr1 than in ptr2.
 *          0 if the data in both buffers matches.
 */
int OsalMemcmp(const void *ptr1, const void *ptr2, size_t num)
{
  int result;

  result = memcmp(ptr1, ptr2, num);

  return(result);
}

/*! \brief Compares data between two buffers, case insensitive.
 *
 *  \param ptr1 Pointer to first buffer.
 *  \param ptr2 Pointer to second buffer.
 *  \param num  Size of the data to compare.
 *
 *  \return < 0 if the first non-matching byte has a lower value in ptr1 than in ptr2.
 *          > 0 if the first non-matching byte has a greater value in ptr1 than in ptr2.
 *          0 if the data in both buffers matches.
 */
int OsalMemicmp(const void *ptr1, const void *ptr2, size_t num)
{
  int            result = 0;
  int            ch1;
  int            ch2;
  unsigned char *p1 = (unsigned char *)ptr1;
  unsigned char *p2 = (unsigned char *)ptr2;

  while((num--) && (!result))
  {
    ch1 = (*p1 | 0x20);
    ch2 = (*p2 | 0x20);
    if(ch1 != ch2)
    {
      result = (ch1 < ch2) ? -1 : 1;
    }
    p1++;
    p2++;
  }

  return(result);
}

/*! \brief Creates a mutex.
 *  \note  Mutexes are required to be recursive to support re-entrant calls within the same thread.
 *
 *  \param owned Creates the mutex as owned if TRUE or unowned if FALSE.
 *
 *  \return Handle to the created mutex upon successor NULL upon failure.
 */
osalMutex_t OsalCreateMutex(bool_t owned)
{
  osalMutex_t result;

  /* Create the mutex.  */
  result = (osalMutex_t)xSemaphoreCreateRecursiveMutex();

  if((result != NULL) && (owned))
  {
    /* Take the mutex if needed.  */
    if(xSemaphoreTakeRecursive(result, portMAX_DELAY) == FALSE)
    {
      /* Destroy the mutex if we could not take it.  */
      vQueueDelete(result);
      result = NULL;
    }
  }

  return(result);
}

/*! \brief Creates the system critical section mutex.
 *
 *  \param owned Creates the mutex as owned if TRUE or unowned if FALSE.
 *
 *  \return Handle to the created mutex upon successor NULL upon failure.
 */
osalMutex_t OsalCreateMutexWsfCs(bool_t owned)
{
  return(OsalCreateMutex(owned));
}

/*! \brief Destroys a mutex.
 *
 *  \param mutex Handle to the mutex returned from OsalCreateMutex().
 */
void OsalCloseMutex(osalMutex_t mutex)
{
  /* Delete the mutex.  */
  vQueueDelete(mutex);
}

/*! \brief Destroys the system critical section mutex.
 *
 *  \param mutex Handle to the mutex returned from OsalCreateMutexWsfCs().
 */
void OsalCloseMutexWsfCs(osalMutex_t mutex)
{
  OsalCloseMutex(mutex);
}

/*! \brief Waits for ownership of a mutex.
 *
 *  \param mutex   Handle to the mutex returned from OsalCreateMutex().
 *  \param timeout Value in milliseconds to wait for the mutex or OSAL_TIMEOUT_INFINITE
 *                     to wait forever.
 *
 *  \return TRUE upon success or FALSE upon failure.
 */
bool_t OsalWaitMutex(osalMutex_t mutex, unsigned long timeout)
{
  bool_t     result = FALSE;
  TickType_t waitTime;

  if(mutex)
  {
    /* Set the FreeRTOS timeout value */
    waitTime = (TickType_t)((timeout == OSAL_TIMEOUT_INFINITE) ? portMAX_DELAY : (timeout / portTICK_PERIOD_MS));

    /* Take the mutex.  */
    result = (bool_t)xSemaphoreTakeRecursive(mutex, waitTime);
  }

  return(result);
}

/*! \brief Releases ownership of a mutex.
 *
 *  \param mutex Handle to the mutex returned from OsalCreateMutex().
 *
 *  \return TRUE upon success or FALSE upon failure.
 */
bool_t OsalReleaseMutex(osalMutex_t mutex)
{
  /* Release the mutex.  */
  return (bool_t)xSemaphoreGiveRecursive(mutex);
}

/*! \brief Get UTC Time.
 *
 *  \param utcTime   Pointer to a structure to receive the current UTC Time.
 *
 *  \return result      Zero on success or a negative number on failure
 */
int OsalGetUtcTime(osalTime_t *utcTime)
{
  utcTime->month  = 0;
  utcTime->day    = 1;
  utcTime->year   = 1970;
  utcTime->hour   = 0;
  utcTime->minute = 0;
  utcTime->second = 0;

  return(OSAL_STATUS_SUCCESS);
}

/*! \brief Performs a Delay.
 *
 *  \param milliSeconds  Number of Millisseconds to delay.
 *
 *  \return None
 */
void OsalDelay(unsigned long milliSeconds)
{
  vTaskDelay(milliSeconds / portTICK_PERIOD_MS);
}

/*! \brief Creates a timer.
 *
 *  \param delay         Timeout value in milliseconds.
 *  \param start         Start the timer in the running state.
 *  \param type          Periodic or one-shot timer.
 *  \param timerFunction Timer expiration callback function.
 *  \param data          Pointer to application data to be provided as an argument to the
 *                       timer callback function call.
 *
 *  \return Handle to the created timer upon successor NULL upon failure.
 */
osalTimer_t OsalCreateTimer(uint32_t delay, bool_t start, osalTimerType_t type, osalTimerFunction_t timerFunction, void *data)
{
  osalTimer_t         result;
  osalTimerContext_t *timerContext;

  /* Allocate a timer context.  */
  timerContext = (osalTimerContext_t *)OsalMalloc(sizeof(osalTimerContext_t));

  if(timerContext)
  {
    /* Set the context variables.  */
    timerContext->timerFunction = timerFunction;
    timerContext->delay         = delay / portTICK_PERIOD_MS;
    timerContext->data          = data;
    timerContext->type          = type;
    timerContext->started       = FALSE;

    /* Create the timer.  */
    timerContext->timerHandle = xTimerCreate((const char *)"", timerContext->delay,
                                             (type == osalTimerPeriodic) ? pdTRUE : pdFALSE, timerContext, osalTimerCallback);

    /* Check if the timer was created.  */
    if(timerContext->timerHandle)
    {
      if(start)
      {
        /* Start the timer if needed.  */
        if(xTimerStart(timerContext->timerHandle, portMAX_DELAY) == pdPASS)
        {
          /* Flag that the timer has started and return the context.  */
          timerContext->started = TRUE;
          result                = (osalTimer_t)timerContext;
        }
        else
        {
          /* Free the timer if we failed to start.  */
          OsalFree(timerContext);
          xTimerDelete(timerContext->timerHandle, portMAX_DELAY);
          result = NULL;
        }
      }
      else
      {
        /* Otherwise return the timer context.  */
        result = (osalTimer_t)timerContext;
      }
    }
    else
    {
      OsalFree(timerContext);
      result = NULL;
    }
  }
  else
  {
    result = NULL;
  }

  return(result);
}

/*! \brief Starts a timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalStartTimer(osalTimer_t timer)
{
  int                 result;
  osalTimerContext_t *timerContext;

  timerContext = (osalTimerContext_t *)timer;

  if(timerContext)
  {
    /* Start the timer if needed.  */
    if(xTimerStart(timerContext->timerHandle, portMAX_DELAY) == pdPASS)
    {
      /* Flag that the timer has started and return the context.  */
      timerContext->started = TRUE;
      result                = OSAL_STATUS_SUCCESS;
    }
    else
    {
      result = OSAL_STATUS_INTERNAL_ERROR;
    }
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/*! \brief Updates the delay of a non-running timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 *  \param delay New timeout value in milliseconds.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalUpdateTimer(osalTimer_t timer, uint32_t delay)
{
  int                 result;
  osalTimerContext_t *context;
  TickType_t          ticks;

  context = (osalTimerContext_t *)timer;

  if((context) && !(context->started))
  {
    ticks = delay / portTICK_PERIOD_MS;

    /* Update the delay and return success. */
    if(xTimerChangePeriod(context->timerHandle, ticks, portMAX_DELAY) == pdPASS)
    {
      context->delay = ticks;
      result         = OSAL_STATUS_SUCCESS;
    }
    else
    {
      result = OSAL_STATUS_INTERNAL_ERROR;
    }
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/*! \brief Stops a timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalStopTimer(osalTimer_t timer)
{
  int                 result;
  osalTimerContext_t *timerContext = timer;

  /* Verify that the timer value appears valid. */
  if((timerContext) && (timerContext->timerHandle))
  {
    /* We assume that there is space in the queue for this request.  If
     * there is not, then the function will return false as an indication
     * to the caller that it needs to be called again. */
    result = (int)((xTimerStop(timerContext->timerHandle, 0)) ? OSAL_STATUS_SUCCESS : OSAL_STATUS_WAIT_TIMEOUT);

    /* If timer is successfully stopped, update the started flag */
    if(result == OSAL_STATUS_SUCCESS)
    {
      timerContext->started = FALSE;
    }
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}


/*! \brief Frees a timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 */
void OsalCloseTimer(osalTimer_t timer)
{
  osalTimerContext_t *timerContext;

  timerContext = (osalTimerContext_t *)timer;

  if(timerContext)
  {
    /* Delete the timer.  */
    xTimerDelete(timerContext->timerHandle, portMAX_DELAY);

    /* Free the timer.  */
    OsalFree(timerContext);
  }
}

/*! \brief Checks if a timer is running.
 *
 *  \param timer       Handle to the timer returned from OsalCreateTimer().
 *  \param pIsRunning  Pointer containing TRUE if running, otherwise FALSE.
 *  \param pTimeRem    Pointer to number of milliseconds remaining.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalTimerIsRunning(osalTimer_t timer, bool_t *pIsRunning, uint32_t *pTimeRem)
{
  int                 result;
  osalTimerContext_t *timerContext;

  timerContext = (osalTimerContext_t *)timer;

  if((timerContext) && (pIsRunning) && (pTimeRem))
  {
    result = OSAL_STATUS_SUCCESS;

    if(xTimerIsTimerActive(timerContext->timerHandle) != pdFALSE)
    {
      TickType_t expires;
      TickType_t current;

      *pIsRunning = TRUE;

      expires = xTimerGetExpiryTime(timerContext->timerHandle);
      current = xTaskGetTickCount();

      if(expires < current)
      {
        *pTimeRem = (((portMAX_DELAY - current) + (expires)) * portTICK_PERIOD_MS);
      }
      else
      {
        *pTimeRem = ((expires - current) * portTICK_PERIOD_MS);
      }
    }
    else
    {
      *pIsRunning = FALSE;
    }
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/*! \brief Creates a thread.
 *
 *  \param priority       Thread priority.
 *  \param stackSize      Stack size of the thread in bytes; may be 0 for the default thread stack size.
 *  \param threadFunction Timer handler function.
 *  \param data           Pointer to application data to be provided as an argument to the thread
 *                        function call.
 *
 *  \return Handle to the created thread upon successor NULL upon failure.
 */
osalThread_t OsalCreateThread(osalThreadPriority_t priority, uint32_t stackSize,
                              osalThreadFunction_t threadFunction, void *data)
{
  osalThreadContext_t *threadContext;
  osalThread_t         result = NULL;
  UBaseType_t          osPriority;

  if((priority <= osalThreadPriCritical) && (threadFunction))
  {
    /* Allocate a thread context. */
    threadContext = (osalThreadContext_t *)OsalMalloc(sizeof(osalThreadContext_t));

    if(threadContext)
    {
      threadContext->threadFunction = threadFunction;
      threadContext->data           = data;

      if(stackSize == 0)
      {
        /* Set the stack size to the default if 0 was given.  */
        stackSize = OSAL_DEFAULT_STACK_SIZE;
      }
      else
      {
        /* The stack is specified in 'word' size.  On a 16 bit platform the
         * word size is 2 and on a 32 bit platform the word size is 4.
         * StackType_t, which maps to a 'word' size is used to determine the
         * platform data size. */
        stackSize = (uint32_t)(stackSize / sizeof(StackType_t));
      }

      /* Get the thread priority. */
      osPriority = osalConvertThreadPriority(priority);

      /* Start the thread.  */
      if(xTaskCreate((TaskFunction_t)osalThreadFunction, (const portCHAR *)"",
                     stackSize, threadContext, osPriority, &threadContext->threadHandle) == pdPASS)
      {
        result = (osalThread_t)threadContext;
      }
      else
      {
        OsalFree(threadContext);
      }
    }
  }

  return(result);
}

/*! \brief Frees a thread.
 *
 *  \param event Handle to the thread returned from OsalCreateThread().
 */
void OsalCloseThread(osalThread_t thread)
{
  osalThreadContext_t *threadContext;
  TaskHandle_t         threadHandle;

  threadContext = (osalThreadContext_t *)thread;

  /* Delete the thread */
  if(threadContext)
  {
    threadHandle = threadContext->threadHandle;

    /* Free allocated context */
    OsalFree(threadContext);

    /* Remove the task */
    if(threadHandle == xTaskGetCurrentTaskHandle())
    {
      vTaskDelete(NULL);
    }
    else
    {
      vTaskDelete(threadHandle);
    }
  }
}

/*! \brief Creates an event.
 *
 *  \return Handle to the created thread upon successor NULL upon failure.
 */
osalEvent_t OsalCreateEvent(void)
{
  osalEvent_t result;

  /* Create the event.  */
  result = (osalEvent_t)xEventGroupCreate();

  return(result);
}

/*! \brief Waits for one or more event bits to be set.
 *
 *  \param event    Handle to the event returned from OsalCreateEvent().
 *  \param flags    Bitmask of the event bits to wait for, must include at least one bit.
 *  \param flagsSet Bitmask of the events that were set.
 *  \param reset    If TRUE, resets the event bits that were set.
 *  \param timeout  Value in milliseconds to wait for the event or OSAL_TIMEOUT_INFINITE to wait forever.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalWaitEvent(osalEvent_t event, uint32_t flags, uint32_t *flagsSet, bool_t reset, unsigned long timeout)
{
  int         result;
  EventBits_t status;
  TickType_t  waitTime;

  if((event) && (flags <= portMAX_DELAY))
  {
    /* Set the FreeRTOS timeout value */
    waitTime = (TickType_t)((timeout == OSAL_TIMEOUT_INFINITE) ? portMAX_DELAY : (timeout / portTICK_PERIOD_MS));

    /* Wait for one or more bits to be set.  */
    status = (uint32_t)xEventGroupWaitBits((EventGroupHandle_t)event, (EventBits_t)flags,
                                           (reset) ? pdTRUE : pdFALSE, pdFALSE, waitTime);

    /* Set the FlagsSet value if it was provided.  */
    if(flagsSet)
      *flagsSet = (uint32_t)status;

    result = OSAL_STATUS_SUCCESS;
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/*! \brief Sets an event.
 *
 *  \param event Handle to the event returned from OsalCreateEvent().
 *  \param flags Bitmask of the event bits to set.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalSetEvent(osalEvent_t event, uint32_t flags)
{
  int result;

  if((event) && (flags < portMAX_DELAY))
  {
#ifdef INTERRUPT_KNOWLEDGE
    BaseType_t xHigherPriorityTaskWoken;

    if(xPortIsInsideInterrupt())
    {
      /* Set the bits (from ISR).  */
      xHigherPriorityTaskWoken = pdFALSE;
      xEventGroupSetBitsFromISR((EventGroupHandle_t)event, (EventBits_t)flags, &xHigherPriorityTaskWoken);
      portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
    else
    {
      /* Set the bits.  */
      xEventGroupSetBits((EventGroupHandle_t)event, (EventBits_t)flags);
    }
#else
    /* Set the bits.  */
    xEventGroupSetBits((EventGroupHandle_t)event, (EventBits_t)flags);
#endif

    result = OSAL_STATUS_SUCCESS;
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/*! \brief Resets an event.
 *
 *  \param event   Handle to the event returned from OsalCreateEvent().
 *  \param flags   Bitmask of the event bits to reset.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalResetEvent(osalEvent_t event, uint32_t flags)
{
  int result;

  if((event) && (flags < portMAX_DELAY))
  {
    /* Clear the bits.  */
    xEventGroupClearBits((EventGroupHandle_t)event, (EventBits_t)flags);

    result = OSAL_STATUS_SUCCESS;
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/*! \brief Frees an event.
 *
 *  \param event Handle to the event returned from OsalCreateEvent().
 */
void OsalCloseEvent(osalEvent_t event)
{
  /* Delete the event. */
  if(event)
    vEventGroupDelete((EventGroupHandle_t)event);
}

/*! \brief  Enables/Disabled debug prints
 *
 *  \param  debugMode   Zero to disable or non-zero to enable debug output
 *
 *  \return None
 */
void OsalSetDebugMode(unsigned char debugMode)
{
  debugState = debugMode;
}

/*! \brief  Retrieves the current state of debug prints
 *
 *  \param  None
 *
 *  \return Result      Current state of DebugMode
 */
int OsalGetDebugMode(void)
{
  return(debugState);
}

/*! \brief Outputs a Dump of the supplied Data.
 *
 *  \param dataLength   Length of the Data to Dump.
 *  \param dataPtr      Pointer to the Data to Dump.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalDumpData(unsigned int dataLength, const unsigned char *dataPtr)
{
  int          result;
  char         buffer[80];
  char        *bufPtr;
  char        *hexBufPtr;
  uint8_t      dataByte;
  unsigned int index;
  static char  hexTable[] = "0123456789ABCDEF\n";
  static char  header1[]  = "       00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F  ";
  static char  header2[]  = " -----------------------------------------------------------------------\n";
  (void)header2;

  /* Before proceeding any further, lets make sure that the parameters passed
   * to us appear semi-valid. */
  if((dataLength > 0) && (dataPtr != NULL))
  {
    /* The parameters which were passed in appear to be at least semi-valid,
     * next write the header out to the file. */
    OsalPrintf(header1);
    OsalPrintf(hexTable);
    OsalPrintf(header2);

    /* Limit the number of bytes that will be displayed in the dump. */
    if(dataLength > MAX_DBG_DUMP_BYTES)
    {
      dataLength = MAX_DBG_DUMP_BYTES;
    }

    /* Now that the Header is written out, let's output the Debug Data. */
    OsalMemset(buffer, ' ', sizeof(buffer));
    bufPtr    = buffer + OsalSprintf(buffer, " %05X ", 0);
    hexBufPtr = buffer + sizeof(header1) - 1;
    for(index = 0; index < dataLength;)
    {
      index++;
      dataByte  = *dataPtr++;
      *bufPtr++ = hexTable[(uint8_t)(dataByte >> 4)];
      *bufPtr   = hexTable[(uint8_t)(dataByte & 0x0F)];
      bufPtr   += 2;
      /* Check to see if this is a printable character and not a special
       * reserved character.  Replace the non-printable characters with a
       * period. */
      *hexBufPtr++ = (char)(((dataByte >= ' ') && (dataByte <= '~') && (dataByte != '\\') && (dataByte != '%')) ? dataByte : '.');
      if(((index % OSAL_MAX_DBG_BYTES_PER_ROW) == 0) || (index == dataLength))
      {
        /* We are at the end of this line, so terminate the data compiled
         * in the buffer and send it to the output device. */
        *hexBufPtr++ = '\n';
        *hexBufPtr   = 0;
        OsalPrintf(buffer);
        if(index != dataLength)
        {
          /* We have more to process, so prepare for the next line. */
          OsalMemset(buffer, ' ', sizeof(buffer));
          bufPtr    = buffer + OsalSprintf(buffer, " %05X ", index);
          hexBufPtr = buffer + sizeof(header1) - 1;
        }
        else
        {
          /* Flag that there is no more data. */
          hexBufPtr = NULL;
        }
      }
    }
    /* Check to see if there is partial data in the buffer. */
    if(hexBufPtr)
    {
      /* Terminate the buffer and output the line. */
      *hexBufPtr++ = '\n';
      *hexBufPtr   = 0;
      OsalPrintf(buffer);
    }
    OsalPrintf("\n");

    /* Finally, set the return value to indicate success. */
    result = OSAL_STATUS_SUCCESS;
  }
  else
  {
    /* An invalid parameter was enterer. */
    result = OSAL_STATUS_INVALID_PARAMETER;
  }
  return(result);
}

/*! \brief Outputs a dump of the supplied data with no headers or newlines.
 *
 *  \param dataLength  Number of bytes to dump.
 *  \param dataPtr     Pointer to the data to dump
 *
 * \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalDumpDataInline(unsigned int dataLength, const unsigned char *dataPtr)
{
  int          result;
  unsigned int index;

  if((dataLength > 0) && (dataPtr != NULL))
  {
    for(index = 0; index < dataLength; index++)
    {
      OsalPrintf("%02X", dataPtr[index]);
    }

    result = OSAL_STATUS_SUCCESS;
  }
  else
  {
    result = OSAL_STATUS_INVALID_PARAMETER;
  }

  return(result);
}

/* \brief Enables the logging of specific data types.  By default, audio data
 *         is disabled.
 *
 *  \param packetTypeMask Mask of Packet Type to enable.
 */
void OsalEnableLogData(unsigned char packetTypeMask)
{
  (void)packetTypeMask;
}

/*! \brief Outputs a Log of the supplied Data.
 *
 *  \param packetType   Type of Packet to Log.
 *  \param dataLength   Length of the Data to Dump.
 *  \param dataPtr      Pointer to the Data to Dump.
 */
void OsalLogData(unsigned char packetType, unsigned int dataLength, const unsigned char *dataPtr)
{
  (void)packetType;
  (void)dataLength;
  (void)dataPtr;
}

