/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */

/*! \file acpi2c.h
 *  \brief This file contains the type assignments and function declarations to support
 *         communications with the Apple authentication coprocessor, version 2.0C and
 *         version 3.0 (default).  Due to changes in the coprocessor, this is not
 *         compatible with earlier versions of the chip.
 */

#ifndef __ACP_I2C_H__
#define __ACP_I2C_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*< ! /brief Uncomment the following line if the 2.0C coprocessor is being supported.
 *#define ACP_20C*/

/**************************************************************************************************
*  Module Defines
**************************************************************************************************/

/*! \name Apple Coprocessor Result Codes
 **@{*/
#define ACP_I2C_RESULT_SUCCESS              0
#define ACP_I2C_RESULT_INVALID_PARAMETER    -1
#define ACP_I2C_RESULT_NOT_OPEN             -2
#define ACP_I2C_RESULT_IN_USE               -3
#define ACP_I2C_RESULT_READ_ERROR           -4
#define ACP_I2C_RESULT_WRITE_ERROR          -5
#define ACP_I2C_RESULT_TIMEOUT              -6
#define ACP_I2C_RESULT_SYSTEM_FAILURE       -7
/**@}*/

/*! \name Apple Coprocessor Register addresses.
 **@{*/
#define ACP_DEVICE_VERSION_REGISTER                           0x00
#define ACP_AUTHENTICATION_REVISION_REGISTER                  0x01
#define ACP_AUTHENTICATION_PROTOCOL_MAJOR_VERSION_REGISTER    0x02
#define ACP_AUTHENTICATION_PROTOCOL_MINOR_VERSION_REGISTER    0x03
#define ACP_DEVICE_ID_REGISTER                                0x04
#define ACP_ERROR_CODE_REGISTER                               0x05
#define ACP_AUTHENTICATION_CONTROL_STATUS_REGISTER            0x10
#define ACP_SIGNATURE_DATA_LENGTH_REGISTER                    0x11    /*!< \brief ACP_2.0C Only */
#define ACP_SIGNATURE_DATA_REGISTER                           0x12    /*!< \brief ACP_2.0C Only */
#define ACP_CHALLENGE_RESPONSE_DATA_LENGTH_REGISTER           0x11    /*!< \brief ACP_3.0 Only */
#define ACP_CHALLENGE_RESPONSE_DATA_REGISTER                  0x12    /*!< \brief ACP_3_0 Only */
#define ACP_CHALLENGE_DATA_LENGTH_REGISTER                    0x20
#define ACP_CHALLENGE_DATA_REGISTER                           0x21
#define ACP_ACCESSORY_CERTIFICATE_DATA_LENGTH_REGISTER        0x30
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_01_REGISTER       0x31
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_02_REGISTER       0x32
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_03_REGISTER       0x33
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_04_REGISTER       0x34
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_05_REGISTER       0x35
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_06_REGISTER       0x36    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_07_REGISTER       0x37    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_08_REGISTER       0x38    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_09_REGISTER       0x39    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_10_REGISTER       0x3A    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_11_REGISTER       0x3B    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_12_REGISTER       0x3C    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_13_REGISTER       0x3D    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_14_REGISTER       0x3E    /*!< \brief ACP_2.0C Only */
#define ACP_ACCESSORY_CERTIFICATE_DATA_PAGE_15_REGISTER       0x3F    /*!< \brief ACP_2.0C Only */
#define ACP_SELF_TEST_CONTROL_STATUS_REGISTER                 0x40
#define ACP_DEVICE_CERTIFICATE_SERIAL_NUMBER_REGISTER         0x4E
#define ACP_DEVICE_CERTIFICATE_DATA_LENGTH_REGISTER           0x50    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_01_REGISTER          0x51    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_02_REGISTER          0x52    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_03_REGISTER          0x53    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_04_REGISTER          0x54    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_05_REGISTER          0x55    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_06_REGISTER          0x56    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_07_REGISTER          0x57    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_CERTIFICATE_DATA_PAGE_08_REGISTER          0x58    /*!< \brief ACP_2.0C Only */
#define ACP_DEVICE_SLEEP_REGISTER                             0x60
/**@}*/
/*! \brief ACP chip register addresses
 */

/*! \name Apple Coprocessor Error Code Values that may be presented via the
 *        Error Code register.
 **@{*/
#define ACP_ERROR_CODE_NO_ERROR                                               0
#define ACP_ERROR_CODE_INVALID_REGISTER_SPECIFIED                             2
#define ACP_ERROR_CODE_SEQUENCE_ERROR                                         5
#define ACP_ERROR_CODE_INVALID_SIGNATURE_LENGTH                               3
#define ACP_ERROR_CODE_INVALID_CHALLENGE_LENGTH                               4
#define ACP_ERROR_CODE_INVALID_CERTIFICATE_LENGTH                             5
#define ACP_ERROR_CODE_INTERNAL_ERROR_DURING_CHALLENGE_RESPONSE_GENERATION    6
/**@}*/

/*! \name Apple Coprocessor Result Code Result Values that may be presented
 *        via the Authentication Control and Status register.
 **@{*/
#define ACP_AUTH_PROC_CONTROL_RESULT_ERROR_MASK            0x80
#define ACP_AUTH_PROC_CONTROL_RESULT_VALUE_MASK            0x70
#define ACP_AUTH_PROC_CONTROL_RESULT_NO_RESULT_PRODUCED    0x00
#define ACP_AUTH_PROC_CONTROL_RESULT_RESPONSE_GENERATED    0x10
/**@}*/

/*! \name Apple Coprocessor Control Values that may be written to the
 *        Authentication Control and Status register.
 **@{*/
#define ACP_AUTH_PROC_CONTROL_NO_EFFECT                                      0x00
#define ACP_AUTH_PROC_CONTROL_START_CHALLENGE_RESPONSE_GENERATION_PROCESS    0x01
/**@}*/

/*! \name Apple Coprocessor Status Values that may be presented via the
 *        Selt-Test Status register.
 **@{*/
#define ACP_SELF_TEST_STATUS_X509_CERTIFICATE_PRESENT    0x80
#define ACP_SELF_TEST_STATUS_PRIVATE_KEY_PRESENT         0x40
/**@}*/
/*! \brief Device information structure.  This structure provides a
 *         aggregated data for information that is obtained from 5
 *          different registers. */
typedef struct
{
  uint8_t devVersion;        /*!< \brief Device Version */
  uint8_t apRevision;        /*!< \brief Device Revision */
  uint8_t apMajorVersion;    /*!< \brief Major Version */
  uint8_t apMinorVersion;    /*!< \brief Minor Version */
  uint8_t deviceId[4];       /*!< \brief Device ID array.  (Big Endian) */
} acpDeviceInfo_t;

#define ACP_DEVICE_INFO_DATA_SIZE    (sizeof(acpDeviceInfo_t))

/*! \brief Challenge response data structure. This structure may be used to
 *         read challenge response data from the device. */
#ifdef ACP_20C
#define ACP_RESPONSE_DATA_SIZE    128
#else
#define ACP_RESPONSE_DATA_SIZE    64
#endif

typedef struct
{
  uint16_t dataLength;                      /*!< \brief Data Length */
  uint8_t  data[ACP_RESPONSE_DATA_SIZE];    /*!< \brief Response data byte array */
} acpChallengeResponseData_t;

#define ACP_CHALLENGE_RESPONSE_DATA_SIZE    sizeof(acpChallengeResponseData_t)

/*! \brief Challenge data structure.  This structure may be used to read or
 *         write the challenge data to/from the device. */
#ifdef ACP_20C
#define ACP_CHALLENGE_DATA_SIZE    128
#else
#define ACP_CHALLENGE_DATA_SIZE    32
#endif

typedef struct
{
  uint16_t dataLength;                       /*!< \brief Data Length */
  uint8_t  data[ACP_CHALLENGE_DATA_SIZE];    /*!< \brief Challenge data byte array */
} acpChallengeData_t;

#define ACP_CHALLENGE_DATA_DATA_SIZE    sizeof(acpChallengeData_t)

/*! \name Constants used in conjunction with the Accessory Certificate data
 **@{*/
#ifdef ACP_20C
#define ACP_MAX_CERTIFICATE_DATA_SIZE        1280
#define ACP_CERTIFICATE_DATA_SEGMENT_SIZE    128
#define ACP_CERTIFICATE_DATA_SEGMENTS        10
#else
#define ACP_MAX_CERTIFICATE_DATA_SIZE        609
#define ACP_CERTIFICATE_DATA_SEGMENT_SIZE    128
#define ACP_CERTIFICATE_DATA_SEGMENTS        5
#endif
/**@}*/

/*! \brief Certificate data structure.  This structure may be used to break
 *         the certificate up into blocks, as it is stored in the device, or
 *         access as one monolithic data array. */
typedef struct
{
  uint16_t dataLength;    /*!< \brief Data Length */
  union                   /*!< \brief Union of data in blocks or single buffer */
  {
    uint8_t dataSeg[ACP_CERTIFICATE_DATA_SEGMENTS][ACP_CERTIFICATE_DATA_SEGMENT_SIZE];
    uint8_t data[ACP_MAX_CERTIFICATE_DATA_SIZE];
  } u;
} acpAccessoryCertificateData_t;

#define ACP_ACCESSORY_CERTIFICATE_DATA_DATA_SIZE    sizeof(acpAccessoryCertificateData_t)

/*! \name Constants used in conjunction with the Serial Number data structure
 **@{*/
#define ACP_DEVICE_SERIAL_NUMBER_DATA_LENGTH        32
/**@}*/

/*! \brief Device Serial Number data structure. This structure is be to read
 *         the serial number from the device.  */
typedef struct
{
  uint8_t data[ACP_DEVICE_SERIAL_NUMBER_DATA_LENGTH];  /*!< \brief Serial Number data array */
} acpDeviceSerialNumber_t;

#define ACP_DEVICE_SERIAL_NUMBER_DATA_SIZE    sizeof(acpDeviceSerialNumber_t)

/*************************************************************************************************/
/*!
 *  \brief  Open the transport to the Apple Authentication Coprocessor.
 *
 *  \param  port    Port number to open
 *
 *  \return Result  Returns zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpOpen(uint32_t port);

/*************************************************************************************************/
/*!
 *  \brief  Closes an open Port.
 *
 *  \return None
 */
/*************************************************************************************************/
void AcpClose(void);

/*************************************************************************************************/
/*!
 *  \brief  Reads the specified number of bytes from the specified ACP register
 *
 *  \param  reg       ACP Register to read
 *  \param  len       Number of bytes to read
 *  \param  pData     Pointer to a buffer to receive the data
 *
 *  \return Result    Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadRegister(uint8_t reg, uint8_t len, uint8_t *pData);

/*************************************************************************************************/
/*!
 *  \brief  Write the specified number of bytes to the specified ACP register
 *
 *  \param  reg       ACP Register to write
 *  \param  len       Number of bytes to write
 *  \param  pData     Pointer to a data to be written
 *
 *  \return Result    Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpWriteRegister(uint8_t reg, uint8_t len, uint8_t *pData);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Device Info from the ACP chip
 *
 *  \param  pDeviceInfo    Pointer to a acpDeviceInfo_t structure to receive the device info
 *
 *  \return Result         Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadDeviceInfo(acpDeviceInfo_t *pDeviceInfo);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Error Code status from the ACP chip
 *
 *  \param  pErrorCode    Pointer to a uint8_t to receive the error Code
 *
 *  \return Result        Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadErrorCode(uint8_t *pErrorCode);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Authentication Status Code from the ACP chip.  If the process was not
 *          successful, the function will return the Error Code indicating the error that
 *          occurred.
 *
 *  \param  pStatus     Pointer to a uint8_t to receive the status byte (Mapped to Error Codes)
 *  \param  pErrorCode  Pointer to a uint8_t to receive the error code.
 *
 *  \return Result      Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadAuthenticationStatus(uint8_t *pStatus, uint8_t *pErrorCode);

/*************************************************************************************************/
/*!
 *  \brief  Start the Authentication Response Generation Process
 *
 *  \param  None
 *
 *  \return Result  Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpExecute(void);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Challenge Response data from the ACP chip.
 *
 *  \param  pResponseData   Pointer to a acpChallengeResponseData_t structure to receive
 *                          response data
 *
 *  \return Result          Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadChallengeResponse(acpChallengeResponseData_t *pResponseData);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Challenge data from the ACP chip.
 *
 *  \param  pChallengeData    Pointer to a acpChallengeData_t structure to receive the challenge
 *                            data
 *
 *  \return Result            Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadChallengeData(acpChallengeData_t *pChallengeData);

/*************************************************************************************************/
/*!
 *  \brief  Write the Challenge data to the ACP chip.
 *
 *  \param  pChallengeData    Pointer to an acpChallengeData_t structure containing the challenge
 *                            data
 *
 *  \return Result            Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpWriteChallengeData(acpChallengeData_t *pChallengeData);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Accessory Certificate data from the ACP chip.
 *
 *  \param  pCertificate  Pointer to a acpAccessoryCertificateData_t structure to receive response
 *                        data
 *
 *  \return Result        Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadAccessoryCertificateData(acpAccessoryCertificateData_t *pCertificate);

/*************************************************************************************************/
/*!
 *  \brief  Reads the Device Certificate Serial Number.
 *
 *  \param  pSerialNumber  Pointer to a acpDeviceSerialNumber_t structure to receive serial number
 *
 *  \return Result        Returns Zero on success or a negative number on failure.
 */
/*************************************************************************************************/
int AcpReadDeviceSerialNumber(acpDeviceSerialNumber_t *pSerialNumber);

#ifdef __cplusplus
};
#endif

#endif

