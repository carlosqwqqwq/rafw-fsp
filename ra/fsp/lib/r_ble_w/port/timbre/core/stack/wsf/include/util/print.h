/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 * This file was modified from its original version (original version was
 * released under the Apache License, Version 2.0, location to obtain license
 * set out below) and is considered a Derivative Work and is not subject to
 * the Apache License, but is subject to a T2 Software license.
 *
 * Copyright (c) 2009-2019 Arm Limited
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*************************************************************************************************/
/*!
 *  \file
 *
 *  \brief Print functions.
 */
/*************************************************************************************************/

#ifndef PRINT_H
#define PRINT_H

#include <stdarg.h>

#include "wsf_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*! \addtogroup WSF_UTIL_API
 *  \{ */

/**************************************************************************************************
*  Macros
**************************************************************************************************/

#ifndef WSF_PRINTF_MAX_LEN
#define WSF_PRINTF_MAX_LEN    256    /*!< \brief Maximum buffer length for printf */
#endif

/*************************************************************************************************/
/*!
 *  \brief  Send a NULL terminated string to the console. Unlike the 'C' library function, this
 *          function does not append a '\n' to the string.
 *
 *  \param  pStr    Pointer to the string to display.
 *
 *  \return Number of characters sent.
 */
/*************************************************************************************************/
int Puts(char *pStr);

/*************************************************************************************************/
/*!
 *  \brief  Print a message using va_args.
 *
 *  \param  pBuffer   Storage for formatted string.
 *  \param  size      Maximum number of characters to store.
 *  \param  pFormat   Pointer to a format string.
 *  \param  ap        Arguments.
 *
 *  \return Number of characters stored.
 */
/*************************************************************************************************/
int PrintVsn(char *pBuffer, uint32_t size, const char *pFormat, va_list ap);

/*************************************************************************************************/
/*!
 *  \brief  Print a message to the console.
 *
 *  \param  pFormat   Pointer to a format string.
 *  \param  ...       Variable argument list.
 *
 *  \return Number of characters stored.
 */
/*************************************************************************************************/
int PrintF(const char *pFormat, ...);

/*************************************************************************************************/
/*!
 *  \brief  Formats a string into a buffer
 *
 *  \param  pBuffer   Storage for formatted string.
 *  \param  pFormat   Pointer to a format string.
 *  \param  ...       Variable argument list.
 *
 *  \return Number of characters stored.
 */
/*************************************************************************************************/
int SprintF(char *pBuffer, const char *pFormat, ...);

/*************************************************************************************************/
/*!
 *  \brief  Formats a string into a fixed size buffer
 *
 *  \param  pBuffer   Storage for formatted string.
 *  \param  len       Length of the buffer available for output.
 *  \param  pFormat   Pointer to a format string.
 *  \param  ...       Variable argument list.
 *
 *  \return Number of characters stored.
 */
/*************************************************************************************************/
int SnprintF(char *pBuffer, uint32_t len, const char *pFormat, ...);

/*************************************************************************************************/
/*! \brief Outputs a Dump of the supplied Data.
 *
 *  \param dataLength   Length of the Data to Dump.
 *  \param dataPtr      Pointer to the Data to Dump.
 *
 *  \return OSAL_STATUS_SUCCESS upon success or other status value upon failure.
 */
/*************************************************************************************************/
int DumpData(unsigned int dataLength, const unsigned char *dataPtr);

/*************************************************************************************************/
/*! \brief Outputs a Log of the supplied Data.
 *
 *  \param packetType   Type of Packet to Log.
 *  \param dataLength   Length of the Data to Dump.
 *  \param dataPtr      Pointer to the Data to Dump.
 */
/*************************************************************************************************/
void LogData(unsigned char packetType, unsigned int dataLength, const unsigned char *dataPtr);

#ifdef __cplusplus
};
#endif

/*! \} */    /* WSF_UTIL_API */

#endif /* PRINT_H */
