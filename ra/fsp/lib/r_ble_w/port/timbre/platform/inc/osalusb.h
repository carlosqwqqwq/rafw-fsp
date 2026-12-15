/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __OSAL_USB_H__
#define __OSAL_UBB_H__

/*! \file OSALUsb.h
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
#define OSAL_USB_ERROR_SUCCESS                0
#define OSAL_USB_ERROR_INVALID_PARAMETER      -1
#define OSAL_USB_ERROR_INSUFFICIENT_MEMORY    -2
#define OSAL_USB_ERROR_DEVICE_INIT_FAILURE    -3
#define OSAL_USB_ERROR_DEVICE_IN_USE          -4
#define OSAL_USB_ERROR_ERROR_WRITE            -5
#define OSAL_USB_ERROR_NOT_SUPPORTED          -6
#define OSAL_USB_ERROR_OPERATION_FAILED       -7

/**************************************************************************************************
*  Structures
**************************************************************************************************/

/*************************************************************************************************/
/*!
 *  \brief  Communication Callback function declaration.
 *
 *  \param  devId          Device Identifier
 *  \param  dataLength     Number of Bytes received on the Port
 *  \param  dataPointer    Pointer to a buffer that contains the received data
 *  \param] userParam      User defined parameter that was provided when the port was
 *                         established.
 *
 *  \return None
 */
/*************************************************************************************************/
typedef void (*osalUsbCallback_t)(int devId, uint16_t dataLength, uint8_t *dataPtr, void *userParam);

/*************************************************************************************************/
/*!
 *  \brief  Open the Specified USB port
 *
 *  \param  usbDevice   Pointer to a usb_t structure containing information about the Bluetooth
 *                      device to open.
 *  \param  callback    Function to call with data received on the Port.
 *  \param  userParam   User defined parameter that is to be returned in the Event Callback.
 *
 *  \return Result      Returns a Non-Zero value on success or a negative number on failure.
 */
/*************************************************************************************************/
int OsalUsbOpen(char *pDevName, osalUsbCallback_t callback, void *userParam);

/*************************************************************************************************/
/*!
 *  \brief  Closes an open Port.
 *
 *  \param  devId    Device Identifier
 *
 *  \return None
 */
/*************************************************************************************************/
void OsalUsbClose(int devId);

/*************************************************************************************************/
/*!
 *  \brief  Writes data to the Open Port
 *
 *  \param  devId          Device Identifier
 *  \param  dataLength     Number of Bytes to write on the Port
 *  \param  dataPointer    Pointer to a buffer that contains the data to write
 *
 *  \return Result         Returns the number of byte written on success or a negative number on
 *                         failure.
 */
/*************************************************************************************************/
int OsalUsbWrite(int devId, uint16_t dataLength, uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 *  \brief  Writes data to the Open Port
 *
 *  \param  bandwidth      Required number of bytes per second
 *
 *  \return Result         Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int OsalUsbSetScoBandwidth(uint16_t bandwidth);

#ifdef __cplusplus
};
#endif

#endif

