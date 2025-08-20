#ifndef DIAGCMD_H
#define DIAGCMD_H

#include <cstdint>
#include <vector>
#include <string>

namespace diagcmd {

// Diag command constants
const uint8_t DIAG_VERNO_F              = 0x00;
const uint8_t DIAG_STATUS_F             = 0x0c;
const uint8_t DIAG_LOG_F                = 0x10; // Log packet Request/Response
const uint8_t DIAG_BAD_CMD_F            = 0x13;
const uint8_t DIAG_DIAG_VER_F           = 0x1c; // Version response
const uint8_t DIAG_TS_F                 = 0x1d;
const uint8_t DIAG_SUBSYS_CMD_F         = 0x4b;
const uint8_t DIAG_EVENT_REPORT_F       = 0x60; // Static Event reporting
const uint8_t DIAG_STATUS_SNAPSHOT_F    = 0x63;
const uint8_t DIAG_LOG_CONFIG_F         = 0x73; // Logging configuration packet
const uint8_t DIAG_EXT_MSG_F            = 0x79; // Request for extended message report
const uint8_t DIAG_EXT_BUILD_ID_F       = 0x7c;
const uint8_t DIAG_EXT_MSG_CONFIG_F     = 0x7d; // Request for Extended message report
const uint8_t DIAG_SUBSYS_CMD_VER_2_F   = 0x80;
const uint8_t DIAG_EVENT_MASK_GET_F     = 0x81;
const uint8_t DIAG_EVENT_MASK_SET_F     = 0x82;
const uint8_t DIAG_QSR_EXT_MSG_TERSE_F  = 0x92; // QSR extended messages
const uint8_t DIAG_MULTI_RADIO_CMD_F    = 0x98; // Found on newer dual SIMs
const uint8_t DIAG_QSR4_EXT_MSG_TERSE_F = 0x99; // QSR4 extended messages
const uint8_t DIAG_MSG_SMALL_F          = 0x9c;
const uint8_t DIAG_QSH_TRACE_PAYLOAD_F  = 0x9d;

// Subsystem IDs
const uint8_t DIAG_SUBSYS_ID_1X      = 0x01;
const uint8_t DIAG_SUBSYS_ID_WCDMA   = 0x04;
const uint8_t DIAG_SUBSYS_ID_GSM     = 0x05;
const uint8_t DIAG_SUBSYS_ID_UMTS    = 0x07;
const uint8_t DIAG_SUBSYS_ID_DTV     = 0x0A;
const uint8_t DIAG_SUBSYS_ID_APPS    = 0x0B;
const uint8_t DIAG_SUBSYS_ID_LTE     = 0x0B; // Also shared by NR
const uint8_t DIAG_SUBSYS_ID_TDSCDMA = 0x0D;

// Log configuration operations
const uint32_t LOG_CONFIG_DISABLE_OP             = 0;
const uint32_t LOG_CONFIG_RETRIEVE_ID_RANGES_OP  = 1;
const uint32_t LOG_CONFIG_RETRIEVE_VALID_MASK_OP = 2;
const uint32_t LOG_CONFIG_SET_MASK_OP            = 3;
const uint32_t LOG_CONFIG_GET_LOGMASK_OP         = 4;

// Helper functions
inline uint16_t diag_log_get_1x_item_id(uint16_t x) {
    return 0x1000 + x;
}

inline uint16_t diag_log_get_wcdma_item_id(uint16_t x) {
    return 0x4000 + x;
}

inline uint16_t diag_log_get_gsm_item_id(uint16_t x) {
    return 0x5000 + x;
}

inline uint16_t diag_log_get_umts_item_id(uint16_t x) {
    return 0x7000 + x;
}

inline uint16_t diag_log_get_lte_item_id(uint16_t x) {
    return 0xB000 + x;
}

// 1X/CDMA log codes
enum class diag_log_code_1x : uint16_t {
    // SIM
    LOG_UIM_DATA_C = 0x98,
    LOG_GENERIC_SIM_TOOLKIT_TASK_C = 0x272,
    LOG_UIM_DS_DATA_C = 0x4ce,

    // IP
    LOG_DATA_PROTOCOL_LOGGING_C = 0x1eb,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_TX_80_BYTES_C = 0x572,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_RX_80_BYTES_C = 0x573,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_TX_FULL_C = 0x574,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_RX_FULL_C = 0x575,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_TX_80_BYTES_C = 0x576,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_RX_80_BYTES_C = 0x577,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_TX_FULL_C = 0x578,
    LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_RX_FULL_C = 0x579,
    LOG_DATA_PROTOCOL_LOGGING_LINK_RM_TX_80_BYTES_C = 0x57a,
    LOG_DATA_PROTOCOL_LOGGING_LINK_RM_RX_80_BYTES_C = 0x57b,
    LOG_DATA_PROTOCOL_LOGGING_LINK_RM_TX_FULL_C = 0x57c,
    LOG_DATA_PROTOCOL_LOGGING_LINK_RM_RX_FULL_C = 0x57d,
    LOG_DATA_PROTOCOL_LOGGING_LINK_UM_TX_80_BYTES_C = 0x57e,
    LOG_DATA_PROTOCOL_LOGGING_LINK_UM_RX_80_BYTES_C = 0x57f,
    LOG_DATA_PROTOCOL_LOGGING_LINK_UM_TX_FULL_C = 0x580,
    LOG_DATA_PROTOCOL_LOGGING_LINK_UM_RX_FULL_C = 0x581,
    LOG_DATA_PROTOCOL_LOGGING_FLOW_RM_TX_80_BYTES_C = 0x582,
    LOG_DATA_PROTOCOL_LOGGING_FLOW_RM_TX_FULL_C = 0x583,
    LOG_DATA_PROTOCOL_LOGGING_FLOW_UM_TX_80_BYTES_C = 0x584,
    LOG_DATA_PROTOCOL_LOGGING_FLOW_UM_TX_FULL_C = 0x585,

    // IMS
    LOG_IMS_RTP_SN_PAYLOAD = 0x568,
    LOG_IMS_RTP_PACKET_LOSS = 0x569,
    LOG_IMS_RTCP = 0x56A,
    LOG_IMS_SIP_MESSAGE = 0x56E,
    LOG_IMS_VOICE_CALL_STATS = 0x7F2,
    LOG_IMS_VOLTE_SESSION_SETUP = 0x830,
    LOG_IMS_VOLTE_SESSION_END = 0x831,
    LOG_IMS_REGISTRATION = 0x832,

    // QMI
    LOG_QMI_LINK_01_RX_MSG_C = 0x38e,
    LOG_QMI_LINK_01_TX_MSG_C = 0x38f,
    LOG_QMI_LINK_02_RX_MSG_C = 0x390,
    LOG_QMI_LINK_02_TX_MSG_C = 0x391,
    LOG_QMI_LINK_03_RX_MSG_C = 0x392,
    LOG_QMI_LINK_03_TX_MSG_C = 0x393,
    LOG_QMI_LINK_04_RX_MSG_C = 0x394,
    LOG_QMI_LINK_04_TX_MSG_C = 0x395,
    LOG_QMI_LINK_05_RX_MSG_C = 0x396,
    LOG_QMI_LINK_05_TX_MSG_C = 0x397,
    LOG_QMI_LINK_06_RX_MSG_C = 0x398,
    LOG_QMI_LINK_06_TX_MSG_C = 0x399,
    LOG_QMI_LINK_07_RX_MSG_C = 0x39a,
    LOG_QMI_LINK_07_TX_MSG_C = 0x39b,
    LOG_QMI_LINK_08_RX_MSG_C = 0x39c,
    LOG_QMI_LINK_08_TX_MSG_C = 0x39d,
    LOG_QMI_LINK_09_RX_MSG_C = 0x39e,
    LOG_QMI_LINK_09_TX_MSG_C = 0x39f,
    LOG_QMI_LINK_10_RX_MSG_C = 0x3a0,
    LOG_QMI_LINK_10_TX_MSG_C = 0x3a1,
    LOG_QMI_LINK_11_RX_MSG_C = 0x3a2,
    LOG_QMI_LINK_11_TX_MSG_C = 0x3a3,
    LOG_QMI_LINK_12_RX_MSG_C = 0x3a4,
    LOG_QMI_LINK_12_TX_MSG_C = 0x3a5,
    LOG_QMI_LINK_13_RX_MSG_C = 0x3a6,
    LOG_QMI_LINK_13_TX_MSG_C = 0x3a7,
    LOG_QMI_LINK_14_RX_MSG_C = 0x3a8,
    LOG_QMI_LINK_14_TX_MSG_C = 0x3a9,
    LOG_QMI_LINK_15_RX_MSG_C = 0x3aa,
    LOG_QMI_LINK_15_TX_MSG_C = 0x3ab,
    LOG_QMI_LINK_16_RX_MSG_C = 0x3ac,
    LOG_QMI_LINK_16_TX_MSG_C = 0x3ad,
    LOG_QMI_LINK_17_RX_MSG_C = 0x80b,
    LOG_QMI_LINK_17_TX_MSG_C = 0x80c,
    LOG_QMI_LINK_18_RX_MSG_C = 0x80d,
    LOG_QMI_LINK_18_TX_MSG_C = 0x80e,
    LOG_QMI_LINK_19_RX_MSG_C = 0x80f,
    LOG_QMI_LINK_19_TX_MSG_C = 0x810,
    LOG_QMI_LINK_20_RX_MSG_C = 0x811,
    LOG_QMI_LINK_20_TX_MSG_C = 0x812,
    LOG_QMI_LINK_21_RX_MSG_C = 0x92b,
    LOG_QMI_LINK_21_TX_MSG_C = 0x92c,
    LOG_QMI_CALL_FLOW_C = 0x4cf,
    LOG_QMI_SUPPORTED_INTERFACES_C = 0x588,

    // General
    LOG_INTERNAL_CORE_DUMP_C = 0x158
};

// WCDMA log codes
enum class diag_log_code_wcdma : uint16_t {
    // Layer 1
    LOG_WCDMA_SEARCH_CELL_RESELECTION_RANK_C = 0x5,
    LOG_WCDMA_PN_SEARCH_EDITION_2_C = 0x179,
    LOG_WCDMA_FREQ_SCAN_C = 0x1b0,

    // Layer 2
    LOG_WCDMA_RLC_DL_AM_SIGNALING_PDU_C = 0x135,
    LOG_WCDMA_RLC_UL_AM_SIGNALING_PDU_C = 0x13c,
    LOG_WCDMA_RLC_UL_AM_CONTROL_PDU_LOG_C = 0x145,
    LOG_WCDMA_RLC_DL_AM_CONTROL_PDU_LOG_C = 0x146,
    LOG_WCDMA_RLC_DL_PDU_CIPHER_PACKET_C = 0x168,
    LOG_WCDMA_RLC_UL_PDU_CIPHER_PACKET_C = 0x169,

    // RRC
    LOG_WCDMA_CELL_ID_C = 0x127,
    LOG_WCDMA_SIB_C = 0x12b,
    LOG_WCDMA_SIGNALING_MSG_C = 0x12f
};

// GSM log codes
enum class diag_log_code_gsm : uint16_t {
    // Layer 1
    LOG_GSM_L1_FCCH_ACQUISITION_C = 0x65,
    LOG_GSM_L1_SCH_ACQUISITION_C = 0x66,
    LOG_GSM_L1_NEW_BURST_METRICS_C = 0x6a,
    LOG_GSM_L1_BURST_METRICS_C = 0x6c,
    LOG_GSM_L1_SCELL_BA_LIST_C = 0x71,
    LOG_GSM_L1_SCELL_AUX_MEASUREMENTS_C = 0x7a,
    LOG_GSM_L1_NCELL_AUX_MEASUREMENTS_C = 0x7b,

    // Layer 3
    LOG_GSM_RR_SIGNALING_MESSAGE_C = 0x12f,
    LOG_GSM_RR_CELL_INFORMATION_C = 0x134,

    // GPRS, Layer 3
    LOG_GPRS_RR_PACKET_SI_1_C = 0x1fd,
    LOG_GPRS_RR_PACKET_SI_2_C = 0x1fe,
    LOG_GPRS_RR_PACKET_SI_3_C = 0x1ff,
    LOG_GPRS_MAC_SIGNALING_MESSACE_C = 0x226,
    LOG_GPRS_SM_GMM_OTA_SIGNALING_MESSAGE_C = 0x230,

    // DSDS, Layer 1
    LOG_GSM_DSDS_L1_FCCH_ACQUISITION_C = 0xa65,
    LOG_GSM_DSDS_L1_SCH_ACQUISITION_C = 0xa66,
    LOG_GSM_DSDS_L1_BURST_METRICS_C = 0xa6c,
    LOG_GSM_DSDS_L1_SCELL_BA_LIST_C = 0xa71,
    LOG_GSM_DSDS_L1_SCELL_AUX_MEASUREMENTS_C = 0xa7a,
    LOG_GSM_DSDS_L1_NCELL_AUX_MEASUREMENTS_C = 0xa7b,

    // DSDS, Layer 3
    LOG_GSM_DSDS_RR_SIGNALING_MESSAGE_C = 0xb2f,
    LOG_GSM_DSDS_RR_CELL_INFORMATION_C = 0xb34,

    // DSDS GPRS, Layer 3
    LOG_GPRS_DSDS_RR_PACKET_SI_1_C = 0xbfd,
    LOG_GPRS_DSDS_RR_PACKET_SI_2_C = 0xbfe,
    LOG_GPRS_DSDS_RR_PACKET_SI_3_C = 0xbff
};

// UMTS log codes
enum class diag_log_code_umts : uint16_t {
    LOG_UMTS_NAS_OTA_MESSAGE_LOG_PACKET_C = 0x13a,
    LOG_UMTS_DSDS_NAS_SIGNALING_MESSAGE = 0xb3a
};

// LTE log codes
enum class diag_log_code_lte : uint16_t {
    // Management Layer 1
    LOG_LTE_ML1_MAC_RAR_MSG1_REPORT = 0x167,
    LOG_LTE_ML1_MAC_RAR_MSG2_REPORT = 0x168,
    LOG_LTE_ML1_MAC_UE_IDENTIFICATION_MESSAGE_MSG3_REPORT = 0x169,
    LOG_LTE_ML1_MAC_CONTENTION_RESOLUTION_MESSAGE_MSG4_REPORT = 0x16A,
    LOG_LTE_ML1_CONNECTED_MODE_INTRA_FREQ_MEAS = 0x179,
    LOG_LTE_ML1_SERVING_CELL_MEAS_AND_EVAL = 0x17f,
    LOG_LTE_ML1_NEIGHBOR_MEASUREMENTS = 0x180,
    LOG_LTE_ML1_INTRA_FREQ_CELL_RESELECTION = 0x181,
    LOG_LTE_ML1_NEIGHBOR_CELL_MEAS_REQ_RESPONSE = 0x192,
    LOG_LTE_ML1_SERVING_CELL_MEAS_RESPONSE = 0x193,
    LOG_LTE_ML1_SEARCH_REQ_RESPONSE = 0x194,
    LOG_LTE_ML1_CONNECTED_MODE_NEIGHBOR_MEAS_REQ_RESPONSE = 0x195,
    LOG_LTE_ML1_SERVING_CELL_INFO = 0x197,

    // MAC
    LOG_LTE_MAC_RACH_TRIGGER = 0x61,
    LOG_LTE_MAC_RACH_RESPONSE = 0x62,
    LOG_LTE_MAC_DL_TRANSPORT_BLOCK = 0x63,
    LOG_LTE_MAC_UL_TRANSPORT_BLOCK = 0x64,

    // PDCP
    LOG_LTE_PDCP_DL_CONFIG = 0xa0,
    LOG_LTE_PDCP_UL_CONFIG = 0xb0,
    LOG_LTE_PDCP_DL_DATA_PDU = 0xa1,
    LOG_LTE_PDCP_UL_DATA_PDU = 0xb1,
    LOG_LTE_PDCP_DL_CONTROL_PDU = 0xa2,
    LOG_LTE_PDCP_UL_CONTROL_PDU = 0xb2,
    LOG_LTE_PDCP_DL_CIPHER_DATA_PDU = 0xa3,
    LOG_LTE_PDCP_UL_CIPHER_DATA_PDU = 0xb3,
    LOG_LTE_PDCP_DL_SRB_INTEGRITY_DATA_PDU = 0xa5,
    LOG_LTE_PDCP_UL_SRB_INTEGRITY_DATA_PDU = 0xb5,

    // RRC
    LOG_LTE_RRC_OTA_MESSAGE = 0xc0,
    LOG_LTE_RRC_MIB_MESSAGE = 0xc1,
    LOG_LTE_RRC_SERVING_CELL_INFO = 0xc2,
    LOG_LTE_RRC_SUPPORTED_CA_COMBOS = 0xcd,

    // NAS
    LOG_LTE_NAS_ESM_SEC_OTA_INCOMING_MESSAGE = 0xe0,
    LOG_LTE_NAS_ESM_SEC_OTA_OUTGOING_MESSAGE = 0xe1,
    LOG_LTE_NAS_ESM_PLAIN_OTA_INCOMING_MESSAGE = 0xe2,
    LOG_LTE_NAS_ESM_PLAIN_OTA_OUTGOING_MESSAGE = 0xe3,
    LOG_LTE_NAS_EMM_SEC_OTA_INCOMING_MESSAGE = 0xea,
    LOG_LTE_NAS_EMM_SEC_OTA_OUTGOING_MESSAGE = 0xeb,
    LOG_LTE_NAS_EMM_PLAIN_OTA_INCOMING_MESSAGE = 0xec,
    LOG_LTE_NAS_EMM_PLAIN_OTA_OUTGOING_MESSAGE = 0xed
};

// 5G NR log codes
enum class diag_log_code_5gnr : uint16_t {
    // Management Layer 1
    LOG_5GNR_ML1_MEAS_DATABASE_UPDATE = 0x97F,

    // MAC
    LOG_5GNR_MAC_RACH_ATTEMPT = 0x88A,

    // RRC
    LOG_5GNR_RRC_OTA_MESSAGE = 0x821,
    LOG_5GNR_RRC_MIB_INFO = 0x822,
    LOG_5GNR_RRC_SERVING_CELL_INFO = 0x823,
    LOG_5GNR_RRC_CONFIGURATION_INFO = 0x825,
    LOG_5GNR_RRC_SUPPORTED_CA_COMBOS = 0x826,

    // NAS
    LOG_5GNR_NAS_5GSM_PLAIN_OTA_INCOMING_MESSAGE = 0x800,
    LOG_5GNR_NAS_5GSM_PLAIN_OTA_OUTGOING_MESSAGE = 0x801,
    LOG_5GNR_NAS_5GSM_SEC_OTA_INCOMING_MESSAGE = 0x808,
    LOG_5GNR_NAS_5GSM_SEC_OTA_OUTGOING_MESSAGE = 0x809,
    LOG_5GNR_NAS_5GMM_PLAIN_OTA_INCOMING_MESSAGE = 0x80A,
    LOG_5GNR_NAS_5GMM_PLAIN_OTA_OUTGOING_MESSAGE = 0x80B,
    LOG_5GNR_NAS_5GMM_PLAIN_OTA_CONTAINER_MESSAGE = 0x814,
    LOG_5GNR_NAS_5GMM_STATE = 0x80C
};

// Utility functions
inline uint32_t bytes_reqd_for_bit(uint32_t bit) {
    return (bit + 7) / 8;
}

// Log mask creation functions
std::vector<uint8_t> create_log_config_set_mask(uint32_t equip_id, uint32_t last_item, const std::vector<uint32_t>& bits);

// Predefined log masks
std::vector<uint8_t> log_mask_empty_1x(uint32_t num_max_items = 0x0fff);
std::vector<uint8_t> log_mask_scat_1x(uint32_t num_max_items = 0x0847, const std::vector<std::string>& layers = {});

std::vector<uint8_t> log_mask_empty_wcdma(uint32_t num_max_items = 0x0ff7);
std::vector<uint8_t> log_mask_scat_wcdma(uint32_t num_max_items = 0x0ff7, const std::vector<std::string>& layers = {});

std::vector<uint8_t> log_mask_empty_gsm(uint32_t num_max_items = 0x0ff7);
std::vector<uint8_t> log_mask_scat_gsm(uint32_t num_max_items = 0x0ff7, const std::vector<std::string>& layers = {});

std::vector<uint8_t> log_mask_empty_umts(uint32_t num_max_items = 0x0b5e);
std::vector<uint8_t> log_mask_scat_umts(uint32_t num_max_items = 0x0b5e, const std::vector<std::string>& layers = {});

std::vector<uint8_t> log_mask_empty_dtv(uint32_t num_max_items = 0x0392);

std::vector<uint8_t> log_mask_empty_lte(uint32_t num_max_items = 0x0209);
std::vector<uint8_t> log_mask_scat_lte(uint32_t num_max_items = 0x09ff, const std::vector<std::string>& layers = {});

std::vector<uint8_t> log_mask_empty_tdscdma(uint32_t num_max_items = 0x0207);

// Extended message configuration
std::vector<uint8_t> create_extended_message_config_set_mask(
    uint16_t first_ssid, 
    uint16_t last_ssid, 
    const std::vector<std::pair<uint16_t, uint32_t>>& masks
);

} // namespace diagcmd

#endif