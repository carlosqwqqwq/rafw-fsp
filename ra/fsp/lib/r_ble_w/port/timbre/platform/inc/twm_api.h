/*
 * Copyright (c) 2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __TWM_H__
#define __TWM_H__

#include "wsf_types.h"
#include "wsf_msg.h"

#ifdef __cplusplus
extern "C" {
#endif

/**************************************************************************************************
*  Defines
**************************************************************************************************/

/** \anchor TWM_RESULT_CODES
 *  \name True Wireless Manager result codes
 **@{*/
#define TWM_RESULT_SUCCESS                      0
#define TWM_RESULT_ERROR_INVALID_PARAMETER      -1
#define TWM_RESULT_ERROR_NOT_INITIALIZED        -2
#define TWM_RESULT_ERROR_ALREADY_INITIALIZED    -3
#define TWM_RESULT_ERROR_NO_RESOURCES           -4
#define TWM_RESULT_ERROR_NOT_ALLOWED            -5
#define TWM_RESULT_ERROR_TRANSPORT_ERROR        -6
/**@}*/

/** \anchor TWM_ROLE
 *  \name True Wireless Manager role.
 **@{*/
#define TWM_ROLE_PRIMARY      0x00
#define TWM_ROLE_SECONDARY    0x01
/**@}*/

/**************************************************************************************************
*  Type Declarations
**************************************************************************************************/

/*! \brief True Wireless Manager Events */
typedef enum
{
  TWM_EVT_DISABLED_IND,               /*!< \brief Peer device has disconnected and TWS is no longer active */
  TWM_EVT_ENABLED_IND,                /*!< \brief Peer device has connected and TWS is active.  The event's
                                       *          hdr.param will contain the active role. */
  TWM_EVT_PREPARE_HANDOFF_IND,        /*!< \brief Notification to prepare to handoff */
  TWM_EVT_START_HANDOFF_IND,          /*!< \brief Notification to start handoff */
  TWM_EVT_HANDOFF_CMPLT_IND,          /*!< \brief Handoff is complete */
  TWM_EVT_HANDOFF_ABORT_IND,          /*!< \brief Abort the current handoff */
  TWM_EVT_ROLE_CHANGE_IND,            /*!< \brief True wireless role has changed. The event's
                                       *          hdr.param will contain the new role. */
} twmEvtType_t;

/*! \brief True Wireless Manager Callback Events */
typedef union
{
  wsfMsgHdr_t hdr;                 /*!< \brief Message header */
} twmMsg_t;

/*! \brief Callback prototype for messages */
typedef void (*twmMsgHandler_t)(twmMsg_t *pMsg);

/*! \brief Callback prototype for peer data */
typedef void (*twmDataHandler_t)(uint16_t len, uint8_t *pData);

/**************************************************************************************************
*  Public Functions
**************************************************************************************************/

/*************************************************************************************************/
/*!
 *  \brief  Initializes the True Wireless Manager.
 *
 *  \return  True Wireless Manager result code defined in \ref TWM_RESULT_CODES.
 */
/*************************************************************************************************/
int TwmInit(void);

/*************************************************************************************************/
/*!
 *  \brief  Uninitializes the True Wireless Manager and free all resources.
 *
 *  \return None.
 */
/*************************************************************************************************/
void TwmDeinit(void);

/*************************************************************************************************/
/*!
 *  \brief  Registers callbacks with the True Wireless Manager.
 *
 *  \param  msgHandler   Callback function for TWM message events.
 *  \param  dataHandler  Callback function for TWM data.
 *
 *  \return None.
 */
/*************************************************************************************************/
void TwmRegister(twmMsgHandler_t msgHandler, twmDataHandler_t dataHandler);

/*************************************************************************************************/
/*!
 *  \brief  Notifies the True Wireless Manager that the Bluetooth host has suspended.
 *
 *  \return None.
 */
/*************************************************************************************************/
void TwmBtSuspended(void);

/*************************************************************************************************/
/*!
 *  \brief  Notifies the True Wireless Manager that the Bluetooth host has resumed.
 *
 *  \return None.
 */
/*************************************************************************************************/
void TwmBtResumed(void);

/*************************************************************************************************/
/*!
 *  \brief  Sends data to the peer device using the True Wireless Manager.
 *
 *  \param  len    Data length.
 *  \param  pData  Data to send.
 *
 *  \return  True Wireless Manager result code defined in \ref TWM_RESULT_CODES.
 */
/*************************************************************************************************/
int TwmBtSendData(uint16_t len, uint8_t *pData);

/*************************************************************************************************/
/*!
 *  \brief  Notifies the True Wireless Manager that the Bluetooth host data has synchronized.
 *
 *  \return None.
 */
/*************************************************************************************************/
void TwmBtSynced(void);

/*************************************************************************************************/
/*!
 *  \brief  Sets the True Wireless Manager role. If the peer devices are already connected, then
 *          this will initiate a handoff.
 *
 *  \param  role  Role to set.
 *
 *  \return  True Wireless Manager result code defined in \ref TWM_RESULT_CODES.
 */
/*************************************************************************************************/
int TwmSetRole(uint8_t role);

/*************************************************************************************************/
/*!
 *  \brief  Aborts a handoff if one is ongoing.
 *
 *  \return  None.
 */
/*************************************************************************************************/
void TwmAbortHandoff(void);

#ifdef __cplusplus
};
#endif

#endif /* __TWM_H__ */
