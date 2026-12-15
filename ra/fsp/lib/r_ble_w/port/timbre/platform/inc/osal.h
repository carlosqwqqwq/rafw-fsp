/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __OSAL_H__
#define __OSAL_H__

#include <stddef.h>
#include "osal_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*! \brief OSAL calling convention.
 */
#ifndef OSALCALL
#define OSALCALL
#endif

/*! \brief OSAL status values.
 */
#define OSAL_STATUS_SUCCESS                      0
#define OSAL_STATUS_INVALID_PARAMETER            -1
#define OSAL_STATUS_OUT_OF_MEMORY                -2
#define OSAL_STATUS_INTERNAL_ERROR               -3
#define OSAL_STATUS_ALREADY_WAITING              -4
#define OSAL_STATUS_WAIT_TIMEOUT                 -5

/*! \brief OSAL Packet Type values.  */
#define OSAL_LOG_PACKET_TYPE_CMD                 0x01
#define OSAL_LOG_PACKET_TYPE_ACL_OUT             0x02
#define OSAL_LOG_PACKET_TYPE_ACL_IN              0x04
#define OSAL_LOG_PACKET_TYPE_EVENT               0x08
#define OSAL_LOG_PACKET_TYPE_SCO_OUT             0x10
#define OSAL_LOG_PACKET_TYPE_SCO_IN              0x20
#define OSAL_LOG_PACKET_TYPE_ISO_OUT             0x40
#define OSAL_LOG_PACKET_TYPE_ISO_IN              0x80

/*! \brief Default Packet Types to Log.  */
#define OSAL_LOG_DEFAULT_ENABLED_PACKET_TYPES    (OSAL_LOG_PACKET_TYPE_CMD |     \
                                                  OSAL_LOG_PACKET_TYPE_ACL_OUT | \
                                                  OSAL_LOG_PACKET_TYPE_ACL_IN |  \
                                                  OSAL_LOG_PACKET_TYPE_EVENT | OSAL_LOG_PACKET_TYPE_ISO_IN)

/*! \brief Number of Debug Characters per row.
 */
#define OSAL_MAX_DBG_BYTES_PER_ROW               16

/*! \brief Infinite timeout value.
 */
#define OSAL_TIMEOUT_INFINITE                    0xFFFFFFFF

/*! \brief Get the number of osalAligned_t members required for the
 *         given number of bytes.
 */
#define OSAL_ALIGNED_BUFFER_BYTE_SIZE(bytes)             ((bytes / sizeof(osalAligned_t)) + ((bytes % sizeof(osalAligned_t)) ? 1 : 0))

/*! \brief Create an aligned buffer.
 */
#define OSAL_CREATE_ALIGNED_BUFFER(bufName, bufBytes)    osalAligned_t bufName[OSAL_ALIGNED_BUFFER_BYTE_SIZE(bufBytes)]

/*! \brief Get the number of osalAligned_t members required for the
 *         given number of bytes.
 */
#define OSAL_ALIGNED_BUFFER_BYTE_SIZE(bytes)             ((bytes / sizeof(osalAligned_t)) + ((bytes % sizeof(osalAligned_t)) ? 1 : 0))

/*! \brief Create an aligned buffer. */
#define OSAL_CREATE_ALIGNED_BUFFER(bufName, bufBytes)    osalAligned_t bufName[OSAL_ALIGNED_BUFFER_BYTE_SIZE(bufBytes)]

/*! \brief OSAL mutex handle. */
typedef void * osalMutex_t;
/*! \brief Backwards compatibility definition */
#define OSAL_Mutex_t    osalMutex_t

/*! \brief OSAL timer handle. */
typedef void * osalTimer_t;
/*! \brief Backwards compatibility definition */
#define OSAL_Timer_t    osalTimer_t

/*! \brief OSAL thread handle. */
typedef void * osalThread_t;
/*! \brief Backwards compatibility definition */
#define OSAL_Thread_t    osalThread_t

/*! \brief OSAL event handle. */
typedef void * osalEvent_t;
/*! \brief Backwards compatibility definition */
#define OSAL_Event_t    osalEvent_t

/*! \brief OSAL thread priorities. */
typedef enum
{
  osalThreadPriIdle,
  osalThreadPriLower,
  osalThreadPriNormalLow,
  osalThreadPriNormal,
  osalThreadPriNormalHigh,
  osalThreadPriHigher,
  osalThreadPriCritical
} osalThreadPriority_t;

/*! \brief OSAL timer types. */
typedef enum
{
  osalTimerPeriodic,
  osalTimerOneShot
} osalTimerType_t;

/*! \brief Backwards compatibility definition */
#define OSAL_TIMER_PERIODIC    osalTimerPeriodic
/*! \brief Backwards compatibility definition */
#define OSAL_TIMER_ONE_SHOT    osalTimerOneShot
/*! \brief Backwards compatibility definition */
#define OSAL_Timer_Type_t      osalTimerType_t

/*! \brief OSAL time structure. */
typedef struct
{
  uint8_t  day;
  uint8_t  month;
  uint16_t year;
  uint8_t  hour;
  uint8_t  minute;
  uint8_t  second;
} osalTime_t;

/*! \brief Timer function type. */
typedef void (*osalTimerFunction_t)(osalTimer_t timerHandle, void *callbackData);
/*! \brief Backwards compatibility definition */
#define OSAL_Timer_Function_t    osalTimerFunction_t

/*! \brief Thread function type. */
typedef void (*osalThreadFunction_t)(osalThread_t threadHandle, void *data);
/*! \brief Backwards compatibility definition */
#define OSAL_Thread_Function_t    osalThreadFunction_t

/*! \brief Critical Section Entry.
 *
 *  \return None
 */
void OsalEnterCriticalSection(void);

/*! \brief Critial Section Exit
 *
 *  \return None
 */
void OsalExitCriticalSection(void);

/*! \brief Allocates heap memory.
 *
 *  \param size Size of the memory to allocate.
 *
 *  \return Pointer to the memory allocated or NULL upon failure.
 */
void *OsalMalloc(size_t size);
/*! \brief Backwards compatibility definition */
#define OSAL_Malloc    OsalMalloc

/*! \brief Frees heap memory.
 *
 *  \param ptr Pointer to the memory that was allocated in a call to
 *                OsalMalloc().
 */
void OsalFree(void *ptr);
/*! \brief Backwards compatibility definition */
#define OSAL_Free    OsalFree

/*! \brief Sets buffer entries to a value.
 *
 *  \param ptr   Pointer to the buffer to set.
 *  \param value Value to set the buffer to.
 *  \param num   Size of the buffer.
 *
 *  \return Pointer to the input buffer.
 */
void *OsalMemset(void *ptr, int value, size_t num);
/*! \brief Backwards compatibility definition */
#define OSAL_Memset    OsalMemset

/*! \brief Copies data from one buffer to another.
 *
 *  \param dst Copy destination buffer.
 *  \param src Copy source buffer.
 *  \param num Size of the data to copy.
 *
 *  \return Pointer to the destination buffer.
 */
void *OsalMemcpy(void *dst, const void *src, size_t num);
/*! \brief Backwards compatibility definition */
#define OSAL_Memcpy    OsalMemcpy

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
int OsalMemcmp(const void *ptr1, const void *ptr2, size_t num);
/*! \brief Backwards compatibility definition */
#define OSAL_Memcmp    OsalMemcmp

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
int OsalMemicmp(const void *ptr1, const void *ptr2, size_t num);
/*! \brief Backwards compatibility definition */
#define OSAL_Memicmp    OsalMemicmp

/*! \brief Creates a mutex.
 *  \note  Mutexes are required to be recursive to support re-entrant calls within the same thread.
 *
 *  \param owned Creates the mutex as owned if TRUE or unowned if FALSE.
 *
 *  \return Handle to the created mutex upon successor NULL upon failure.
 */
osalMutex_t OsalCreateMutex(bool_t owned);
/*! \brief Backwards compatibility definition */
#define OSAL_Create_Mutex    OsalCreateMutex

/*! \brief Creates the system critical section mutex.
 *
 *  \param owned Creates the mutex as owned if TRUE or unowned if FALSE.
 *
 *  \return Handle to the created mutex upon successor NULL upon failure.
 */
osalMutex_t OsalCreateMutexWsfCs(bool_t owned);

/*! \brief Destroys a mutex.
 *
 *  \param mutex Handle to the mutex returned from OsalCreateMutex().
 */
void OsalCloseMutex(osalMutex_t mutex);
/*! \brief Backwards compatibility definition */
#define OSAL_Close_Mutex    OsalCloseMutex

/*! \brief Destroys the system critical section mutex.
 *
 *  \param mutex Handle to the mutex returned from OsalCreateMutexWsfCs().
 */
void OsalCloseMutexWsfCs(osalMutex_t mutex);

/*! \brief Waits for ownership of a mutex.
 *
 *  \param mutex   Handle to the mutex returned from OsalCreateMutex().
 *  \param timeout Value in milliseconds to wait for the mutex or OSAL_TIMEOUT_INFINITE
 *                     to wait forever.
 *
 *  \return TRUE upon success or FALSE upon failure.
 */
bool_t OsalWaitMutex(osalMutex_t mutex, unsigned long timeout);
/*! \brief Backwards compatibility definition */
#define OSAL_Wait_Mutex    OsalWaitMutex

/*! \brief Releases ownership of a mutex.
 *
 *  \param mutex Handle to the mutex returned from OsalCreateMutex().
 *
 *  \return TRUE upon success or FALSE upon failure.
 */
bool_t OsalReleaseMutex(osalMutex_t mutex);
/*! \brief Backwards compatibility definition */
#define OSAL_Release_Mutex    OsalReleaseMutex

/*! \brief Get UTC Time.
 *
 *  \param utcTime   Pointer to a structure to receive the current UTC Time.
 *
 *  \return result      Zero on success or a negative number on failure
 */
int OsalGetUtcTime(osalTime_t *utcTime);

/*! \brief Performs a Delay.
 *
 *  \param milliSeconds  Number of milliseconds to delay.
 *
 *  \return None
 */
void OsalDelay(unsigned long milliSeconds);

/*! \brief Creates a timer.
 *
 *  \param delay         Timeout value in milliseconds.
 *  \param start         Start the timer in the running state.
 *  \param type          Periodic or one-shot timer.
 *  \param timerFunction Timer expiration callback function.
 *  \param data          Pointer to application data to be provided as an argument to the
 *                           timer callbackfunction call.
 *
 *  \return Handle to the created timer upon successor NULL upon failure.
 */
osalTimer_t OsalCreateTimer(uint32_t delay, bool_t start, osalTimerType_t type, osalTimerFunction_t timerFunction, void *data);
/*! \brief Backwards compatibility definition */
#define OSAL_Create_Timer    OsalCreateTimer

/*! \brief Starts a timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalStartTimer(osalTimer_t timer);
/*! \brief Backwards compatibility definition */
#define OSAL_Start_Timer    OsalStartTimer

/*! \brief Updates the delay of a non-running timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 *  \param delay New timeout value in milliseconds.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalUpdateTimer(osalTimer_t timer, uint32_t delay);

/*! \brief Stops a timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalStopTimer(osalTimer_t timer);
/*! \brief Backwards compatibility definition */
#define OSAL_Stop_Timer    OsalStopTimer

/*! \brief Frees a timer.
 *
 *  \param timer Handle to the timer returned from OsalCreateTimer().
 */
void OsalCloseTimer(osalTimer_t timer);
/*! \brief Backwards compatibility definition */
#define OSAL_Close_Timer    OsalCloseTimer

/*! \brief Checks if a timer is running.
 *
 *  \param timer       Handle to the timer returned from OsalCreateTimer().
 *  \param pIsRunning  Pointer containing TRUE if running, otherwise FALSE.
 *  \param pTimeRem    Pointer to number of milliseconds remaining.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalTimerIsRunning(osalTimer_t timer, bool_t *pIsRunning, uint32_t *pTimeRem);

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
                              osalThreadFunction_t threadFunction, void *data);
/*! \brief Backwards compatibility definition */
#define OSAL_Create_Thread    OsalCreateThread

/*! \brief Frees a thread.
 *
 *  \param event Handle to the thread returned from OsalCreateThread().
 */
void OsalCloseThread(osalThread_t thread);

/*! \brief Creates an event.
 *
 *  \return Handle to the created event upon successor NULL upon failure.
 */
osalEvent_t OsalCreateEvent(void);
/*! \brief Backwards compatibility definition */
#define OSAL_Create_Event    OsalCreateEvent

/*! \brief Waits for one or more event bits to be set.
 *
 *  \param event    Handle to the event returned from OsalCreateEvent().
 *  \param flags    Bitmask of the event bits to wait for, must include at least one bit.
 *  \param flagsSet Bitmask of the events that were set.  (NULL if not needed)
 *  \param reset    If TRUE, resets the event bits that were set.
 *  \param timeout  Value in milliseconds to wait for the event or OSAL_TIMEOUT_INFINITE to wait forever.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalWaitEvent(osalEvent_t event, uint32_t flags, uint32_t *flagsSet, bool_t reset, unsigned long timeout);
/*! \brief Backwards compatibility definition */
#define OSAL_Wait_Event    OsalWaitEvent

/*! \brief Sets an event.
 *
 *  \param event Handle to the event returned from OsalCreateEvent().
 *  \param flags Bitmask of the event bits to set.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalSetEvent(osalEvent_t event, uint32_t flags);

/*! \brief Backwards compatibility definition */
#define OSAL_Set_Event    OsalSetEvent

/*! \brief Resets an event.
 *
 *  \param event   Handle to the event returned from OsalCreateEvent().
 *  \param flags   Bitmask of the event bits to reset.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalResetEvent(osalEvent_t event, uint32_t flags);
/*! \brief Backwards compatibility definition */
#define OSAL_Reset_Event    OsalResetEvent

/*! \brief Frees an event.
 *
 *  \param event Handle to the event returned from OsalCreateEvent().
 */
void OsalCloseEvent(osalEvent_t event);
/*! \brief Backwards compatibility definition */
#define OSAL_Close_Event    OsalCloseEvent

/*! \brief Outputs a Dump of the supplied Data.
 *
 *  \param dataLength   Length of the Data to Dump.
 *  \param dataPtr      Pointer to the Data to Dump.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalDumpData(unsigned int dataLength, const unsigned char *dataPtr);

/*! \brief Outputs a dump of the supplied data with no headers or newlines.
 *
 *  \param dataLength  Number of bytes to dump.
 *  \param dataPtr     Pointer to the data to dump
 *
 * \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
int OsalDumpDataInline(unsigned int dataLength, const unsigned char *dataPtr);

/*! \brief Enables/Disables debug prints.
 *
 *  \param debugMode  Zero to disable or non-zero to enable debug output.
 */
void OsalSetDebugMode(unsigned char debugMode);

/*! \brief Retrieves the current state of debug prints.
 *
 *  \return Current state of DebugMode.
 */
int OsalGetDebugMode(void);

/*! \brief Enables the logging of specific data types.  By default, audio data
 *         is disabled.
 *
 *  \param packetTypeMask Mask of Packet Type to enable.
 */
void OsalEnableLogData(unsigned char packetTypeMask);

/*! \brief Outputs a Log of the supplied Data.
 *
 *  \param packetType   Type of Packet to Log.
 *  \param dataLength   Length of the Data to Dump.
 *  \param dataPtr      Pointer to the Data to Dump.
 */
void OsalLogData(unsigned char packetType, unsigned int dataLength, const unsigned char *dataPtr);

#ifdef __cplusplus
};
#endif

#endif /* __OSAL_H__ */
