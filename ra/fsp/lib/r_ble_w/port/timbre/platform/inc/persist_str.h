/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef _PERSIST_H_
#define _PERSIST_H_

#include "osal.h"
#include "util/bda.h"
#include "hci_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**************************************************************************************************
*  Defines
**************************************************************************************************/
#define PS_RESULT_SUCCESS                   0
#define PS_RESULT_ALREADY_INITIALIZED       -1
#define PS_RESULT_INVALID_PARAMETER         -2
#define PS_RESULT_INSUFFICIENT_RESOURCES    -3
#define PS_RESULT_WAIT_TIMEOUT              -4
#define PS_RESULT_INVALID_DATA_FILE         -5
#define PS_RESULT_INVALID_LIST_ID           -6
#define PS_RESULT_INSUFFICIENT_MEMORY       -7
#define PS_RESULT_RESOURCE_FAILURE          -8
#define PS_RESULT_ENTRY_NOT_FOUND           -9

#define PS_TAG_LEN_MAX                      0xFF

#define RAND8_LEN                           8
#define KEY_LEN                             16
#define PRIVATE_KEY_LEN                     32
#define PS_USER_TOKEN_LEN                   1

/**************************************************************************************************
*  Structures
**************************************************************************************************/
typedef unsigned char dbHash_t[16];

typedef enum psTag
{
  psIgnore,
  psCccd,
  psLocalIrk,
  psBondInfo,
  psUser,
  psDbHash,
  psGatt,
  psRpa,
  psLinkKey,
  psWsfNvmOffset,
  psGattCl,
  psLastTag = 0xFE,
  psEmpty   = 0xFF
} psTag_t;

typedef struct _PSEntryHeader
{
  uint8_t tag;
  uint8_t length;
} psEntryHeader_t;

#define PS_ENTRY_HEADER_DATA_SIZE    (sizeof(psEntryHeader_t))
#define PS_ENTRY_DATA_SIZE(_x)    (sizeof(psEntryHeader_t) + (_x))

typedef struct
{
  uint8_t handle[2];
  uint8_t value[2];
} psCccdEntry_t;

#define PS_CCCD_ENTRY_DATA_SIZE(_x)    (sizeof(psCccdEntry_t) * (_x))

typedef struct
{
  psEntryHeader_t header;
  bdAddr_t        bdAddr;
  psCccdEntry_t   entry[1];
} psCccdInfo_t;

#define PS_CCCD_INFO_DATA_SIZE(_x)    (offsetof(psCccdInfo_t, entry) + PS_CCCD_ENTRY_DATA_SIZE((_x)))
#define PS_CCCD_LENGTH(_x)            (PS_CCCD_INFO_DATA_SIZE(_x) - PS_ENTRY_HEADER_DATA_SIZE)
#define PS_CCCD_NUM_ENTRIES(_x)       (((_x) - sizeof(bdAddr_t)) / PS_CCCD_ENTRY_DATA_SIZE(1))

typedef struct
{
  psEntryHeader_t header;
  uint8_t         irk[KEY_LEN];
} psLocalIrkInfo_t;

#define PS_LOCAL_IRK_INFO_DATA_SIZE    (sizeof(psLocalIrkInfo_t))
#define PS_LOCAL_IRK_LENGTH            (PS_LOCAL_IRK_INFO_DATA_SIZE - PS_ENTRY_HEADER_DATA_SIZE)

/*! \brief LTK data type. */
typedef struct
{
  uint8_t  key[KEY_LEN];    /*!< \brief LTK */
  uint8_t  rand[RAND8_LEN]; /*!< \brief Rand */
  uint16_t ediv;            /*!< \brief EDIV */
} psSecLtk_t;

/*! \brief CSRK data type. */
typedef struct
{
  uint8_t key[KEY_LEN];   /*!< \brief CSRK */
} psSecCsrk_t;

/*! \brief IRK data type. */
typedef struct
{
  uint8_t key[KEY_LEN];   /*!< \brief IRK*/
} psSecIrk_t;

typedef struct
{
  psEntryHeader_t header;
  bdAddr_t        bdAddr;
  uint8_t         securityLevel;
  psSecLtk_t      ltk;
  psSecCsrk_t     csrk;
} psBondInfo_t;

#define PS_BOND_INFO_DATA_SIZE    (sizeof(psBondInfo_t))
#define PS_BOND_LENGTH            (PS_BOND_INFO_DATA_SIZE - PS_ENTRY_HEADER_DATA_SIZE)

typedef struct
{
  psEntryHeader_t header;
  uint8_t         token;
  uint8_t         userData[1];
} psUserInfo_t;

#define PS_USER_INFO_DATA_SIZE(_x)    (offsetof(psUserInfo_t, userData) + (_x))
#define PS_USER_LENGTH(_x)            (PS_USER_INFO_DATA_SIZE(_x) - PS_ENTRY_HEADER_DATA_SIZE)

typedef struct
{
  psEntryHeader_t header;
  dbHash_t        databaseHash;
} psDatabaseHashInfo_t;

#define PS_DB_HASH_INFO_DATA_SIZE    (sizeof(psDatabaseHashInfo_t))
#define PS_DB_HASH_LENGTH            (PS_DB_HASH_INFO_DATA_SIZE - PS_ENTRY_HEADER_DATA_SIZE)

typedef struct
{
  psEntryHeader_t header;
  bdAddr_t        bdAddr;
  uint8_t         csf[1];
  uint8_t         dbHash[16];
} psGattInfo_t;

#define PS_GATT_INFO_DATA_SIZE    (sizeof(psGattInfo_t))
#define PS_GATT_LENGTH            (PS_GATT_INFO_DATA_SIZE - PS_ENTRY_HEADER_DATA_SIZE)

typedef struct
{
  psEntryHeader_t header;
  bdAddr_t        identityAddr;
  uint8_t         addrType;
  psSecIrk_t      peerIrk;
  psSecIrk_t      localIrk;
} psResPrivAddrInfo_t;

#define PS_RPA_INFO_DATA_SIZE    (sizeof(psResPrivAddrInfo_t))
#define PS_RPA_LENGTH            (PS_RPA_INFO_DATA_SIZE - PS_ENTRY_HEADER_DATA_SIZE)

typedef struct
{
  psEntryHeader_t header;
  bdAddr_t        bdAddr;
  uint8_t         keyType;
  uint8_t         linkKey[KEY_LEN];
} psLinkKeyInfo_t;

#define PS_LINK_KEY_INFO_DATA_SIZE    (sizeof(psLinkKeyInfo_t))
#define PS_LINK_KEY_INFO_LENGTH       (sizeof(psLinkKeyInfo_t) - PS_ENTRY_HEADER_DATA_SIZE)

#define PS_GATT_CL_TYPE_START         0x00
#define PS_GATT_CL_TYPE_SVC           0x01
#define PS_GATT_CL_TYPE_CONT          0x02

typedef struct
{
  psEntryHeader_t header;
  uint8_t         type;
  bdAddr_t        bdAddr;
  uint8_t         numSvcs;
} psGattClStartInfo_t;

#define PS_GATT_CL_START_INFO_TAG_LENGTH    (sizeof(psGattClStartInfo_t) - PS_ENTRY_HEADER_DATA_SIZE)

typedef struct
{
  psEntryHeader_t header;
  uint8_t         type;
  uint8_t         len[2];
  uint8_t         data[1];
} psGattClSvcInfo_t;

#define PS_GATT_CL_SVC_INFO_TAG_LENGTH(_x)     ((_x) + sizeof(psGattClSvcInfo_t) - PS_ENTRY_HEADER_DATA_SIZE - 1)
#define PS_GATT_CL_SVC_INFO_DATA_OFFSET        (offsetof(psGattClSvcInfo_t, data))
#define PS_GATT_CL_SVC_INFO_DATA_LENGTH(_x)    ((_x) - 3)
#define PS_GATT_CL_SVC_INFO_DATA_LENGTH_MAX    (255 - PS_GATT_CL_SVC_INFO_TAG_LENGTH(0))

typedef struct
{
  psEntryHeader_t header;
  uint8_t         type;
  uint8_t         data[1];
} psGattClContInfo_t;

#define PS_GATT_CL_CONT_INFO_TAG_LENGTH(_x)     ((_x) + sizeof(psGattClContInfo_t) - PS_ENTRY_HEADER_DATA_SIZE - 1)
#define PS_GATT_CL_CONT_INFO_DATA_OFFSET        (offsetof(psGattClContInfo_t, data))
#define PS_GATT_CL_CONT_INFO_DATA_LENGTH(_x)    ((_x) - 1)
#define PS_GATT_CL_CONT_INFO_DATA_LENGTH_MAX    (255 - PS_GATT_CL_CONT_INFO_TAG_LENGTH(0))

typedef union
{
  psGattClStartInfo_t start;
  psGattClSvcInfo_t   svc;
  psGattClContInfo_t  cont;
} psGattClInfo_t;

/**************************************************************************************************
*  Function Prototypes
**************************************************************************************************/

/*************************************************************************************************/
/*!
 *  \brief  Initialize the Persistent Store Module.
 *
 *  \param  listId      Identifier of the List to initialize.
 *
 *  \return Return Code
 */
/*************************************************************************************************/
int PersistInit(uint16_t listId);

/*************************************************************************************************/
/*!
 *  \brief  Cleanup the Persistent Store Module.
 *
 *  \param  listId      Identifier of the List to initialize.
 *
 *  \return None.
 */
/*************************************************************************************************/
void PersistDeinit(uint8_t listId);

/*************************************************************************************************/
/*!
 *  \brief  Insert an item into the list. Any existing entries for this tag will be overwritten.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  psEntry     Pointer to information to save in the Persistent Store Data.
 *                      * NOTE * Only a pointer to the header is passed.  The amount of data
 *                               available is determined by the Length value specified in the
 *                               Header.
 *
 *  \return Result      Returns the number bytes added to the list on success or a negative error
 *                      code on failure.
 */
/*************************************************************************************************/
int PersistPutData(uint16_t listId, psEntryHeader_t *psEntry);

/*************************************************************************************************/
/*!
 *  \brief  Appends an item into the list. Existing entries for this tag will remain, which means
 *          this function can be used to add multiple persistent entries for the same tag.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  psEntry     Pointer to information to save in the Persistent Store Data.
 *                      * NOTE * Only a pointer to the header is passed.  The amount of data
 *                               available is determined by the Length value specified in the
 *                               Header.
 *
 *  \return Result      Returns the number bytes added to the list on success or a negative error
 *                      code on failure.
 */
/*************************************************************************************************/
int PersistAppendData(uint16_t listId, psEntryHeader_t *psEntry);

/*************************************************************************************************/
/*!
 *  \brief  Returns the information of a specific list item.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  psEntry     Pointer to information needed to locate a specific entry.  This
 *                      parameter will additionally receive the data of the item.
 *                      * NOTE * Only a pointer to the header is passed.  The amount of data
 *                               available is determined by the Length value specified in the
 *                               Header.
 *                      * NOTE * If called with the Length value set to Zero, the Length value
 *                               will be set to the amount of buffer required to retrieve the
 *                               item.
 *
 *  \return Result      Returns Zero on success or a negative error code on failure.
 */
/*************************************************************************************************/
int PersistGetData(uint16_t listId, psEntryHeader_t *psEntry);

/*************************************************************************************************/
/*!
 *  \brief  Returns the information of a specific list item.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  psEntry     Pointer containing the tag to find and outputs the found value upon
 *                      success.
 *  \param  index       Index of the entry to find.
 *
 *  \return Result      Returns Zero on success or a negative error code on failure.
 */
/*************************************************************************************************/
int PersistGetDataByIndex(uint16_t listId, psEntryHeader_t *psEntry, uint8_t index);

/*************************************************************************************************/
/*!
 *  \brief  Removes items from a list matching an entry.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  psEntry     Pointer to information needed to locate a specific entry.
 *                      * NOTE * Only a pointer to the header is passed.  The amount of data
 *                               available is determined by the Length value specified in the
 *                               Header.
 *
 *  \return Result      Returns Zero on success or a negative error code on failure.
 */
/*************************************************************************************************/
int PersistDeleteData(uint16_t listId, psEntryHeader_t *psEntry);

/*************************************************************************************************/
/*!
 *  \brief  Removes an item from a list matching an entry and index.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  psEntry     Pointer to information needed to locate a specific entry.
 *                      * NOTE * Only a pointer to the header is passed.  The amount of data
 *                               available is determined by the Length value specified in the
 *                               Header.
 *  \param  index       Index of the entry to delete.
 *
 *  \return Result      Returns Zero on success or a negative error code on failure.
 */
/*************************************************************************************************/
int PersistDeleteDataByIndex(uint16_t listId, psEntryHeader_t *psEntry, uint8_t index);

/*************************************************************************************************/
/*!
 *  \brief  Get the size of the List in Bytes.
 *
 *  \param  listId      Identifier of the List to operate on.
 *  \param  inUse       Flag to control whether the return parameter represents the total number
 *                      of NVM used or the number of byte In-Use by valid entries.
 *
 *  \return Result      Returns the number of bytes in the list on success or a negative error
 *                      code on failure.
 */
/*************************************************************************************************/
int PersistGetDataSize(uint16_t listId, bool_t inUse);

/*************************************************************************************************/
/*!
 *  \brief  Removes unused entries from the list.
 *
 *  \param  listId      Identifier of the List to operate on.
 *
 *  \return Result      Returns the number of bytes in the list on success or a negative error
 *                      code on failure.
 */
/*************************************************************************************************/
int PersistGarbageCollection(uint16_t listId);

/*************************************************************************************************/
/*!
 *  \brief  Removes all entries from the list.
 *
 *  \param  listId      Identifier of the List to operate on.
 *
 *  \return Result      Returns Zero on success and a non-zero error code on failure.
 */
/*************************************************************************************************/
int PersistEraseAll(uint16_t listId);

#ifdef __cplusplus
};
#endif

#endif

