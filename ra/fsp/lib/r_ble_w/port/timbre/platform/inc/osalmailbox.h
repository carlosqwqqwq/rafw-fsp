/* * Copyright© [2025] Renesas Electronics Corporation and/or its affiliates.
 * All rights reserved. Confidential Information.
 *
 * This software ("Software") is supplied by Renesas Electronics Corporation and/or its
 * affiliates ("Renesas"). Renesas grants you a personal, non-exclusive, non-transferable,
 * revocable, non-sub-licensable right and license to use the Software, solely if used in
 * or together with Renesas products. You may make copies of this Software, provided this
 * copyright notice and disclaimer ("Notice") is included in all such copies. Renesas
 * reserves the right to change or discontinue the Software at any time without notice.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS". RENESAS DISCLAIMS ALL WARRANTIES OF ANY KIND,
 * WHETHER EXPRESS, IMPLIED, OR STATUTORY, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. TO THE
 * MAXIMUM EXTENT PERMITTED UNDER LAW, IN NO EVENT SHALL RENESAS BE LIABLE FOR ANY DIRECT,
 * INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE, EVEN IF RENESAS HAS BEEN ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGES. USE OF THIS SOFTWARE MAY BE SUBJECT TO TERMS AND CONDITIONS CONTAINED IN
 * AN ADDITIONAL AGREEMENT BETWEEN YOU AND RENESAS. IN CASE OF CONFLICT BETWEEN THE TERMS
 * OF THIS NOTICE AND ANY SUCH ADDITIONAL LICENSE AGREEMENT, THE TERMS OF THE AGREEMENT
 * SHALL TAKE PRECEDENCE. BY CONTINUING TO USE THIS SOFTWARE, YOU AGREE TO THE TERMS OF
 * THIS NOTICE.IF YOU DO NOT AGREE TO THESE TERMS, YOU ARE NOT PERMITTED TO USE THIS
 * SOFTWARE.
 */

#ifndef __OSAL_MAILBOX_H__
#define __OSAL_MAILBOX_H__

/*! \file osal.h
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
#define OSAL_MAILBOX_ERROR_SUCCESS                   0
#define OSAL_MAILBOX_ERROR_INVALID_PARAMETER         -1
#define OSAL_MAILBOX_ERROR_INITIALIZING              -2
#define OSAL_MAILBOX_ERROR_WAIT_TIMEOUT              -3
#define OSAL_MAILBOX_ERROR_INSUFFICIENT_RESOURCES    -4
#define OSAL_MAILBOX_ERROR_ERROR_WRITE               -5
#define OSAL_MAILBOX_ERROR_UNSUPPORTED               -6

/*! \anchor OSAL_MAILBOX_OPEN_FLAGS
 *  \name OSAL COM Port Open Ex Flags
 *  Osal Com Open flags.
 */
/**@{*/
#define OSAL_MAILBOX_OPEN_FLAG_THREE_WIRE_MODE    0x01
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
typedef void (*OsalMailboxCallback_t)(uint16_t dataLength, uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 *  \brief  Communication Callback function declaration.
 *
 *  \return None
 */
/*************************************************************************************************/
typedef void (*OsalMailboxReadCallback_t)(void);

/*************************************************************************************************/
/*!
 *  \brief  Open the Mailbox communication channel.
 *
 *  \param  callback    Function to call with data received
 *
 *  \return Result      Returns OSAL_MAILBOX_ERROR_SUCCESS on success or a negative number on failure.
 */
/*************************************************************************************************/
int OsalMailboxOpen(OsalMailboxCallback_t callback);

/*************************************************************************************************/
/*!
 *  \brief  Closes the Mailbox communication channel.
 *
 *  \return None
 */
/*************************************************************************************************/
void OsalMailboxClose(void);

/*************************************************************************************************/
/*!
 *  \brief  Request a read operation from the Mailbox
 *
 *  \param  dataLength     Number of Bytes to read
 *  \param  dataPointer    Pointer to a buffer to receive the data the data
 *  \param  callback       Callback to call when the requested amount of data have been read.
 *
 *  \return None
 */
/*************************************************************************************************/
void OsalMailboxRead(uint16_t dataLength, uint8_t *dataPtr, OsalMailboxReadCallback_t callback);

/*************************************************************************************************/
/*!
 *  \brief  Writes data to the Mailbox
 *
 *  \param  dataLength     Number of Bytes to write
 *  \param  dataPointer    Pointer to a buffer that contains the data to write
 *
 *  \return Result         Returns the number of byte written on success or a negative number on
 *                         failure.
 */
/*************************************************************************************************/
int OsalMailboxWrite(uint16_t dataLength, uint8_t *dataPtr);

#ifdef __cplusplus
};
#endif

#endif

