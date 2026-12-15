/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef VIRT_SNIFF_H_
#define VIRT_SNIFF_H_

#include "osal.h"

#ifdef __cplusplus
extern "C" {
#endif

/*! \brief Virtual Sniff function control definitions */
#define LOG_FILENAME_EXTENTION_LENGTH    7                                          /*!< \brief Maximum file extension length */
#define MAX_LOG_FILENAME_LENGTH          MAX_PATH - LOG_FILENAME_EXTENTION_LENGTH   /*!< \brief Maximum filename length */
#define DEFAULT_LOG_FILENAME             "sniff_file.log"                           /*!< \brief Default sniff log filename */

/*! \brief Uncomment define or use -D MAKE_FILENAME_UNIQUE compiler option
 *         to add Time information to the filename */
/*#define MAKE_FILENAME_UNIQUE    / *!< \brief Compiler Define to Append Time to filename * / */

/*! \brief Virtual Sniff function Error Codes */
#define SNIFF_ERROR_SUCCESS                   0
#define SNIFF_ERROR_INVALID_PARAMETER         -1
#define SNIFF_ERROR_NAME_LENGTH_EXCEEDED      -2
#define SNIFF_ERROR_INSUFFICIENT_RESOURCES    -3
#define SNIFF_ERROR_FILE_CREATION_ERROR       -4

/*! \brief Virtual Sniff Packet Direction Values */
#define PACKET_DIRECTION_OUT                  0
#define PACKET_DIRECTION_IN                   1

/*************************************************************************************************/
/*!
 * \brief Initialize the local variables.
 *
 * \param   None
 *
 * \note    Called when module is first used.
 *
 * \returns Boolean indicating success or failure.
 */
/*************************************************************************************************/
bool_t InitModule(void);

/*************************************************************************************************/
/*!
 * \brief Utility function to cleanup any allocated memory.
 *
 * \returns None
 */
/*************************************************************************************************/
void CleanupModule(void);

/*************************************************************************************************/
/*!
 * \brief Initializes the Sniff functions
 *
 * \param   logFileName    ASCIIZ String that represents the name of the
 *                         file that will be used to save the logged data.
 *
 * \returns Result         Zero on success or a negative value on failure.
 */
/*************************************************************************************************/
int InitializeSniff(const char *logFileName);

/*************************************************************************************************/
/*!
 * \brief Cleans up the Sniff module
 *
 * \param   None
 *
 * \returns None
 */
/*************************************************************************************************/
void CleanupSniff(void);

/*************************************************************************************************/
/*!
 * \brief Log HCI Command Data
 *
 * \param   dataLength   Byte Length of the Data to Log
 * \param   dataPtr      Pointer to a Byte Array that contains the Data.
 *
 * \returns None
 */
/*************************************************************************************************/
void LogHciCommand(uint16_t dataLength, const uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 * \brief Log HCI ACL Data
 *
 * \param   direction    Zero for Host to Controller and One for Controller to Host
 * \param   dataLength   Byte Length of the Data to Log
 * \param   dataPtr      Pointer to a Byte Array that contains the Data.
 *
 * \returns None
 */
/*************************************************************************************************/
void LogHciAclData(uint8_t direction, uint16_t dataLength, const uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 * \brief Log HCI Event Data
 *
 * \param   dataLength   Byte Length of the Data to Log
 * \param   dataPtr      Pointer to a Byte Array that contains the Data.
 *
 * \returns None
 */
/*************************************************************************************************/
void LogHciEvent(uint16_t dataLength, const uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 * \brief Log HCI SCO Data
 *
 * \param   direction    Zero for Host to Controller and One for Controller to Host
 * \param   dataLength   Byte Length of the Data to Log
 * \param   dataPtr      Pointer to a Byte Array that contains the Data.
 *
 * \returns None
 */
/*************************************************************************************************/
void LogHciScoData(uint8_t direction, uint16_t dataLength, const uint8_t *dataPtr);

/*************************************************************************************************/
/*!
 * \brief Log HCI ISO Data
 *
 * \param   direction    Zero for Host to Controller and One for Controller to Host
 * \param   dataLength   Byte Length of the Data to Log
 * \param   dataPtr      Pointer to a Byte Array that contains the Data.
 *
 * \returns None
 */
/*************************************************************************************************/
void LogHciIsoData(uint8_t direction, uint16_t dataLength, const uint8_t *dataPtr);

#ifdef __cplusplus
};
#endif

#endif


