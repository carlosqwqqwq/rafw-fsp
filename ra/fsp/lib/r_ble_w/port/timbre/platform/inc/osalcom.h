/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __OSAL_COM_H__
#define __OSAL_COM_H__

/*! \file OSAL_Com.h
 *  \brief This file contains the type assignments and provides a point to
 *         where the API header may be wrapped to handle C++ or packing specifics.
 */
#include "osal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**************************************************************************************************
*  Module Defines
**************************************************************************************************/

/* Error Return Codes. */
#define OSAL_COM_ERROR_SUCCESS                   0
#define OSAL_COM_ERROR_INVALID_PARAMETER         -1
#define OSAL_COM_ERROR_INITIALIZING              -2
#define OSAL_COM_ERROR_WAIT_TIMEOUT              -3
#define OSAL_COM_ERROR_INSUFFICIENT_RESOURCES    -4
#define OSAL_COM_ERROR_ERROR_WRITE               -5
#define OSAL_COM_ERROR_UNSUPPORTED               -6

/*! \anchor OSAL_COM_OPEN_FLAGS
 *  \name OSAL COM Port Open Ex Flags
 *  Osal Com Open flags.
 */
/**@{*/
#define OSAL_COM_OPEN_FLAG_THREE_WIRE_MODE    0x01
/**@}*/

/*************************************************************************************************/
/*!
 *  \brief  Communication Callback function declaration.
 *
 *  \param  dataLength     Number of Bytes received on the Port
 *  \param  dataPointer    Pointer to a buffer that contains the received data
 *
 *  \return None
 */
/*************************************************************************************************/
typedef void (*osalComCallback_t)(uint16_t dataLength, uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 *  \brief  Communication Callback function declaration.
 *
 *  \return None
 */
/*************************************************************************************************/
typedef void (*osalComReadCallback_t)(void);

/*************************************************************************************************/
/*!
 *  \brief  Open the Specified Com port at the specified baud rate. Extended options enabled by
 *          \ref OSAL_COM_OPEN_FLAGS
 *
 *  \param  port        Port number to open
 *  \param  pPortName   Pointer to a device name.  Mat be NULL if no device name
 *  \param  baudRate    Baud Rate to use for the Port
 *  \param  flags       Flags to specify addional options \ref OSAL_COM_OPEN_FLAGS
 *  \param  callback    Function to call with data received on the Port
 *
 *  \return Result      Returns a port identifier on success or a negative number on failure.
 */
/*************************************************************************************************/
int OsalComOpenEx(uint8_t port, char *pPortName, uint32_t baudRate, uint8_t flags, osalComCallback_t callback);

/*************************************************************************************************/
/*!
 *  \brief  Open the Specified Com port at the specified baud rate.
 *
 *  \param  port        Port number to open
 *  \param  pPortName   Pointer to a device name.  Mat be NULL if no device name
 *  \param  baudRate    Baud Rate to use for the Port
 *  \param  callback    Function to call with data received on the Port
 *
 *  \return Result      Returns a port identifier on success or a negative number on failure.
 */
/*************************************************************************************************/
int OsalComOpen(uint8_t port, char *pPortName, uint32_t baudRate, osalComCallback_t callback);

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
int OsalComUpdateBaud(int portId, uint32_t baudRate);

/*************************************************************************************************/
/*!
 *  \brief  Closes an open Port.
 *
 *  \param  portId    Port ID returned from a successful call to OsalComOpen()
 *
 *  \return None
 */
/*************************************************************************************************/
void OsalComClose(int portId);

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
void OsalComRead(int portId, uint16_t dataLength, uint8_t *dataPtr, osalComReadCallback_t callback);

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
int OsalComWrite(int portId, uint16_t dataLength, uint8_t *dataPtr);

#ifdef __cplusplus
};
#endif

#endif

