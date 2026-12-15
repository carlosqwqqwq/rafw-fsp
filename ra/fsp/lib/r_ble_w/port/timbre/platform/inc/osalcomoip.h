/*
 * Copyright (c) 2019-2021 T2 Software, Inc. All rights reserved.
 */
#ifndef __OsalComOIpH__
#define __OsalComOIpH__

#include "osal.h"

#ifdef __cplusplus
extern "C" {
#endif

/**************************************************************************************************
*  Defines
**************************************************************************************************/

/* The following define the Error Codes that can be returned by this module. */
#define OSAL_COMOIP_ERROR_SUCCESS                      0
#define OSAL_COMOIP_ERROR_INVALID_PARAMETER            -1
#define OSAL_COMOIP_ERROR_INSUFFICIENT_RESOURCES       -2
#define OSAL_COMOIP_ERROR_UNKNOWN_SYSTEM_ERROR         -3
#define OSAL_COMOIP_ERROR_WINSOCK_LOAD_ERROR           -4
#define OSAL_COMOIP_ERROR_WRONG_WINSOCK_VERSION        -5
#define OSAL_COMOIP_ERROR_WINSOCK_INITIALIZE_ERROR     -6
#define OSAL_COMOIP_ERROR_EVENT_CREATE_FAILURE         -7
#define OSAL_COMOIP_ERROR_MUTEX_CREATE_FAILURE         -8
#define OSAL_COMOIP_ERROR_THREAD_CREATE_FAILURE        -9
#define OSAL_COMOIP_ERROR_THREAD_INIT_FAILURE          -10
#define OSAL_COMOIP_ERROR_SOCKET_CREATE_FAILURE        -11
#define OSAL_COMOIP_ERROR_SOCKET_BIND_FAILURE          -12
#define OSAL_COMOIP_ERROR_OBTAIN_MUTEX_FAILURE         -13
#define OSAL_COMOIP_ERROR_ADD_TO_LIST_FAILURE          -14
#define OSAL_COMOIP_ERROR_RESOLVING_ADDRESS            -15
#define OSAL_COMOIP_ERROR_INVALID_PORT_ID              -16
#define OSAL_COMOIP_ERROR_USER_REJECT                  -17
#define OSAL_COMOIP_ERROR_NOT_IN_CONNECT_STATE         -18
#define OSAL_COMOIP_ERROR_CONNECT_FAILURE              -19
#define OSAL_COMOIP_ERROR_NOT_ALLOWED                  -20
#define OSAL_COMOIP_ERROR_GENERAL_FAILURE              -21
#define OSAL_COMOIP_ERROR_INSUFFICIENT_BUFFER_SPACE    -22
#define OSAL_COMOIP_ERROR_NOT_IMPLEMENTED              -23

/* Bit Flag that denotes that the Data is to be queued to be sent (if this
 * flag is not specified, the function does NOT return until ALL Data bytes
 * have been sent (or an error occurs). */
#define OSAL_COMOIP_SEND_PACKET_ASYNCHRONOUS_FLAG      0x00000001

#define OSAL_COMOIP_MANUAL_READ_DISABLE                0
#define OSAL_COMOIP_MANUAL_READ_ENABLE                 1

/* The following constants represent the Port Open Status Values that are
 * possible in the Open Port Confirmation Event Data Information. */
#define PORT_OPEN_STATUS_SUCCESS                       0x00
#define PORT_OPEN_STATUS_CONNECTION_TIMEOUT            0x01
#define PORT_OPEN_STATUS_CONNECTION_REFUSED            0x02
#define PORT_OPEN_STATUS_UNKNOWN_ERROR                 0x03

#define PORT_CLOSE_INDICATION_REMOTE_CLOSED            0x00
#define PORT_CLOSE_INDICATION_SOCKET_ERROR             0x01
#define PORT_CLOSE_INDICATION_PORT_REMOVED             0x02
#define PORT_CLOSE_INDICATION_UNKNOWN_ERROR            0x03

/**************************************************************************************************
*  Structures
**************************************************************************************************/

/* Event API Types. */
typedef enum
{
  etPortOpenIndication,
  etPortOpenConfirmation,
  etPortCloseIndication,
  etPortDataIndication,
} eventType_t;

/* Port Open Indication Event data structure */
typedef struct _tagPortOpenIndication_t
{
  unsigned int  portId;
  unsigned long networkAddress;
} portOpenIndication_t;

#define PORT_OPEN_INDICATION_SIZE    (sizeof(portOpenIndication_t))

/* Port Open Confirmation Event data structure */
typedef struct _tagPortOpenConfirmation_t
{
  unsigned int portId;
  unsigned int openStatus;
} portOpenConfirmation_t;

#define PORT_OPEN_CONFIRMATION_SIZE    (sizeof(portOpenConfirmation_t))

/* Port Closed Indication Event data structure */
typedef struct _tagPortCloseIndication_t
{
  unsigned int portId;
  unsigned int closeStatus;
} portCloseIndication_t;

#define PORT_CLOSE_INDICATION_SIZE    (sizeof(portCloseIndication_t))

/* Port Data Indication Event data structure */
typedef struct _tagPortDataIndication_t
{
  unsigned int   portId;
  int            dataLength;
  unsigned char *dataPtr;
} portDataIndication_t;

#define PORT_DATA_INDICATION_SIZE    (sizeof(portDataIndication_t))

/* Container structure for Holding all Event Data dispatched
 * in the COMoIP event callback */
typedef struct _tagosalComOIpEventData_t
{
  eventType_t eventDataType;
  int         eventDataSize;
  union
  {
    portOpenIndication_t   *portOpenIndication;
    portOpenConfirmation_t *portOpenConfirmation;
    portCloseIndication_t  *portCloseIndication;
    portDataIndication_t   *portDataIndication;
  } eventData;
} osalComOIpEventData_t;

#define OSAL_COMOIP_EVENT_DATA_DATA_SIZE    (sizeof(osalComOIpEventData_t))

/**************************************************************************************************
*  COMoIP Callback function definition
**************************************************************************************************/

/*! \brief COMoIP event callback function type definition.
 *
 *  This defines the callback function that is used to dispatch COMoIP events to the
 *  registered user.
 *
 *  \param EventData    Pointer to an Event structure that contains information about the
 *                          event.
 *  \param UserParam    User defined parameter that was provided when the COMoIP port was
 *                          established.
 *
 *  \return None
 */
typedef void (*osalComOIpEventCallback_t)(osalComOIpEventData_t *eventData, void *userParam);

/**************************************************************************************************
*  Public API function definitions
**************************************************************************************************/

/*! \brief This function opens a server to listen for connect requests on a specified port.
 *
 *  The server will listen on the specified port for a connection request.
 *  A connect request from a remote client will be accepted it the number of
 *  connected clients is less than the limit.
 *
 *  \param ServerPort      Port number to listen on
 *  \param NumClients      Number of simultaneous clients supported. Zero indicates no limit
 *  \param EventCallback   Function call when an action has occurred on the listen port
 *  \param UserParam       User defined parameter that is to be returned in the Event Callback.
 *
 *  \return PortID   Identifier used to reference the Server.
 */
int OsalComOIpOpenServer(unsigned int serverPort, unsigned int maxClients, osalComOIpEventCallback_t eventCallback, void *userParam);

/*! \brief This function opens a connection to a remote server at the specified
 *        IPv4 address and on the specified port.
 *
 *  \param ServerPort      Port number of the remote server.
 *  \param NetworkAddress  IPv4 address of the remote server.
 *  \param EventCallback   Function call when an action has occurred on the port
 *  \param UserParam       User defined parameter that is to be returned in the Event Callback.
 *
 *  \return PortID used to reference the Client.
 */
int OsalComOIpOpenRemotePort(unsigned int serverPort, unsigned int networkAddress, osalComOIpEventCallback_t eventCallback, void *userParam);

/*! \brief This function closes the specified port.
 *
 *  \param PortID    Identifier of the Port to be closed
 *
 *  \return Zero on success or a negative number on failure
 */
int OsalComOIpClosePort(int portId);

/*! \brief This function send the specified data to the remote device
 *
 *  \param PortID       Identifier of the Port on which the data is to be sent
 *  \param DataPtr      Pointer to the data to be sent.
 *  \param DataLength   Length of the data to be sent.
 *
 *  \return The number of bytes sent on success or a negative number on failure
 */
int OsalComOIpSendData(int portId, unsigned char *data, unsigned int dataLength);

/*! \brief This function retrieves the Name and IP address of the default interface.
 *         NOTE: This function has beed deprecated due to it's limited usefulness
 *               and complexity to determine when a socket is bound to multiple
 *               intrerfaces.
 *
 *  \param networkInterface  Character pointer to receive the name on the interface
 *  \param NetworkAddress    Pointer to receive the IPv4 Address assigned to the interface.
 *
 *  \return Zero on success or a negative number on failure
 */
int OsalComOIpGetLocalNetworkAddress(char *networkInterface, unsigned int *networkAddress);

/*! \brief This function retrieves the IP address of the remote device
 *
 *  \param PortID          Identifier of the port to be queried
 *  \param NetworkAddress  Pointer to receive the IPv4 Address of the remote device
 *
 *  \return Zero on success or a negative number on failure
 */
int OsalComOIpGetPeerNetworkAddress(int portId, unsigned int *networkAddress);

/*! \brief This function retrieves the Name of the remote device
 *
 *  \param PortID       Identifier of the port to be queried
 *  \param Buffer       Character pointer to receive the name of the remote device
 *  \param BufferLength Length of the Buffer to receive the name
 *
 *  \return Zero on success or a negative number on failure
 */
int OsalComOIpGetPeerName(int portId, char *buffer, int bufferLength);

/*! \brief Utility function to convert an IPv4 string onto an IPv4 integer value
 *
 *  Accepts a string of the format "a.b.c.d", and returns the Address (in host
 *  format).  Host format means that for an IP Address of 1.2.3.4 will retern
 *  a value of 0x01020304, (i.e. Big Endian).
 *
 *  \param Buffer          Character pointer to IPv4 formatted string
 *  \param NetworkAddress  Pointer to an integer to receive the converted IP address
 *
 *  \return Zero on success or a negative number on failure
 */
int OsalComOIpConvertStringToNetworkAddress(char *buffer, unsigned int *networkAddress);

/*! \brief Utility function to convert an IPv4 integer value onto an IPv4 string
 *
 *  Network Address is converted to a string of the format "a.b.c.d".
 *
 *  \param NetworkAddress  Integer representative of an IPv4 address
 *  \param Buffer          Character pointer to receive the IPv4 formatted string
 *  \param BufferLength    Length of the Buffer to receive the formatted string
 *
 *  \return Zero on success or a negative number on failure
 */
int OsalComOIpConvertNetworkAddressToString(unsigned int networkAddress, char *buffer, unsigned int bufferLength);

#ifdef __cplusplus
};
#endif

#endif

