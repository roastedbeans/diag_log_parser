#ifndef UTIL_H
#define UTIL_H

#include <vector>
#include <string>
#include <cstdint>
#include <chrono>
#include <map>
#include <tuple>

namespace util {

// CRC calculation
uint16_t dm_crc16(const std::vector<uint8_t>& data);

// HDLC wrapping/unwrapping
std::vector<uint8_t> wrap(const std::vector<uint8_t>& data);
std::vector<uint8_t> unwrap(const std::vector<uint8_t>& data);

// Packet generation
std::vector<uint8_t> generate_packet(const std::vector<uint8_t>& data);

// Timestamp parsing
std::chrono::system_clock::time_point parse_qxdm_ts(uint64_t ts);
std::chrono::system_clock::time_point parse_sdm_ts(uint32_t ts_upper_32bits, uint16_t ts_lower_16bits);

// Hex dump utilities
std::string xxd(const std::vector<uint8_t>& buf, bool stdout_flag = false);
std::string xxd_oneline(const std::vector<uint8_t>& buf, bool stdout_flag = false);

// EARFCN utilities
uint32_t calculate_ul_earfcn(uint32_t dl_earfcn);

// MCC/MNC conversion
std::string convert_mcc(uint8_t mcc_digit_2, uint8_t mcc_digit_1, uint8_t mcc_digit_0);
std::string convert_mnc(uint8_t mnc_digit_2, uint8_t mnc_digit_1, uint8_t mnc_digit_0);
std::pair<std::string, std::string> unpack_mcc_mnc(const std::vector<uint8_t>& mcc_mnc_bin);
std::tuple<std::string, std::string, uint16_t> unpack_lai(const std::vector<uint8_t>& lai_bin);

// Map lookup utility
template<typename T>
std::string map_lookup_value(const std::map<T, std::string>& map, T val, bool include_val_in_true = false);

// GSMTAP types
enum class gsmtap_type : uint8_t {
    UM = 0x01,
    ABIS = 0x02,
    UM_BURST = 0x03,
    SIM = 0x04,
    GB_LLC = 0x08,
    GB_SNDCP = 0x09,
    UMTS_RRC = 0x0c,
    LTE_RRC = 0x0d,
    LTE_MAC = 0x0e,
    LTE_MAC_FRAMED = 0x0f,
    OSMOCORE_LOG = 0x10,
    QC_DIAG = 0x11,
    LTE_NAS = 0x12
};

enum class gsmtap_channel : uint8_t {
    UNKNOWN = 0x00,
    BCCH = 0x01,
    CCCH = 0x02,
    RACH = 0x03,
    AGCH = 0x04,
    PCH = 0x05,
    SDCCH = 0x06,
    SDCCH4 = 0x07,
    SDCCH8 = 0x08,
    TCH_F = 0x09,
    TCH_H = 0x0a,
    PACCH = 0x0b,
    CBCH52 = 0x0c,
    PDCH = 0x0d,
    PTCCH = 0x0e,
    CBCH51 = 0x0f
};

enum class gsmtap_umts_rrc_types : uint8_t {
    DL_DCCH = 0,
    UL_DCCH = 1,
    DL_CCCH = 2,
    UL_CCCH = 3,
    PCCH = 4,
    DL_SHCCH = 5,
    UL_SHCCH = 6,
    BCCH_FACH = 7,
    BCCH_BCH = 8,
    MCCH = 9,
    MSCH = 10,
    HandoverToUTRANCommand = 11,
    InterRATHandoverInfo = 12,
    SystemInformation_BCH = 13,
    System_Information_Container = 14,
    UE_RadioAccessCapabilityInfo = 15,
    MasterInformationBlock = 16,
    SysInfoType1 = 17,
    SysInfoType2 = 18,
    SysInfoType3 = 19,
    SysInfoType4 = 20,
    SysInfoType5 = 21,
    SysInfoType5bis = 22,
    SysInfoType6 = 23,
    SysInfoType7 = 24,
    SysInfoType8 = 25,
    SysInfoType9 = 26,
    SysInfoType10 = 27,
    SysInfoType11 = 28,
    SysInfoType11bis = 29,
    SysInfoType12 = 30,
    SysInfoType13 = 31,
    SysInfoType13_1 = 32,
    SysInfoType13_2 = 33,
    SysInfoType13_3 = 34,
    SysInfoType13_4 = 35,
    SysInfoType14 = 36,
    SysInfoType15 = 37,
    SysInfoType15bis = 38,
    SysInfoType15_1 = 39,
    SysInfoType15_1bis = 40,
    SysInfoType15_2 = 41,
    SysInfoType15_2bis = 42,
    SysInfoType15_2ter = 43,
    SysInfoType15_3 = 44,
    SysInfoType15_3bis = 45,
    SysInfoType15_4 = 46,
    SysInfoType15_5 = 47,
    SysInfoType15_6 = 48,
    SysInfoType15_7 = 49,
    SysInfoType15_8 = 50,
    SysInfoType16 = 51,
    SysInfoType17 = 52,
    SysInfoType18 = 53,
    SysInfoType19 = 54,
    SysInfoType20 = 55,
    SysInfoType21 = 56,
    SysInfoType22 = 57,
    SysInfoTypeSB1 = 58,
    SysInfoTypeSB2 = 59,
    ToTargetRNC_Container = 60,
    TargetRNC_ToSourceRNC_Container = 61
};

enum class gsmtap_lte_rrc_types : uint8_t {
    DL_CCCH = 0,
    DL_DCCH = 1,
    UL_CCCH = 2,
    UL_DCCH = 3,
    BCCH_BCH = 4,
    BCCH_DL_SCH = 5,
    PCCH = 6,
    MCCH = 7,
    BCCH_BCH_MBMS = 8,
    BCCH_DL_SCH_BR = 9,
    BCCH_DL_SCH_MBMS = 10,
    SC_MCCH = 11,
    SBCCH_SL_BCH = 12,
    SBCCH_SL_BCH_V2X = 13,
    DL_CCCH_NB = 14,
    DL_DCCH_NB = 15,
    UL_CCCH_NB = 16,
    UL_DCCH_NB = 17,
    BCCH_BCH_NB = 18,
    BCCH_BCH_TDD_NB = 19,
    BCCH_DL_SCH_NB = 20,
    PCCH_NB = 21,
    SC_MCCH_NB = 22
};

enum class gsmtapv3_types : uint16_t {
    OSMOCORE_LOG = 0x0000,
    SIM = 0x0001,
    BASEBAND_DIAG = 0x0002,
    SIGNAL_STATUS_REPORT = 0x0003,
    TETRA_I1 = 0x0004,
    TETRA_I1_BURST = 0x0005,
    GMR1_UM = 0x0006,
    E1T1 = 0x0007,
    WMX_BURST = 0x0008,

    UM = 0x0200,
    UM_BURST = 0x0201,
    GB_RLCMAC = 0x0202,
    GB_LLC = 0x0203,
    GB_SNDCP = 0x0204,
    ABIS = 0x0205,
    RLP = 0x0206,

    UMTS_MAC = 0x0300,
    UMTS_RLC = 0x0301,
    UMTS_PDCP = 0x0302,
    UMTS_RRC = 0x0303,

    LTE_MAC = 0x0400,
    LTE_RLC = 0x0401,
    LTE_PDCP = 0x0402,
    LTE_RRC = 0x0403,
    NAS_EPS = 0x0404,

    NR_MAC = 0x0500,
    NR_RLC = 0x0501,
    NR_PDCP = 0x0502,
    NR_RRC = 0x0503,
    NAS_5GS = 0x0504
};

enum class gsmtapv3_metadata_tags : uint16_t {
    PACKET_TIMESTAMP = 0x0000,
    PACKET_COMMENT = 0x0001,
    CHANNEL_NUMBER = 0x0002,
    FREQUENCY = 0x0003,
    BAND_INDICATOR = 0x0004,
    BSIC_PSC_PCI = 0x0005,

    GSM_TIMESLOT = 0x0006,
    GSM_SUBSLOT = 0x0007,
    SFN = 0x0008,
    SUBFN = 0x0009,
    HFN = 0x000a,
    ANT_NUM = 0x000d,

    SIGNAL_LEVEL = 0x0100,
    RSSI = 0x0101,
    SNR = 0x0102,
    SINR = 0x0103,
    RSCP = 0x0104,
    ECIO = 0x0105,
    RSRP = 0x0106,
    RSRQ = 0x0107,
    SS_RSRP = 0x0108,
    CSI_RSRP = 0x0109,
    SRS_RSRP = 0x010a,
    SS_RSRQ = 0x010b,
    CSI_RSRQ = 0x010c,
    SS_SINR = 0x010d,
    CSI_SINR = 0x010e,

    CK = 0x0200,
    IK = 0x0201,
    K_NASENC = 0x0202,
    K_NASINT = 0x0203,
    K_RRCENC = 0x0204,
    K_RRCINT = 0x0205,
    K_UPENC = 0x0206,
    K_UPINT = 0x0207
};

enum class gsmtapv3_lte_rrc_types : uint16_t {
    BCCH_BCH = 0x0001,
    BCCH_BCH_MBMS = 0x0002,
    BCCH_DL_SCH = 0x0003,
    BCCH_DL_SCH_BR = 0x0004,
    BCCH_DL_SCH_MBMS = 0x0005,
    MCCH = 0x0006,
    PCCH = 0x0007,
    DL_CCCH = 0x0008,
    DL_DCCH = 0x0009,
    UL_CCCH = 0x000a,
    UL_DCCH = 0x000b,
    SC_MCCH = 0x000c,

    SBCCH_SL_BCH = 0x0101,
    SBCCH_SL_BCH_V2X = 0x0102,

    BCCH_BCH_NB = 0x0201,
    BCCH_BCH_NB_TDD = 0x0202,
    BCCH_DL_SCH_NB = 0x0203,
    PCCH_NB = 0x0204,
    DL_CCCH_NB = 0x0205,
    DL_DCCH_NB = 0x0206,
    UL_CCCH_NB = 0x0207,
    SC_MCCH_NB = 0x0208,
    UL_DCCH_NB = 0x0209
};

enum class gsmtapv3_nr_rrc_types : uint16_t {
    BCCH_BCH = 0x0001,
    BCCH_DL_SCH = 0x0002,
    DL_CCCH = 0x0003,
    DL_DCCH = 0x0004,
    MCCH = 0x0005,
    PCCH = 0x0006,
    UL_CCCH = 0x0007,
    UL_CCCH1 = 0x0008,
    UL_DCCH = 0x0009,

    SBCCH_SL_BCH = 0x0101,
    SCCH = 0x0102,

    RRC_RECONF = 0x0201,
    RRC_RECONF_COMPLETE = 0x0202,
    UE_MRDC_CAP = 0x0203,
    UE_NR_CAP = 0x0204,
    UE_RADIO_ACCESS_CAP_INFO = 0x0205,
    UE_RADIO_PAGING_INFO = 0x0206,
    SIB1 = 0x0207,
    SIB2 = 0x0208,
    SIB3 = 0x0209,
    SIB4 = 0x020a,
    SIB5 = 0x020b,
    SIB6 = 0x020c,
    SIB7 = 0x020d,
    SIB8 = 0x020e,
    SIB9 = 0x020f,
    SIB10 = 0x0210,
    SIB11 = 0x0211,
    SIB12 = 0x0212,
    SIB13 = 0x0213,
    SIB14 = 0x0214,
    SIB15 = 0x0215,
    SIB16 = 0x0216,
    SIB17 = 0x0217,
    SIB18 = 0x0218,
    SIB19 = 0x0219,
    SIB20 = 0x021a,
    SIB21 = 0x021b,
    SIB22 = 0x021c,
    SIB23 = 0x021d,
    SIB24 = 0x021e,
    SIB25 = 0x021f,
    SIB17BIS = 0x0220
};

enum class mac_lte_rnti_types : uint8_t {
    NO_RNTI = 0,
    P_RNTI = 1,
    RA_RNTI = 2,
    C_RNTI = 3,
    SI_RNTI = 4,
    SPS_RNTI = 5,
    M_RNTI = 6,
    SL_BCH_RNTI = 7,
    SL_RNTI = 8,
    SC_RNTI = 9,
    G_RNTI = 10
};

enum class mac_lte_radio_types : uint8_t {
    FDD_RADIO = 1,
    TDD_RADIO = 2
};

enum class mac_lte_direction_types : uint8_t {
    DIRECTION_UPLINK = 0,
    DIRECTION_DOWNLINK = 1
};

enum class mac_lte_tags : uint8_t {
    MAC_LTE_PAYLOAD_TAG = 0x01,
    MAC_LTE_RNTI_TAG = 0x02,
    MAC_LTE_UEID_TAG = 0x03,
    MAC_LTE_FRAME_SUBFRAME_TAG = 0x04,
    MAC_LTE_PREDEFINED_DATA_TAG = 0x05,
    MAC_LTE_RETX_TAG = 0x06,
    MAC_LTE_CRC_STATUS_TAG = 0x07,
    MAC_LTE_EXT_BSR_SIZES_TAG = 0x08,
    MAC_LTE_SEND_PREAMBLE_TAG = 0x09,
    MAC_LTE_CARRIER_ID_TAG = 0x0A,
    MAC_LTE_PHY_TAG = 0x0B,
    MAC_LTE_SIMULT_PUCCH_PUSCH_PCELL_TAG = 0x0C,
    MAC_LTE_SIMULT_PUCCH_PUSCH_PSCELL_TAG = 0x0D,
    MAC_LTE_CE_MODE_TAG = 0x0E,
    MAC_LTE_NB_MODE_TAG = 0x0F,
    MAC_LTE_N_UL_RB_TAG = 0x10,
    MAC_LTE_SR_TAG = 0x11
};

enum class pdcp_lte_direction_types : uint8_t {
    DIRECTION_UPLINK = 0,
    DIRECTION_DOWNLINK = 1
};

enum class pdcp_plane_types : uint8_t {
    SIGNALING_PLANE = 1,
    USER_PLANE = 2
};

enum class pdcp_logical_channel_types : uint8_t {
    Channel_DCCH = 1,
    Channel_BCCH = 2,
    Channel_CCCH = 3,
    Channel_PCCH = 4,
    Channel_DCCH_NB = 5,
    Channel_BCCH_NB = 6,
    Channel_CCCH_NB = 7,
    Channel_PCCH_NB = 8
};

enum class pdcp_bcch_transport_types : uint8_t {
    BCH_TRANSPORT = 1,
    DLSCH_TRANSPORT = 2
};

enum class pdcp_sn_length_types : uint8_t {
    PDCP_SN_LENGTH_5_BITS = 5,
    PDCP_SN_LENGTH_7_BITS = 7,
    PDCP_SN_LENGTH_12_BITS = 12,
    PDCP_SN_LENGTH_15_BITS = 15,
    PDCP_SN_LENGTH_18_BITS = 18
};

enum class pdcp_lte_tags : uint8_t {
    PDCP_LTE_PAYLOAD_TAG = 0x01,
    PDCP_LTE_SEQNUM_LENGTH_TAG = 0x02,
    PDCP_LTE_DIRECTION_TAG = 0x03,
    PDCP_LTE_LOG_CHAN_TYPE_TAG = 0x04,
    PDCP_LTE_BCCH_TRANSPORT_TYPE_TAG = 0x05,
    PDCP_LTE_ROHC_IP_VERSION_TAG = 0x06,
    PDCP_LTE_ROHC_CID_INC_INFO_TAG = 0x07,
    PDCP_LTE_ROHC_LARGE_CID_PRES_TAG = 0x08,
    PDCP_LTE_ROHC_MODE_TAG = 0x09,
    PDCP_LTE_ROHC_RND_TAG = 0x0A,
    PDCP_LTE_ROHC_UDP_CHECKSUM_PRES_TAG = 0x0B,
    PDCP_LTE_ROHC_PROFILE_TAG = 0x0C,
    PDCP_LTE_CHANNEL_ID_TAG = 0x0D,
    PDCP_LTE_UEID_TAG = 0x0E
};

enum class wcdma_rlc_channel_types : uint8_t {
    UMTS_CHANNEL_TYPE_UNSPECIFIED = 0,
    UMTS_CHANNEL_TYPE_PCCH = 1,
    UMTS_CHANNEL_TYPE_CCCH = 2,
    UMTS_CHANNEL_TYPE_DCCH = 3,
    UMTS_CHANNEL_TYPE_PS_DTCH = 4,
    UMTS_CHANNEL_TYPE_CTCH = 5,
    UMTS_CHANNEL_TYPE_BCCH = 6
};

enum class wcdma_rlc_mode_types : uint8_t {
    RLC_TM = 0,
    RLC_UM = 1,
    RLC_AM = 2
};

enum class wcdma_li_size_types : uint8_t {
    RLC_LI_VARIABLE = 0,
    RLC_LI_7BITS = 1,
    RLC_LI_15BITS = 2
};

enum class wcdma_rlc_direction_types : uint8_t {
    DIRECTION_UPLINK = 0,
    DIRECTION_DOWNLINK = 1
};

enum class wcdma_rlc_tags : uint8_t {
    RLC_PAYLOAD_TAG = 0x01,
    RLC_CHANNEL_TYPE_TAG = 0x02,
    RLC_MODE_TAG = 0x03,
    RLC_DIRECTION_TAG = 0x04,
    RLC_URNTI_TAG = 0x05,
    RLC_RADIO_BEARER_ID_TAG = 0x06,
    RLC_LI_SIZE_TAG = 0x07
};

// GSMTAP header creation
std::vector<uint8_t> create_gsmtap_header(
    uint8_t version = 2,
    uint8_t payload_type = 0,
    uint8_t timeslot = 0,
    uint16_t arfcn = 0,
    int8_t signal_dbm = 0,
    int8_t snr_db = 0,
    uint32_t frame_number = 0,
    uint8_t sub_type = 0,
    uint8_t antenna_nr = 0,
    uint8_t sub_slot = 0,
    uint32_t device_sec = 0,
    uint32_t device_usec = 0,
    const std::map<uint16_t, std::vector<uint8_t>>& metadata = {}
);

// Osmocore logging header
std::vector<uint8_t> create_osmocore_logging_header(
    const std::chrono::system_clock::time_point& timestamp = std::chrono::system_clock::now(),
    const std::string& process_name = "",
    uint32_t pid = 0,
    uint8_t level = 0,
    const std::string& subsys_name = "",
    const std::string& filename = "",
    uint32_t line_number = 0
);

} // namespace util

#endif