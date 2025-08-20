#include "diagcmd.h"
#include <algorithm>
#include <cstring>
#include <string>

namespace diagcmd {

std::vector<uint8_t> create_log_config_set_mask(uint32_t equip_id, uint32_t last_item, const std::vector<uint32_t>& bits) {
    std::vector<uint8_t> result;
    
    // Header: Command ID, Operation, equip_id, last_item
    result.resize(16);
    *reinterpret_cast<uint32_t*>(&result[0]) = DIAG_LOG_CONFIG_F;
    *reinterpret_cast<uint32_t*>(&result[4]) = LOG_CONFIG_SET_MASK_OP;
    *reinterpret_cast<uint32_t*>(&result[8]) = equip_id;
    *reinterpret_cast<uint32_t*>(&result[12]) = last_item;
    
    // Payload: bit mask
    uint32_t payload_size = bytes_reqd_for_bit(last_item);
    result.resize(16 + payload_size, 0);
    
    for (uint32_t bit : bits) {
        if (bit > last_item) continue;
        
        uint32_t pos_byte = bit / 8;
        uint32_t pos_bit = bit % 8;
        result[16 + pos_byte] |= (1 << pos_bit);
    }
    
    return result;
}

std::vector<uint8_t> log_mask_empty_1x(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_1X, num_max_items, {});
}

std::vector<uint8_t> log_mask_scat_1x(uint32_t num_max_items, const std::vector<std::string>& layers) {
    std::vector<uint32_t> log_items = {
        static_cast<uint32_t>(diag_log_code_1x::LOG_UIM_DATA_C),
        static_cast<uint32_t>(diag_log_code_1x::LOG_INTERNAL_CORE_DUMP_C),
        static_cast<uint32_t>(diag_log_code_1x::LOG_GENERIC_SIM_TOOLKIT_TASK_C),
        static_cast<uint32_t>(diag_log_code_1x::LOG_UIM_DS_DATA_C),
        0x648, // Indoor Info
        0x649, // Indoor RTS CTS Scan
        0x650, // Indoor Active Scan
        0x651, 0x652, 0x653, 0x654 // Unrecognized
    };

    // Check for 'ip' layer
    if (std::find(layers.begin(), layers.end(), "ip") != layers.end()) {
        std::vector<uint32_t> ip_items = {
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_TX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_RX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_TX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_RM_RX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_TX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_RX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_TX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_NETWORK_IP_UM_RX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_RM_TX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_RM_RX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_RM_TX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_RM_RX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_UM_TX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_UM_RX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_UM_TX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_LINK_UM_RX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_FLOW_RM_TX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_FLOW_RM_TX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_FLOW_UM_TX_80_BYTES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_DATA_PROTOCOL_LOGGING_FLOW_UM_TX_FULL_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_IMS_SIP_MESSAGE)
        };
        log_items.insert(log_items.end(), ip_items.begin(), ip_items.end());
    }

    // Check for 'qmi' layer
    if (std::find(layers.begin(), layers.end(), "qmi") != layers.end()) {
        std::vector<uint32_t> qmi_items = {
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_CALL_FLOW_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_SUPPORTED_INTERFACES_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_01_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_01_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_02_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_02_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_03_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_03_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_04_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_04_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_05_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_05_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_06_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_06_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_07_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_07_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_08_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_08_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_09_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_09_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_10_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_10_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_11_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_11_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_12_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_12_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_13_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_13_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_14_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_14_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_15_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_15_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_16_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_16_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_17_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_17_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_18_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_18_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_19_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_19_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_20_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_20_TX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_21_RX_MSG_C),
            static_cast<uint32_t>(diag_log_code_1x::LOG_QMI_LINK_21_TX_MSG_C)
        };
        log_items.insert(log_items.end(), qmi_items.begin(), qmi_items.end());
    }

    return create_log_config_set_mask(DIAG_SUBSYS_ID_1X, num_max_items, log_items);
}

std::vector<uint8_t> log_mask_empty_wcdma(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_WCDMA, num_max_items, {});
}

std::vector<uint8_t> log_mask_scat_wcdma(uint32_t num_max_items, const std::vector<std::string>& layers) {
    std::vector<uint32_t> log_items = {
        static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_SEARCH_CELL_RESELECTION_RANK_C),
        static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_CELL_ID_C)
    };

    if (std::find(layers.begin(), layers.end(), "rlc") != layers.end()) {
        std::vector<uint32_t> rlc_items = {
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_RLC_DL_AM_SIGNALING_PDU_C),
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_RLC_UL_AM_SIGNALING_PDU_C),
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_RLC_UL_AM_CONTROL_PDU_LOG_C),
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_RLC_DL_AM_CONTROL_PDU_LOG_C),
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_RLC_DL_PDU_CIPHER_PACKET_C),
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_RLC_UL_PDU_CIPHER_PACKET_C)
        };
        log_items.insert(log_items.end(), rlc_items.begin(), rlc_items.end());
    }

    if (std::find(layers.begin(), layers.end(), "rrc") != layers.end()) {
        std::vector<uint32_t> rrc_items = {
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_SIB_C),
            static_cast<uint32_t>(diag_log_code_wcdma::LOG_WCDMA_SIGNALING_MSG_C)
        };
        log_items.insert(log_items.end(), rrc_items.begin(), rrc_items.end());
    }

    return create_log_config_set_mask(DIAG_SUBSYS_ID_WCDMA, num_max_items, log_items);
}

std::vector<uint8_t> log_mask_empty_gsm(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_GSM, num_max_items, {});
}

std::vector<uint8_t> log_mask_scat_gsm(uint32_t num_max_items, const std::vector<std::string>& layers) {
    std::vector<uint32_t> log_items = {
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_FCCH_ACQUISITION_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_SCH_ACQUISITION_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_NEW_BURST_METRICS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_BURST_METRICS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_SCELL_BA_LIST_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_SCELL_AUX_MEASUREMENTS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_L1_NCELL_AUX_MEASUREMENTS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_RR_CELL_INFORMATION_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_L1_FCCH_ACQUISITION_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_L1_SCH_ACQUISITION_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_L1_BURST_METRICS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_L1_SCELL_BA_LIST_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_L1_SCELL_AUX_MEASUREMENTS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_L1_NCELL_AUX_MEASUREMENTS_C),
        static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_RR_CELL_INFORMATION_C)
    };

    if (std::find(layers.begin(), layers.end(), "mac") != layers.end()) {
        log_items.push_back(static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_MAC_SIGNALING_MESSACE_C));
    }

    if (std::find(layers.begin(), layers.end(), "rrc") != layers.end()) {
        std::vector<uint32_t> rrc_items = {
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_RR_SIGNALING_MESSAGE_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GSM_DSDS_RR_SIGNALING_MESSAGE_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_RR_PACKET_SI_1_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_RR_PACKET_SI_2_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_RR_PACKET_SI_3_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_DSDS_RR_PACKET_SI_1_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_DSDS_RR_PACKET_SI_2_C),
            static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_DSDS_RR_PACKET_SI_3_C)
        };
        log_items.insert(log_items.end(), rrc_items.begin(), rrc_items.end());
    }

    if (std::find(layers.begin(), layers.end(), "nas") != layers.end()) {
        log_items.push_back(static_cast<uint32_t>(diag_log_code_gsm::LOG_GPRS_SM_GMM_OTA_SIGNALING_MESSAGE_C));
    }

    return create_log_config_set_mask(DIAG_SUBSYS_ID_GSM, num_max_items, log_items);
}

std::vector<uint8_t> log_mask_empty_umts(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_UMTS, num_max_items, {});
}

std::vector<uint8_t> log_mask_scat_umts(uint32_t num_max_items, const std::vector<std::string>& layers) {
    std::vector<uint32_t> log_items;

    if (std::find(layers.begin(), layers.end(), "nas") != layers.end()) {
        log_items = {
            static_cast<uint32_t>(diag_log_code_umts::LOG_UMTS_NAS_OTA_MESSAGE_LOG_PACKET_C),
            static_cast<uint32_t>(diag_log_code_umts::LOG_UMTS_DSDS_NAS_SIGNALING_MESSAGE)
        };
    }

    return create_log_config_set_mask(DIAG_SUBSYS_ID_UMTS, num_max_items, log_items);
}

std::vector<uint8_t> log_mask_empty_dtv(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_DTV, num_max_items, {});
}

std::vector<uint8_t> log_mask_empty_lte(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_LTE, num_max_items, {});
}

std::vector<uint8_t> log_mask_scat_lte(uint32_t num_max_items, const std::vector<std::string>& layers) {
    std::vector<uint32_t> items_lte = {
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_MAC_RAR_MSG1_REPORT),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_MAC_RAR_MSG2_REPORT),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_MAC_UE_IDENTIFICATION_MESSAGE_MSG3_REPORT),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_MAC_CONTENTION_RESOLUTION_MESSAGE_MSG4_REPORT),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_SERVING_CELL_MEAS_AND_EVAL),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_NEIGHBOR_MEASUREMENTS),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_ML1_SERVING_CELL_INFO),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_RRC_MIB_MESSAGE),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_RRC_SERVING_CELL_INFO),
        static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_RRC_SUPPORTED_CA_COMBOS)
    };

    std::vector<uint32_t> items_nr = {
        static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_RRC_MIB_INFO),
        static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_RRC_SERVING_CELL_INFO),
        static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_RRC_CONFIGURATION_INFO),
        static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_RRC_SUPPORTED_CA_COMBOS),
        static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_ML1_MEAS_DATABASE_UPDATE),
        static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GMM_STATE)
    };

    if (std::find(layers.begin(), layers.end(), "mac") != layers.end()) {
        std::vector<uint32_t> mac_items = {
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_MAC_RACH_TRIGGER),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_MAC_RACH_RESPONSE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_MAC_DL_TRANSPORT_BLOCK),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_MAC_UL_TRANSPORT_BLOCK)
        };
        items_lte.insert(items_lte.end(), mac_items.begin(), mac_items.end());
    }

    if (std::find(layers.begin(), layers.end(), "pdcp") != layers.end()) {
        std::vector<uint32_t> pdcp_items = {
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_DL_CONFIG),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_UL_CONFIG),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_DL_DATA_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_UL_DATA_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_DL_CONTROL_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_UL_CONTROL_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_DL_CIPHER_DATA_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_UL_CIPHER_DATA_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_DL_SRB_INTEGRITY_DATA_PDU),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_PDCP_UL_SRB_INTEGRITY_DATA_PDU)
        };
        items_lte.insert(items_lte.end(), pdcp_items.begin(), pdcp_items.end());
    }

    if (std::find(layers.begin(), layers.end(), "rrc") != layers.end()) {
        items_lte.push_back(static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_RRC_OTA_MESSAGE));
        items_nr.push_back(static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_RRC_OTA_MESSAGE));
    }

    if (std::find(layers.begin(), layers.end(), "nas") != layers.end()) {
        std::vector<uint32_t> nas_lte_items = {
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_ESM_SEC_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_ESM_SEC_OTA_OUTGOING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_ESM_PLAIN_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_ESM_PLAIN_OTA_OUTGOING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_EMM_SEC_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_EMM_SEC_OTA_OUTGOING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_EMM_PLAIN_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_lte::LOG_LTE_NAS_EMM_PLAIN_OTA_OUTGOING_MESSAGE)
        };
        items_lte.insert(items_lte.end(), nas_lte_items.begin(), nas_lte_items.end());

        std::vector<uint32_t> nas_nr_items = {
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GSM_PLAIN_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GSM_PLAIN_OTA_OUTGOING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GSM_SEC_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GSM_SEC_OTA_OUTGOING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GMM_PLAIN_OTA_INCOMING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GMM_PLAIN_OTA_OUTGOING_MESSAGE),
            static_cast<uint32_t>(diag_log_code_5gnr::LOG_5GNR_NAS_5GMM_PLAIN_OTA_CONTAINER_MESSAGE)
        };
        items_nr.insert(items_nr.end(), nas_nr_items.begin(), nas_nr_items.end());
    }

    std::vector<uint32_t> all_items = items_lte;
    if (num_max_items >= 0x0800) {
        all_items.insert(all_items.end(), items_nr.begin(), items_nr.end());
    }

    return create_log_config_set_mask(DIAG_SUBSYS_ID_LTE, num_max_items, all_items);
}

std::vector<uint8_t> log_mask_empty_tdscdma(uint32_t num_max_items) {
    return create_log_config_set_mask(DIAG_SUBSYS_ID_TDSCDMA, num_max_items, {});
}

std::vector<uint8_t> create_extended_message_config_set_mask(
    uint16_t first_ssid, 
    uint16_t last_ssid, 
    const std::vector<std::pair<uint16_t, uint32_t>>& masks) {
    
    std::vector<uint8_t> result;
    
    // Header: Command ID, Operation, first_ssid, last_ssid, reserved
    result.resize(10);
    result[0] = DIAG_EXT_MSG_CONFIG_F;
    result[1] = 0x04;
    *reinterpret_cast<uint16_t*>(&result[2]) = first_ssid;
    *reinterpret_cast<uint16_t*>(&result[4]) = last_ssid;
    *reinterpret_cast<uint16_t*>(&result[6]) = 0x00;
    
    // Initialize levels array
    std::vector<uint32_t> levels(last_ssid - first_ssid + 1, 0);
    
    // Set levels for specified subsystem IDs
    for (const auto& mask : masks) {
        uint16_t subsys_id = mask.first;
        uint32_t log_level = mask.second;
        
        if (subsys_id >= first_ssid && subsys_id <= last_ssid) {
            levels[subsys_id - first_ssid] = log_level;
        }
    }
    
    // Append level data
    for (uint32_t level : levels) {
        size_t old_size = result.size();
        result.resize(old_size + 4);
        *reinterpret_cast<uint32_t*>(&result[old_size]) = level;
    }
    
    return result;
}

} // namespace diagcmd