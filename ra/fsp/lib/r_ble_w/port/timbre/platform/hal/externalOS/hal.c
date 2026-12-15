/**
 ****************************************************************************************
 *
 * @file
 *
 * @brief
 *
 * Copyright (C) 2023 Dialog Semiconductor.
 * This computer program includes Confidential, Proprietary Information
 * of Dialog Semiconductor. All Rights Reserved.
 *
 ****************************************************************************************
 */
#include "hal.h"

#define SW_SUPPORT                               1
#define FSP_NATIVE_SUPPORT                       2

#ifndef CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT
 #define CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT    SW_SUPPORT
#endif

#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
 #include <stdlib.h>
 #include <string.h>

/* uECC is not provided by the BT stack for the external OS target. */
 #include "uECC.h"
#endif

/**************************************************************************************************
 *  Defines
 **************************************************************************************************/
#define CTRL_C    0x03
#define BS        0x08
#define LF        0x0A
#define CR        0x0D
#define SPACE     0x20
#define TILDA     0x7E

/**************************************************************************************************
 *  Private functions
 **************************************************************************************************/

/*************************************************************************************************/

/*!
 *  \brief  Random number generator function for ECC operations.
 *
 *  \param  pDst  Output pointer to hold generated data.
 *  \param  size  Size of data to generate.
 *
 *  \return Must return one to indicate success.
 */

/*************************************************************************************************/
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
static int HalCryptoEccRng (uint8_t * pDst, unsigned size)
{
    HalRand(pDst, size);

    return 1;
}

#endif

/**************************************************************************************************
 *  Public functions
 **************************************************************************************************/

/*************************************************************************************************/

/*!
 *  \brief  Initializes the platform hardware abstraction layer.
 *
 *  \return none.
 */

/*************************************************************************************************/
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
void HalInit (void)
{
    /* Set the RNG function for uECC operations */
    uECC_set_rng(HalCryptoEccRng);
}

#endif

/*************************************************************************************************/

/*!
 *  \brief  Uninitializes the platform hardware abstraction layer.
 *
 *  \return none.
 */

/*************************************************************************************************/
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
void HalDeinit (void)
{
    /* Clear the RNG function for uECC operations */
    uECC_set_rng(NULL);
}

#endif

/*****************************************************************************/

/*!
 *  \brief  Puts a single character to the console
 *
 *  \return Result  Returns the character that was written
 */

/*****************************************************************************/
int HalConsolePutChar (uint8_t ch)
{
    char pStr[2];

    pStr[0] = (char)ch;
    pStr[1] = '\0';

    return HalConsolePuts(pStr);
}

/*****************************************************************************/

/*!
 *  \brief  Gets a character from the console port
 *
 *  \return Result  Returns a character that was read or Zero if no
 *                  characters are available.
 */

/*****************************************************************************/
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
int HalConsoleGetChar (void)
{
    char c = 0;

    return (int) c;
}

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
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
int HalConsolePuts (char * pStr)
{
    int num = 0;

    (void)pStr;

    return num;
}

#endif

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
char * HalFgets (char * pStr, int n, void * stream)
{
    bool_t done;
    int    ndx;
    char   ch;

    (void)stream;

    /* Verify that the parameters passed in appear valid and reserve a space
     * for a NULL terminator. */
    if ((pStr) && (n--))
    {
        /* Null terminate the string. */
        *pStr = 0;

        /* Loop and compile a line until a <CR>, <LF> or <CTRL-C> is received. */
        ndx  = 0;
        done = FALSE;
        while ((!done) && (ndx <= n))
        {
            ch = (char)HalConsoleGetChar();
            if (!ch)
            {
                continue;
            }

            if ((ch == CTRL_C) || (ch == BS) || (ch == LF) || (ch == CR) || ((ch >= SPACE) && (ch <= TILDA)))
            {
                /* Check to see if the character was a <CTRL-C> */
                if (ch == CTRL_C)
                {
                    done = TRUE;
                    pStr = NULL;
                    continue;
                }

                /* Check to see if this is a <BACKSPACE> */
                if (ch == BS)
                {
                    /* Don't back up past the beginning of the line */
                    if (ndx)
                    {
                        /* Remove the last character and erase the screen character.  */
                        ndx--;
                        pStr[ndx] = 0;
                        HalConsolePutChar((uint8_t)ch);
                        HalConsolePutChar(' ');
                        HalConsolePutChar((uint8_t)ch);
                    }
                }
                else
                {
                    /* If we are at the end of the string then don't insert the
                     * character. */
                    if (ndx < n)
                    {
                        /* Add the new character and terminate. */
                        pStr[ndx++] = ch;
                        pStr[ndx]   = 0;
                        HalConsolePutChar((uint8_t)ch);
                    }

                    /* Check to see if we should exit. */
                    if ((ch == LF) || (ch == CR))
                    {
                        HalConsolePutChar('\n');
                        done = TRUE;
                    }
                }
            }
        }
    }

    return pStr;
}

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
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
void HalRand (uint8_t * pDst, unsigned size)
{
    uint32_t      rand_num;
    static bool_t seed_init = FALSE;

    if (!seed_init)
    {
        /* Set an initial seed - Systems without TRNG support should
         *  update their random generator function with a proper seed. */
        srand((unsigned int) 0x12345678);
        seed_init = TRUE;
    }

    if (pDst && size)
    {
        while (size)
        {
            rand_num = (uint32_t)rand();
            if (size < 4)
            {
                memcpy(pDst, &rand_num, size);
                size = 0;
            }
            else
            {
                memcpy(pDst, &rand_num, 4);
                pDst += 4;
                size -= 4;
            }
        }
    }
}

#endif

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
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
bool_t HalCryptoEccGenerateKeys (uint8_t * pPubKey, uint8_t * pPrivKey, uint8_t keyType)
{
    bool_t result = FALSE;

    /* Verify the key pointers are not NULL */
    if ((pPubKey) && (pPrivKey))
    {
        /* Generate the keys */
        result = (bool_t) uECC_make_key(pPubKey,
                                        pPrivKey,
                                        (keyType == HAL_ECC_KEY_TYPE_P192) ? uECC_secp192r1() : uECC_secp256r1());
    }

    return result;
}

#endif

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
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
bool_t HalCryptoEccValidateKey (uint8_t * pPubKey, uint8_t keyType)
{

    /* Function returns 1 if key is valid, 0 if not */
    return (bool_t)uECC_valid_public_key(pPubKey, (keyType == HAL_ECC_KEY_TYPE_P192) ? uECC_secp192r1() : uECC_secp256r1());
}

#endif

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
#if (CFG_PORT_TIMBRE_PLATFORM_HAL_SUPPORT == SW_SUPPORT)
bool_t HalCryptoEccGenDHKey (uint8_t * pPubKey, uint8_t * pPrivKey, uint8_t * pSecret, uint8_t keyType)
{

    /* Function return 1 if key generation was successful, 0 if not */
    return (bool_t)uECC_shared_secret(pPubKey,
                              pPrivKey,
                              pSecret,
                              (keyType == HAL_ECC_KEY_TYPE_P192) ? uECC_secp192r1() : uECC_secp256r1());
}

#endif

