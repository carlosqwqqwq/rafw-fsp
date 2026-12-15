#ifndef R_BLE_GTL_TYPEDEF_H_
#define R_BLE_GTL_TYPEDEF_H_

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/
#define R_BLE_GTL_GAP_SEC_KEY_LEN				16
#define R_BLE_GTL_ATT_SEC_ENC_KEY_SIZE			16

/***********************************************************************************************************************
 * Enumerations
 **********************************************************************************************************************/
/*Bond event type.*/ 
typedef enum r_ble_gtl_gapc_bond
{
    R_BLE_GTL_GAPC_PAIRING_REQ,         /// Bond Pairing request
    R_BLE_GTL_GAPC_PAIRING_RSP,         /// Respond to Pairing request
    R_BLE_GTL_GAPC_PAIRING_SUCCEED,     /// Pairing Finished information
    R_BLE_GTL_GAPC_PAIRING_FAILED,      /// Pairing Failed information
    R_BLE_GTL_GAPC_TK_EXCH,             /// Used to retrieve pairing Temporary Key
    R_BLE_GTL_GAPC_IRK_EXCH,            /// Used for Identity Resolving Key exchange
    R_BLE_GTL_GAPC_CSRK_EXCH,           /// Used for Connection Signature Resolving Key exchange
    R_BLE_GTL_GAPC_LTK_EXCH,            /// Used for Long Term Key exchange
    R_BLE_GTL_GAPC_REPEATED_ATTEMPT     /// Bond Pairing request issue, Repeated attempt
}r_ble_gtl_gapc_bond_t;


/* Authentication mask */
typedef enum r_ble_gap_auth
{    
    R_BLE_GTL_GAP_AUTH_NONE     = 0,                /// No Flag set
    R_BLE_GTL_GAP_AUTH_BOND     = (1 << 0),         /// Bond authentication
    R_BLE_GTL_GAP_AUTH_MITM     = (1 << 2),         /// Man In the middle protection
    R_BLE_GTL_GAP_AUTH_SEC      = (1 << 3),         /// Secure Connections
    R_BLE_GTL_GAP_AUTH_KEY      = (1 << 4)          /// Keypress Notifications
} r_ble_gap_auth_t;


/* Security Defines */ 
typedef enum gap_sec_req
{
    GAP_NO_SEC = 0x00,              /// No security (no authentication and encryption)
    GAP_SEC1_NOAUTH_PAIR_ENC,       /// Unauthenticated pairing with encryption
    GAP_SEC1_AUTH_PAIR_ENC,         /// Authenticated pairing with encryption
    GAP_SEC2_NOAUTH_DATA_SGN,       /// Unauthenticated pairing with data signing
    GAP_SEC2_AUTH_DATA_SGN,         /// Authentication pairing with data signing
    GAP_SEC1_SEC_PAIR_ENC,          /// Authenticated LE Secure Connections pairing with encryption
    GAP_SEC_UNDEFINED               /// Unrecognized security
}gap_sec_req_t;

typedef enum r_ble_gtl_sleep_mode
{
    R_BLE_GTL_SLEEP_MODE_OFF         = 0x00,
    R_BLE_GTL_SLEEP_MODE_EXTENDED    = 0x01,
    R_BLE_GTL_SLEEP_MODE_DEEP        = 0x02,
    R_BLE_GTL_SLEEP_MODE_HIBERNATION = 0x03,
} r_ble_gtl_sleep_mode_t;

typedef enum r_ble_gtl_sleep_ram_mode
{
    R_BLE_GTL_SLEEP_RAM_MODE_ON  = 0x00,
    R_BLE_GTL_SLEEP_RAM_MODE_OFF = 0x01,
} r_ble_gtl_sleep_ram_mode_t;

typedef enum r_ble_gtl_sleep_status
{
    R_BLE_GTL_SLEEP_STATUS_OK             = 0x00,
    R_BLE_GTL_SLEEP_STATUS_AIR_OP_ONGOING = 0x01,
    R_BLE_GTL_SLEEP_STATUS_INVALID_PARAM  = 0x02,
} r_ble_gtl_sleep_status_t;

#endif /* R_BLE_GTL_TYPEDEF_H_ */
