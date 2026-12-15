/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __HAL_H__
#define __HAL_H__

#include <stddef.h>
#include "osal_types.h"
#include "wsf_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*! \name HAL Result Codes
 **@{*/
#define HAL_FEATURE_NOT_IMPLEMENTED    -100
/**@}*/

/**************************************************************************************************
*  Defines
**************************************************************************************************/
/*! \name ECC Key Generation Types
 **@{*/
#define HAL_ECC_KEY_TYPE_P256    0
#define HAL_ECC_KEY_TYPE_P192    1
/**@}*/

/**************************************************************************************************
*  Public Functions
**************************************************************************************************/

/*************************************************************************************************/
/*!
 *  \brief  Initializes the platform hardware abstraction layer.
 *
 *  \return none.
 */
/*************************************************************************************************/
void HalInit(void);

/*************************************************************************************************/
/*!
 *  \brief  Uninitializes the platform hardware abstraction layer.
 *
 *  \return none.
 */
/*************************************************************************************************/
void HalDeinit(void);

/*****************************************************************************/
/*!
 *  \brief  Puts a single character to the console
 *
 *  \return Result  Returns the character that was written
 */
/*****************************************************************************/
int HalConsolePutChar(uint8_t ch);

/*****************************************************************************/
/*!
 *  \brief  Gets a character from the console port
 *
 *  \return Result  Returns a character that was read or Zero if no
 *                  characters are available.
 */
/*****************************************************************************/
int HalConsoleGetChar(void);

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
int HalConsolePuts(char *pStr);

/*************************************************************************************************/
/*!
 *  \brief  Processes and returns a full line received from the console.
 *
 *  \param  pStr    Pointer to a buffer to receive the input string.
 *  \param  n       Number of bytes available in the input buffer.
 *  \param  stream  Identifies the input stream to receive from.
 *
 *  \return Number of characters sent.
 */
/*************************************************************************************************/
char *HalFgets(char *str, int n, void *stream);

/*************************************************************************************************/
/*!
 *  \brief  Random number generator function.
 *
 *  \param  pDst  Output pointer to hold generated data.
 *  \param  size  Size of data to generate.
 *
 *  \return none.
 */
/*************************************************************************************************/
void HalRand(uint8_t *pDst, unsigned size);

/*************************************************************************************************/
/*!
 *  \brief  Generates the public and private keys needed for the DHKey.
 *
 *  \param  pPubKey   Output pointer to hold the generated public key
 *  \param  pPrivKey  Output pointer to hold the generated private key
 *  \param  keyType   Key type specifying which curve should be used (HAL_ECC_KEY_TYPE_XXX). This
 *                    should always be set to the P256 curve for Bluetooth LE. This should always
 *                    be set to the P256 curve for Bluetooth Classic unless Secure Connections is
 *                    not supported, then it should be set to the P128 curve.
 *
 *  \return result  TRUE on success, FALSE on failure.
 */
/*************************************************************************************************/
bool_t HalCryptoEccGenerateKeys(uint8_t *pPubKey, uint8_t *pPrivKey, uint8_t keyType);

/*************************************************************************************************/
/*!
 *  \brief  Validates the public key.
 *
 *  \param  pPubKey   Pointer to the public key.
 *  \param  keyType   Key type specifying which curve should be used (HAL_ECC_KEY_TYPE_XXX). This
 *                    should always be set to the P256 curve for Bluetooth LE.
 *
 *  \return result  TRUE on success, FALSE on failure.
 */
/*************************************************************************************************/
bool_t HalCryptoEccValidateKey(uint8_t *pPubKey, uint8_t keyType);

/*************************************************************************************************/
/*!
 *  \brief  Generates a DHKey from a provided public key and private key.
 *
 *  \param  pPubKey   Pointer to the public key.
 *  \param  pPrivKey  Pointer to the private key.
 *  \param  pSecret   Output pointer to the hold the generated DHKey.
 *  \param  keyType   Key type specifying which curve should be used (HAL_ECC_KEY_TYPE_XXX). This
 *                    should always be set to the P256 curve for Bluetooth LE.
 *
 *  \return result  TRUE on success, FALSE on failure.
 */
/*************************************************************************************************/
bool_t HalCryptoEccGenDHKey(uint8_t *pPubKey, uint8_t *pPrivKey, uint8_t *pSecret, uint8_t keyType);

#ifdef __cplusplus
};
#endif

#endif /* __HAL_H__ */
