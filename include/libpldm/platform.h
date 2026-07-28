/* SPDX-License-Identifier: Apache-2.0 OR GPL-2.0-or-later */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <assert.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>
#include <uchar.h>

#include <libpldm/api.h>
#include <libpldm/base.h>
#include <libpldm/compiler.h>
#include <libpldm/pdr.h>
#include <libpldm/pldm_types.h>

/**
 * @brief PLDM response transfer flag for the Platform and control commands
 *        (GetPDRs, PollForPlatformEventMessage)
 */
enum pldm_platform_transfer_flag {
	PLDM_PLATFORM_TRANSFER_START = 0x00,
	PLDM_PLATFORM_TRANSFER_MIDDLE = 0x01,
	PLDM_PLATFORM_TRANSFER_END = 0x04,
	PLDM_PLATFORM_TRANSFER_START_AND_END = 0x05,
};

/* Maximum size for request */
#define PLDM_SET_STATE_EFFECTER_STATES_REQ_BYTES  19
#define PLDM_GET_STATE_SENSOR_READINGS_REQ_BYTES  4
#define PLDM_GET_NUMERIC_EFFECTER_VALUE_REQ_BYTES 2
#define PLDM_GET_STATE_EFFECTER_STATES_REQ_BYTES  2
#define PLDM_GET_SENSOR_READING_REQ_BYTES	  3
#define PLDM_SET_EVENT_RECEIVER_REQ_BYTES	  5

/* Minimum size for request */
#define PLDM_SET_EVENT_RECEIVER_MIN_REQ_BYTES 3

/* Response lengths are inclusive of completion code */
#define PLDM_SET_STATE_EFFECTER_STATES_RESP_BYTES 1

#define PLDM_SET_NUMERIC_EFFECTER_VALUE_RESP_BYTES    1
#define PLDM_SET_NUMERIC_EFFECTER_VALUE_MIN_REQ_BYTES 4

#define PLDM_GET_PDR_REQ_BYTES 13

#define PLDM_SET_EVENT_RECEIVER_RESP_BYTES     1
#define PLDM_GET_EVENT_RECEIVER_MIN_RESP_BYTES 2

/* Platform event supported request */
#define PLDM_EVENT_MESSAGE_BUFFER_SIZE_REQ_BYTES  2
#define PLDM_EVENT_MESSAGE_BUFFER_SIZE_RESP_BYTES 3

#define PLDM_EVENT_MESSAGE_SUPPORTED_REQ_BYTES	    1
#define PLDM_EVENT_MESSAGE_SUPPORTED_MIN_RESP_BYTES 4

/* PollForPlatformEventMessage PLDM request */
#define PLDM_POLL_FOR_PLATFORM_EVENT_MESSAGE_REQ_BYTES	    8
#define PLDM_POLL_FOR_PLATFORM_EVENT_MESSAGE_MIN_RESP_BYTES 4
#define PLDM_POLL_FOR_PLATFORM_EVENT_MESSAGE_RESP_BYTES	    14
#define PLDM_POLL_FOR_PLATFORM_EVENT_MESSAGE_CHECKSUM_BYTES 4

/* Platform event message request */
#define PLDM_PLATFORM_EVENT_ID_NULL	0x0000
#define PLDM_PLATFORM_EVENT_ID_FRAGMENT 0xffff
/* Platform event message response */
#define PLDM_PLATFORM_EVENT_ID_NONE 0x0000
#define PLDM_PLATFORM_EVENT_ID_ACK  0xffff

/* Minimum response length */
#define PLDM_GET_PDR_MIN_RESP_BYTES		       12
#define PLDM_GET_NUMERIC_EFFECTER_VALUE_MIN_RESP_BYTES 5
#define PLDM_GET_STATE_EFFECTER_STATES_MIN_RESP_BYTES  2
#define PLDM_GET_SENSOR_READING_MIN_RESP_BYTES	       8
#define PLDM_GET_STATE_SENSOR_READINGS_MIN_RESP_BYTES  2
#define PLDM_GET_PDR_REPOSITORY_INFO_RESP_BYTES	       41

/* Minimum length for PLDM PlatformEventMessage request */
#define PLDM_PLATFORM_EVENT_MESSAGE_MIN_REQ_BYTES		 3
#define PLDM_PLATFORM_EVENT_MESSAGE_STATE_SENSOR_STATE_REQ_BYTES 6
#define PLDM_PLATFORM_EVENT_MESSAGE_RESP_BYTES			 2
#define PLDM_PLATFORM_EVENT_MESSAGE_FORMAT_VERSION		 1
#define PLDM_PLATFORM_EVENT_MESSAGE_EVENT_ID			 2
#define PLDM_PLATFORM_EVENT_MESSAGE_TRANFER_HANDLE		 4

/* Minimum length of sensor event data */
#define PLDM_MSG_POLL_EVENT_LENGTH 7
/* Minimum data length of CPER event type */
#define PLDM_PLATFORM_CPER_EVENT_MIN_LENGTH 4

/* Minimum length of sensor event data */
#define PLDM_SENSOR_EVENT_DATA_MIN_LENGTH			 5
#define PLDM_SENSOR_EVENT_SENSOR_OP_STATE_DATA_LENGTH		 2
#define PLDM_SENSOR_EVENT_STATE_SENSOR_STATE_DATA_LENGTH	 3
#define PLDM_SENSOR_EVENT_NUMERIC_SENSOR_STATE_MIN_DATA_LENGTH	 4
#define PLDM_SENSOR_EVENT_NUMERIC_SENSOR_STATE_MAX_DATA_LENGTH	 7
#define PLDM_SENSOR_EVENT_NUMERIC_SENSOR_STATE_8BIT_DATA_LENGTH	 4
#define PLDM_SENSOR_EVENT_NUMERIC_SENSOR_STATE_16BIT_DATA_LENGTH 5
#define PLDM_SENSOR_EVENT_NUMERIC_SENSOR_STATE_32BIT_DATA_LENGTH 7

/* Minimum length of data for pldmPDRRepositoryChgEvent */
#define PLDM_PDR_REPOSITORY_CHG_EVENT_MIN_LENGTH     2
#define PLDM_PDR_REPOSITORY_CHANGE_RECORD_MIN_LENGTH 2

/* Minimum length of numeric sensor PDR */
#define PLDM_PDR_NUMERIC_SENSOR_PDR_FIXED_LENGTH		       57
#define PLDM_PDR_NUMERIC_SENSOR_PDR_VARIED_SENSOR_DATA_SIZE_MIN_LENGTH 3
#define PLDM_PDR_NUMERIC_SENSOR_PDR_VARIED_RANGE_FIELD_MIN_LENGTH      9
#define PLDM_PDR_NUMERIC_SENSOR_PDR_MIN_LENGTH                                 \
	(PLDM_PDR_NUMERIC_SENSOR_PDR_FIXED_LENGTH +                            \
	 PLDM_PDR_NUMERIC_SENSOR_PDR_VARIED_SENSOR_DATA_SIZE_MIN_LENGTH +      \
	 PLDM_PDR_NUMERIC_SENSOR_PDR_VARIED_RANGE_FIELD_MIN_LENGTH)

/* Minimum length of numeric effecter PDR */
#define PLDM_PDR_NUMERIC_EFFECTER_PDR_FIXED_LENGTH			   56
#define PLDM_PDR_NUMERIC_EFFECTER_PDR_VARIED_EFFECTER_DATA_SIZE_MIN_LENGTH 2
#define PLDM_PDR_NUMERIC_EFFECTER_PDR_VARIED_RANGE_FIELD_MIN_LENGTH	   5
#define PLDM_PDR_NUMERIC_EFFECTER_PDR_MIN_LENGTH                               \
	(PLDM_PDR_NUMERIC_EFFECTER_PDR_FIXED_LENGTH +                          \
	 PLDM_PDR_NUMERIC_EFFECTER_PDR_VARIED_EFFECTER_DATA_SIZE_MIN_LENGTH +  \
	 PLDM_PDR_NUMERIC_EFFECTER_PDR_VARIED_RANGE_FIELD_MIN_LENGTH)

/*
 * Minimum length of state sensor PDR, including the 10-byte common PDR
 * header, PLDMTerminusHandle, sensorID, entityType, entityInstanceNumber,
 * containerID, sensorInit, sensorAuxiliaryNamesPDR and compositeSensorCount
 * in `Table 81 - State Sensor PDR` of DSP0248 v1.3.0. The variable
 * possible_states[] array that follows is not covered by this minimum.
 */
#define PLDM_PLATFORM_STATE_SENSOR_PDR_MIN_LENGTH 23

/*
 * Minimum length of one possible_states[] entry of the state sensor PDR,
 * covering stateSetID and possibleStatesSize in `Table 81 - State Sensor PDR`
 * of DSP0248 v1.3.0. The possibleStates bitfield that follows is not covered
 * by this minimum.
 */
#define PLDM_PLATFORM_STATE_SENSOR_POSSIBLE_STATES_MIN_LENGTH 3

/*
 * Maximum compositeSensorCount of the state sensor PDR in
 * `Table 81 - State Sensor PDR` of DSP0248 v1.3.0.
 */
#define PLDM_PLATFORM_STATE_SENSOR_MAX_COMPOSITE_COUNT 8

/**
 * Minimum length of entity auxiliary name effecter PDR includes size of hdr,
 * entityType, entityInstanceNumber, entityContainerID, sharedNameCount and
 * nameStringCount in `Table 95 - Entity Auxiliary Names PDR format` of DSP0248
 * v1.2.2
 */
#define PLDM_PDR_ENTITY_AUXILIARY_NAME_PDR_MIN_LENGTH 8

/**
 * Minimum length of File Descriptor PDR, including size of PLDMTerminusHandle,
 * FileIdentifier, EntityType, EntityInstanceNumber, ContainerID,
 * SuperiorDirectoryFileIdentifier, FileClassification, OemFileClassification,
 * FileCapabilities, FileVersion, FileMaximumSize, FileMaximumFileDescriptorCount,
 * FileNameLength in `Table 108 - File Descriptor PDR` of DSP0248 v1.3.0
 * This also includes the size of the common PDR header 10 bytes.
 */
#define PLDM_PDR_FILE_DESCRIPTOR_PDR_MIN_LENGTH 36

#define PLDM_INVALID_EFFECTER_ID 0xffff

/* DSP0248 Table1 PLDM monitoring and control data types */
#define PLDM_STR_UTF_8_MAX_LEN	256
#define PLDM_STR_UTF_16_MAX_LEN 256

/* Wire-format substructure sizes */
#define PLDM_GET_EFFECTER_STATE_FIELD_SIZE 3

/* State fields count bounds */
#define PLDM_GET_EFFECTER_STATE_FIELD_COUNT_MIN 1
#define PLDM_GET_EFFECTER_STATE_FIELD_COUNT_MAX 8

/* Container ID */
/** @brief Table 2 - Parts of the Entity Identification Information format in
 *         PLDM Platform and Control spec, DSP0248 v1.2.2. "If this value is
 *         0x0000, the containing entity is considered to be the overall system"
 */
#define PLDM_PLATFORM_ENTITY_SYSTEM_CONTAINER_ID 0

enum pldm_effecter_data_size {
	PLDM_EFFECTER_DATA_SIZE_UINT8,
	PLDM_EFFECTER_DATA_SIZE_SINT8,
	PLDM_EFFECTER_DATA_SIZE_UINT16,
	PLDM_EFFECTER_DATA_SIZE_SINT16,
	PLDM_EFFECTER_DATA_SIZE_UINT32,
	PLDM_EFFECTER_DATA_SIZE_SINT32
};

enum pldm_range_field_format {
	PLDM_RANGE_FIELD_FORMAT_UINT8,
	PLDM_RANGE_FIELD_FORMAT_SINT8,
	PLDM_RANGE_FIELD_FORMAT_UINT16,
	PLDM_RANGE_FIELD_FORMAT_SINT16,
	PLDM_RANGE_FIELD_FORMAT_UINT32,
	PLDM_RANGE_FIELD_FORMAT_SINT32,
	PLDM_RANGE_FIELD_FORMAT_REAL32
};
#define PLDM_RANGE_FIELD_FORMAT_MAX PLDM_RANGE_FIELD_FORMAT_REAL32

enum set_request { PLDM_NO_CHANGE = 0x00, PLDM_REQUEST_SET = 0x01 };

enum effecter_state { PLDM_INVALID_VALUE = 0xff };

enum pldm_sensor_present_state {
	PLDM_SENSOR_UNKNOWN = 0x0,
	PLDM_SENSOR_NORMAL = 0x01,
	PLDM_SENSOR_WARNING = 0x02,
	PLDM_SENSOR_CRITICAL = 0x03,
	PLDM_SENSOR_FATAL = 0x04,
	PLDM_SENSOR_LOWERWARNING = 0x05,
	PLDM_SENSOR_LOWERCRITICAL = 0x06,
	PLDM_SENSOR_LOWERFATAL = 0x07,
	PLDM_SENSOR_UPPERWARNING = 0x08,
	PLDM_SENSOR_UPPERCRITICAL = 0x09,
	PLDM_SENSOR_UPPERFATAL = 0x0a
};

enum pldm_sensor_event_message_enable {
	PLDM_NO_EVENT_GENERATION,
	PLDM_EVENTS_DISABLED,
	PLDM_EVENTS_ENABLED,
	PLDM_OP_EVENTS_ONLY_ENABLED,
	PLDM_STATE_EVENTS_ONLY_ENABLED
};

enum pldm_effecter_oper_state {
	EFFECTER_OPER_STATE_ENABLED_UPDATEPENDING,
	EFFECTER_OPER_STATE_ENABLED_NOUPDATEPENDING,
	EFFECTER_OPER_STATE_DISABLED,
	EFFECTER_OPER_STATE_UNAVAILABLE,
	EFFECTER_OPER_STATE_STATUSUNKNOWN,
	EFFECTER_OPER_STATE_FAILED,
	EFFECTER_OPER_STATE_INITIALIZING,
	EFFECTER_OPER_STATE_SHUTTINGDOWN,
	EFFECTER_OPER_STATE_INTEST
};

enum pldm_platform_commands {
	PLDM_GET_TERMINUS_UID = 0x03,
	PLDM_SET_EVENT_RECEIVER = 0x04,
	PLDM_GET_EVENT_RECEIVER = 0x05,
	PLDM_PLATFORM_EVENT_MESSAGE = 0x0a,
	PLDM_POLL_FOR_PLATFORM_EVENT_MESSAGE = 0x0b,
	PLDM_EVENT_MESSAGE_SUPPORTED = 0x0c,
	PLDM_EVENT_MESSAGE_BUFFER_SIZE = 0x0d,
	PLDM_SET_NUMERIC_SENSOR_ENABLE = 0x10,
	PLDM_GET_SENSOR_READING = 0x11,
	PLDM_GET_SENSOR_THRESHOLDS = 0x12,
	PLDM_SET_SENSOR_THRESHOLDS = 0x13,
	PLDM_RESTORE_SENSOR_THRESHOLDS = 0x14,
	PLDM_GET_SENSOR_HYSTERESIS = 0x15,
	PLDM_SET_SENSOR_HYSTERESIS = 0x16,
	PLDM_INIT_NUMERIC_SENSOR = 0x17,
	PLDM_SET_STATE_SENSOR_ENABLES = 0x20,
	PLDM_GET_STATE_SENSOR_READINGS = 0x21,
	PLDM_INIT_STATE_SENSOR = 0x22,
	PLDM_SET_NUMERIC_EFFECTER_ENABLE = 0x30,
	PLDM_SET_NUMERIC_EFFECTER_VALUE = 0x31,
	PLDM_GET_NUMERIC_EFFECTER_VALUE = 0x32,
	PLDM_SET_STATE_EFFECTER_ENABLES = 0x38,
	PLDM_SET_STATE_EFFECTER_STATES = 0x39,
	PLDM_GET_STATE_EFFECTER_STATES = 0x3a,
	PLDM_GET_PLDM_EVENT_LOG_INFO = 0x40,
	PLDM_ENABLE_PLDM_EVENT_LOGGING = 0x41,
	PLDM_CLEAR_PLDM_EVENT_LOG = 0x42,
	PLDM_GET_PLDM_EVENT_LOG_TIMESTAMP = 0x43,
	PLDM_SET_PLDM_EVENT_LOG_TIMESTAMP = 0x44,
	PLDM_READ_PLDM_EVENT_LOG = 0x45,
	PLDM_GET_PLDM_EVENT_LOG_POLICY_INFO = 0x46,
	PLDM_SET_PLDM_EVENT_LOG_POLICY = 0x47,
	PLDM_FIND_PLDM_EVENT_LOG_ENTRY = 0x48,
	PLDM_GET_PDR_REPOSITORY_INFO = 0x50,
	PLDM_GET_PDR = 0x51,
	PLDM_FIND_PDR = 0x52,
	PLDM_RUN_INIT_AGENT = 0x58,
	PLDM_GET_PDR_REPOSITORY_SIGNATURE = 0x53,
};

/** @brief PLDM PDR types defined in DSP0248_1.3.0 section 28.2
 */
enum pldm_pdr_types {
	PLDM_TERMINUS_LOCATOR_PDR = 1,
	PLDM_NUMERIC_SENSOR_PDR = 2,
	PLDM_NUMERIC_SENSOR_INITIALIZATION_PDR = 3,
	PLDM_STATE_SENSOR_PDR = 4,
	PLDM_STATE_SENSOR_INITIALIZATION_PDR = 5,
	PLDM_SENSOR_AUXILIARY_NAMES_PDR = 6,
	PLDM_OEM_UNIT_PDR = 7,
	PLDM_OEM_STATE_SET_PDR = 8,
	PLDM_NUMERIC_EFFECTER_PDR = 9,
	PLDM_NUMERIC_EFFECTER_INITIALIZATION_PDR = 10,
	PLDM_STATE_EFFECTER_PDR = 11,
	PLDM_STATE_EFFECTER_INITIALIZATION_PDR = 12,
	PLDM_EFFECTER_AUXILIARY_NAMES_PDR = 13,
	PLDM_EFFECTER_OEM_SEMANTIC_PDR = 14,
	PLDM_PDR_ENTITY_ASSOCIATION = 15,
	PLDM_ENTITY_AUXILIARY_NAMES_PDR = 16,
	PLDM_OEM_ENTITY_ID_PDR = 17,
	PLDM_INTERRUPT_ASSOCIATION_PDR = 18,
	PLDM_EVENT_LOG_PDR = 19,
	PLDM_PDR_FRU_RECORD_SET = 20,
	PLDM_COMPACT_NUMERIC_SENSOR_PDR = 21,
	PLDM_REDFISH_RESOURCE_PDR = 22,
	PLDM_REDFISH_ENTITY_ASSOCIATION_PDR = 23,
	PLDM_REDFISH_ACTION_PDR = 24,
	PLDM_REDFISH_PARALLEL_RESOURCE_PDR = 25,
	PLDM_FILE_DESCRIPTOR_PDR = 30,
	PLDM_OEM_DEVICE_PDR = 126,
	PLDM_OEM_PDR = 127,
};

/** @brief PLDM effecter initialization schemes
 */
enum pldm_effecter_init {
	PLDM_NO_INIT,
	PLDM_USE_INIT_PDR,
	PLDM_ENABLE_EFFECTER,
	PLDM_DISABLE_EFECTER
};

/** @brief PLDM Platform M&C completion codes
 */
enum pldm_platform_completion_codes {
	PLDM_PLATFORM_INVALID_SENSOR_ID = 0x80,
	PLDM_PLATFORM_REARM_UNAVAILABLE_IN_PRESENT_STATE = 0x81,

	PLDM_PLATFORM_INVALID_EFFECTER_ID = 0x80,
	PLDM_PLATFORM_INVALID_STATE_VALUE = 0x81,

	PLDM_PLATFORM_INVALID_DATA_TRANSFER_HANDLE = 0x80,
	PLDM_PLATFORM_INVALID_TRANSFER_OPERATION_FLAG = 0x81,
	PLDM_PLATFORM_INVALID_RECORD_HANDLE = 0x82,
	PLDM_PLATFORM_INVALID_RECORD_CHANGE_NUMBER = 0x83,
	PLDM_PLATFORM_TRANSFER_TIMEOUT = 0x84,

	PLDM_PLATFORM_SET_EFFECTER_UNSUPPORTED_SENSORSTATE = 0x82,

	PLDM_PLATFORM_INVALID_PROTOCOL_TYPE = 0x80,
	PLDM_PLATFORM_ENABLE_METHOD_NOT_SUPPORTED = 0x81,
	PLDM_PLATFORM_HEARTBEAT_FREQUENCY_TOO_HIGH = 0x82,

	PLDM_PLATFORM_INVALID_SENSOR_OPERATIONAL_STATE = 0x81,
	PLDM_PLATFORM_EVENT_GENERATION_NOT_SUPPORTED = 0x82,
};

/** @brief PLDM Event types
 */
enum pldm_event_types {
	PLDM_SENSOR_EVENT = 0x00,
	PLDM_EFFECTER_EVENT = 0x01,
	PLDM_REDFISH_TASK_EXECUTED_EVENT = 0x02,
	PLDM_REDFISH_MESSAGE_EVENT = 0x03,
	PLDM_PDR_REPOSITORY_CHG_EVENT = 0x04,
	PLDM_MESSAGE_POLL_EVENT = 0x05,
	PLDM_HEARTBEAT_TIMER_ELAPSED_EVENT = 0x06,
	PLDM_CPER_EVENT = 0x07
};

/** @brief PLDM sensorEventClass states
 */
enum sensor_event_class_states {
	PLDM_SENSOR_OP_STATE,
	PLDM_STATE_SENSOR_STATE,
	PLDM_NUMERIC_SENSOR_STATE
};

/** @brief PLDM sensor supported states
 */
enum pldm_sensor_operational_state {
	PLDM_SENSOR_ENABLED,
	PLDM_SENSOR_DISABLED,
	PLDM_SENSOR_UNAVAILABLE,
	PLDM_SENSOR_STATUSUNKOWN,
	PLDM_SENSOR_FAILED,
	PLDM_SENSOR_INITIALIZING,
	PLDM_SENSOR_SHUTTINGDOWN,
	PLDM_SENSOR_INTEST
};

/** @brief PLDM operation states for Set Numeric/State Sensor State.
 *  This is a subset of pldm_sensor_operational_state.
 */
enum pldm_set_sensor_operational_state {
	PLDM_SET_SENSOR_ENABLED,
	PLDM_SET_SENSOR_DISABLED,
	PLDM_SET_SENSOR_UNAVAILABLE,
};

/** @brief PLDM pldmPDRRepositoryChgEvent class eventData format
 */
enum pldm_pdr_repository_chg_event_data_format {
	REFRESH_ENTIRE_REPOSITORY,
	FORMAT_IS_PDR_TYPES,
	FORMAT_IS_PDR_HANDLES
};

/** @brief PLDM pldmPDRRepositoryChgEvent class changeRecord format
 * eventDataOperation. See CHANGELOG.md for info on the alias members.
 */
enum pldm_pdr_repository_chg_event_change_record_event_data_operation {
	PLDM_REFRESH_ALL_RECORDS = 0,
	PLDM_RECORDS_DELETED = 1,
	PLDM_RECORDS_ADDED = 2,
	PLDM_RECORDS_MODIFIED = 3,

	PLDM_PDR_RECORDS_REFRESH_ALL = 0,
	PLDM_PDR_RECORDS_DELETED = 1,
	PLDM_PDR_RECORDS_ADDED = 2,
	PLDM_PDR_RECORDS_MODIFIED = 3
};

/** @brief PLDM NumericSensorStatePresentReading data type
 */
enum pldm_sensor_readings_data_type {
	PLDM_SENSOR_DATA_SIZE_UINT8,
	PLDM_SENSOR_DATA_SIZE_SINT8,
	PLDM_SENSOR_DATA_SIZE_UINT16,
	PLDM_SENSOR_DATA_SIZE_SINT16,
	PLDM_SENSOR_DATA_SIZE_UINT32,
	PLDM_SENSOR_DATA_SIZE_SINT32
};
#define PLDM_SENSOR_DATA_SIZE_MAX PLDM_SENSOR_DATA_SIZE_SINT32

/** @brief PLDM PlatformEventMessage response status
 */
enum pldm_platform_event_status {
	PLDM_EVENT_NO_LOGGING = 0x00,
	PLDM_EVENT_LOGGING_DISABLED = 0x01,
	PLDM_EVENT_LOG_FULL = 0x02,
	PLDM_EVENT_ACCEPTED_FOR_LOGGING = 0x03,
	PLDM_EVENT_LOGGED = 0x04,
	PLDM_EVENT_LOGGING_REJECTED = 0x05
};

/** @brief PLDM Terminus Locator PDR validity
 */
enum pldm_terminus_locator_pdr_validity {
	PLDM_TL_PDR_NOT_VALID,
	PLDM_TL_PDR_VALID
};

/** @brief PLDM Terminus Locator type
 */
enum pldm_terminus_locator_type {
	PLDM_TERMINUS_LOCATOR_TYPE_UID,
	PLDM_TERMINUS_LOCATOR_TYPE_MCTP_EID,
	PLDM_TERMINUS_LOCATOR_TYPE_SMBUS_RELATIVE,
	PLDM_TERMINUS_LOCATOR_TYPE_SYS_SW
};

/** @brief PLDM event message global enable for
 *  SetEventReceiver command
 */
enum pldm_event_message_global_enable {
	PLDM_EVENT_MESSAGE_GLOBAL_DISABLE,
	PLDM_EVENT_MESSAGE_GLOBAL_ENABLE_ASYNC,
	PLDM_EVENT_MESSAGE_GLOBAL_ENABLE_POLLING,
	PLDM_EVENT_MESSAGE_GLOBAL_ENABLE_ASYNC_KEEP_ALIVE
};

/** @brief PLDM DSP0248 1.2.1 table 74 sensorUnits enumeration
 */
enum pldm_sensor_units {
	PLDM_SENSOR_UNIT_NONE = 0x00,
	PLDM_SENSOR_UNIT_UNSPECIFIED,
	PLDM_SENSOR_UNIT_DEGRESS_C,
	PLDM_SENSOR_UNIT_DEGRESS_F,
	PLDM_SENSOR_UNIT_KELVINS,
	PLDM_SENSOR_UNIT_VOLTS,
	PLDM_SENSOR_UNIT_AMPS,
	PLDM_SENSOR_UNIT_WATTS,
	PLDM_SENSOR_UNIT_JOULES,
	PLDM_SENSOR_UNIT_COULOMBS,
	PLDM_SENSOR_UNIT_VA,
	PLDM_SENSOR_UNIT_NITS,
	PLDM_SENSOR_UNIT_LUMENS,
	PLDM_SENSOR_UNIT_LUX,
	PLDM_SENSOR_UNIT_CANDELAS,
	PLDM_SENSOR_UNIT_KPA,
	PLDM_SENSOR_UNIT_PSI,
	PLDM_SENSOR_UNIT_NEWTONS,
	PLDM_SENSOR_UNIT_CFM,
	PLDM_SENSOR_UNIT_RPM,
	PLDM_SENSOR_UNIT_HERTZ,
	PLDM_SENSOR_UNIT_SECONDS,
	PLDM_SENSOR_UNIT_MINUTES,
	PLDM_SENSOR_UNIT_HOURS,
	PLDM_SENSOR_UNIT_DAYS,
	PLDM_SENSOR_UNIT_WEEKS,
	PLDM_SENSOR_UNIT_MILS,
	PLDM_SENSOR_UNIT_INCHES,
	PLDM_SENSOR_UNIT_FEET,
	PLDM_SENSOR_UNIT_CUBIC_INCHES,
	PLDM_SENSOR_UNIT_CUBIC_FEET,
	PLDM_SENSOR_UNIT_METERS,
	PLDM_SENSOR_UNIT_CUBIC_CENTERMETERS,
	PLDM_SENSOR_UNIT_CUBIC_METERS,
	PLDM_SENSOR_UNIT_LITERS,
	PLDM_SENSOR_UNIT_FLUID_OUNCES,
	PLDM_SENSOR_UNIT_RADIANS,
	PLDM_SENSOR_UNIT_STERADIANS,
	PLDM_SENSOR_UNIT_REVOLUTIONS,
	PLDM_SENSOR_UNIT_CYCLES,
	PLDM_SENSOR_UNIT_GRAVITIES,
	PLDM_SENSOR_UNIT_OUNCES,
	PLDM_SENSOR_UNIT_POUNDS,
	PLDM_SENSOR_UNIT_FOOT_POUNDS,
	PLDM_SENSOR_UNIT_OUNCE_INCHES,
	PLDM_SENSOR_UNIT_GUESS,
	PLDM_SENSOR_UNIT_GILBERTS,
	PLDM_SENSOR_UNIT_HENRIES,
	PLDM_SENSOR_UNIT_FARADS,
	PLDM_SENSOR_UNIT_OHMS,
	PLDM_SENSOR_UNIT_SIEMENS,
	PLDM_SENSOR_UNIT_MOLES,
	PLDM_SENSOR_UNIT_BECQUERELS,
	PLDM_SENSOR_UNIT_PPM,
	PLDM_SENSOR_UNIT_DECIBELS,
	PLDM_SENSOR_UNIT_DBA,
	PLDM_SENSOR_UNIT_DBC,
	PLDM_SENSOR_UNIT_GRAYS,
	PLDM_SENSOR_UNIT_SIEVERTS,
	PLDM_SENSOR_UNIT_COLOR_TEMPERATURE_DEGRESS_K,
	PLDM_SENSOR_UNIT_BITS,
	PLDM_SENSOR_UNIT_BYTES,
	PLDM_SENSOR_UNIT_WORDS,
	PLDM_SENSOR_UNIT_DOUBLE_WORDS,
	PLDM_SENSOR_UNIT_QUAD_WORDS,
	PLDM_SENSOR_UNIT_PERCENTAGE,
	PLDM_SENSOR_UNIT_PASCALS,
	PLDM_SENSOR_UNIT_COUNTS,
	PLDM_SENSOR_UNIT_GRAMS,
	PLDM_SENSOR_UNIT_NEWTON_METERS,
	PLDM_SENSOR_UNIT_HITS,
	PLDM_SENSOR_UNIT_MISSES,
	PLDM_SENSOR_UNIT_RETRIES,
	PLDM_SENSOR_UNIT_OVERRUNS_OVERFLOWS,
	PLDM_SENSOR_UNIT_UNDERRUNS,
	PLDM_SENSOR_UNIT_COLLISIONS,
	PLDM_SENSOR_UNIT_PACKETS,
	PLDM_SENSOR_UNIT_MESSAGES,
	PLDM_SENSOR_UNIT_CHARATERS,
	PLDM_SENSOR_UNIT_ERRORS,
	PLDM_SENSOR_UNIT_CORRECTED_ERRORS,
	PLDM_SENSOR_UNIT_UNCORRECTABLE_ERRORS,
	PLDM_SENSOR_UNIT_SQUARE_MILS,
	PLDM_SENSOR_UNIT_SQUARE_INCHES,
	PLDM_SENSOR_UNIT_SQUARE_FEET,
	PLDM_SENSOR_UNIT_SQUARE_CENTIMETERS,
	PLDM_SENSOR_UNIT_SQUARE_METERS,
	PLDM_SENSOR_UNIT_OEMUNIT = 255
};

enum pldm_occurrence_rate {
	PLDM_RATE_UNIT_NONE = 0x0,
	PLDM_RATE_UNIT_PER_MICRO_SECOND,
	PLDM_RATE_UNIT_PER_MILLI_SECOND,
	PLDM_RATE_UNIT_PER_SECOND,
	PLDM_RATE_UNIT_PER_MINUTE,
	PLDM_RATE_UNIT_PER_HOUR,
	PLDM_RATE_UNIT_PER_DAY,
	PLDM_RATE_UNIT_PER_WEEK,
	PLDM_RATE_UNIT_PER_MONTH,
	PLDM_RATE_UNIT_PER_YEAR
};

/** @brief PLDM repository state */
enum pldm_repository_state {
	PLDM_AVAILABLE,
	PLDM_UPDATE_IN_PROGRESS,
	PLDM_FAILED
};

/** @brief PLDM repository data transfer handler timeout */
enum pldm_repository_data_transfer_handler_timeout {
	PLDM_NO_TIMEOUT,
	PLDM_DEFALUT_MINIMUM_TIMEOUT
};

/** @brief PLDM event message type */
enum pldm_event_message_type {
	PLDM_MESSAGE_TYPE_NOT_CONFIGURED = 0x00,
	PLDM_MESSAGE_TYPE_ASYNCHRONOUS = 0x01,
	PLDM_MESSAGE_TYPE_SYNCHRONOUS = 0x02,
	PLDM_MESSAGE_TYPE_ASYNCHRONOUS_WITH_HEARTBEAT = 0x03
};

/** @brief PLDM File Descriptor PDR's File Classification */
enum pldm_platform_file_class {
	PLDM_PLATFORM_FILE_CLASS_OEM = 0x00,
	PLDM_PLATFORM_FILE_CLASS_BOOT_LOG = 0x01,
	PLDM_PLATFORM_FILE_CLASS_SERIAL_TX_FIFO = 0x02,
	PLDM_PLATFORM_FILE_CLASS_SERIAL_RX_FIFO = 0x03,
	PLDM_PLATFORM_FILE_CLASS_DIAGNOSTIC_LOG = 0x04,
	PLDM_PLATFORM_FILE_CLASS_CRASH_DUMP_FILE = 0x05,
	PLDM_PLATFORM_FILE_CLASS_SECURITY_LOG = 0x06,
	PLDM_PLATFORM_FILE_CLASS_FRU_DATA_FILE = 0x07,
	PLDM_PLATFORM_FILE_CLASS_TELEMETRY_DATA_FILE = 0x08,
	PLDM_PLATFORM_FILE_CLASS_TELEMETRY_DATA_LOG = 0x09,
	PLDM_PLATFORM_FILE_CLASS_OTHER_LOG = 0xfd,
	PLDM_PLATFORM_FILE_CLASS_OTHER_FILE = 0xfe,
	PLDM_PLATFORM_FILE_CLASS_FILE_DIRECTORY = 0xff,
};

/** @struct pldm_pdr_hdr
 *
 *  Structure representing PLDM common PDR header
 */
struct pldm_pdr_hdr {
	uint32_t record_handle;
	uint8_t version;
	uint8_t type;
	uint16_t record_change_num;
	uint16_t length;
} __attribute__((packed));

/** @struct pldm_terminus_locator_pdr
 *
 *  Structure representing PLDM terminus locator PDR
 */
struct pldm_terminus_locator_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint8_t validity;
	uint8_t tid;
	uint16_t container_id;
	uint8_t terminus_locator_type;
	uint8_t terminus_locator_value_size;
	uint8_t terminus_locator_value[1];
} __attribute__((packed));

/** @struct pldm_sensor_auxiliary_names_pdr
 *
 *  Structure representing PLDM Sensor Auxiliary Names PDR
 */
struct pldm_sensor_auxiliary_names_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t sensor_id;
	uint8_t sensor_count;
	uint8_t names[1];
} __attribute__((packed));

/** @struct pldm_terminus_locator_type_mctp_eid
 *
 *  Structure representing terminus locator value for
 *  terminus locator type MCTP_EID
 */
struct pldm_terminus_locator_type_mctp_eid {
	uint8_t eid;
} __attribute__((packed));

/** @struct pldm_pdr_entity_association
 *
 *  Structure representing PLDM Entity Association PDR
 */
struct pldm_pdr_entity_association {
	uint16_t container_id;
	uint8_t association_type;
	pldm_entity container;
	uint8_t num_children;
	pldm_entity children[1];
} __attribute__((packed));

/** @struct pldm_pdr_fru_record_set
 *
 *  Structure representing PLDM FRU record set PDR
 */
struct pldm_pdr_fru_record_set {
	uint16_t terminus_handle;
	uint16_t fru_rsi;
	uint16_t entity_type;
	union {
		uint16_t entity_instance_num;
		uint16_t entity_instance;
	};
	uint16_t container_id;
} __attribute__((packed));

/** @struct pldm_state_sensor_pdr
 *
 *  Structure representing PLDM state sensor PDR
 */
struct pldm_state_sensor_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t sensor_id;
	uint16_t entity_type;
	uint16_t entity_instance;
	uint16_t container_id;
	uint8_t sensor_init;
	bool8_t sensor_auxiliary_names_pdr;
	uint8_t composite_sensor_count;
	uint8_t possible_states[1];
} __attribute__((packed));

/** @struct state_sensor_possible_states
 *
 *  Structure representing state enums for state sensor
 */
struct state_sensor_possible_states {
	uint16_t state_set_id;
	uint8_t possible_states_size;
	bitfield8_t states[1];
} __attribute__((packed));

/** @struct pldm_state_effecter_pdr
 *
 *  Structure representing PLDM state effecter PDR
 */
struct pldm_state_effecter_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t effecter_id;
	uint16_t entity_type;
	uint16_t entity_instance;
	uint16_t container_id;
	uint16_t effecter_semantic_id;
	uint8_t effecter_init;
	bool8_t has_description_pdr;
	uint8_t composite_effecter_count;
	uint8_t possible_states[1];
} __attribute__((packed));

/** @struct pldm_compact_numeric_sensor_pdr
 *
 *  Structure representing PLDM compact numeric sensor PDR
 */
struct pldm_compact_numeric_sensor_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t sensor_id;
	uint16_t entity_type;
	uint16_t entity_instance;
	uint16_t container_id;
	uint8_t sensor_name_length;
	uint8_t base_unit;
	int8_t unit_modifier;
	uint8_t occurrence_rate;
	bitfield8_t range_field_support;
	int32_t warning_high;
	int32_t warning_low;
	int32_t critical_high;
	int32_t critical_low;
	int32_t fatal_high;
	int32_t fatal_low;
	uint8_t sensor_name[1];
} __attribute__((packed));

/** @brief Encode PLDM state sensor PDR
 *
 * @param[in,out] sensor                 Structure to encode. All members of
 * sensor, except those mentioned in the @note below, should be initialized by
 * the caller.
 * @param[in]     allocation_size        Size of sensor allocation in bytes
 * @param[in]     possible_states        Possible sensor states
 * @param[in]     possible_states_size   Size of possible sensor states in bytes
 * @param[out]    actual_size            Size of sensor PDR. Set to 0 on error.
 * @return int    pldm_completion_codes
 *                PLDM_SUCCESS/PLDM_ERROR/PLDM_ERROR_INVALID_LENGTH
 *
 * @note The sensor parameter will be encoded in place.
 * @note Caller is responsible for allocation of the sensor parameter. Caller
 *       must allocate enough space for the base structure and the
 *       sensor->possible_states array, otherwise the function will fail.
 * @note sensor->hdr.length, .type, and .version will be set appropriately.
 */
int encode_state_sensor_pdr(
	struct pldm_state_sensor_pdr *sensor, size_t allocation_size,
	const struct state_sensor_possible_states *possible_states,
	size_t possible_states_size, size_t *actual_size);

/** @union union_effecter_data_size
 *
 *  The bit width and format of reading and threshold values that the effecter
 *  returns.
 *  Refer to: DSP0248_1.2.0: 28.11 Table 87
 */
typedef union {
	uint8_t value_u8;
	int8_t value_s8;
	uint16_t value_u16;
	int16_t value_s16;
	uint32_t value_u32;
	int32_t value_s32;
} union_effecter_data_size;

/** @union union_range_field_format
 *
 *  Indicates the format used for the nominalValue, normalMax, and normalMin
 *  fields.
 *  Refer to: DSP0248_1.2.0: 28.11 Table 87
 */
typedef union {
	uint8_t value_u8;
	int8_t value_s8;
	uint16_t value_u16;
	int16_t value_s16;
	uint32_t value_u32;
	int32_t value_s32;
	real32_t value_f32;
} union_range_field_format;

/** @struct pldm_numeric_effecter_value_pdr
 *
 *  Structure representing PLDM numeric effecter value PDR
 */
struct pldm_numeric_effecter_value_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t effecter_id;
	uint16_t entity_type;
	uint16_t entity_instance;
	uint16_t container_id;
	uint16_t effecter_semantic_id;
	uint8_t effecter_init;
	bool8_t effecter_auxiliary_names;
	uint8_t base_unit;
	int8_t unit_modifier;
	uint8_t rate_unit;
	uint8_t base_oem_unit_handle;
	uint8_t aux_unit;
	int8_t aux_unit_modifier;
	uint8_t aux_rate_unit;
	uint8_t aux_oem_unit_handle;
	bool8_t is_linear;
	uint8_t effecter_data_size;
	real32_t resolution;
	real32_t offset;
	uint16_t accuracy;
	uint8_t plus_tolerance;
	uint8_t minus_tolerance;
	real32_t state_transition_interval;
	real32_t transition_interval;
	union_effecter_data_size max_settable;
	union_effecter_data_size min_settable;
	uint8_t range_field_format;
	bitfield8_t range_field_support;
	union_range_field_format nominal_value;
	union_range_field_format normal_max;
	union_range_field_format normal_min;
	union_range_field_format rated_max;
	union_range_field_format rated_min;
} __attribute__((packed));

/** @union union_sensor_data_size
 *
 *  The bit width and format of reading and threshold values that the sensor
 *  returns.
 *  Refer to: DSP0248_1.2.0: 28.4 Table 78
 */
typedef union {
	uint8_t value_u8;
	int8_t value_s8;
	uint16_t value_u16;
	int16_t value_s16;
	uint32_t value_u32;
	int32_t value_s32;
} union_sensor_data_size;

/** @struct pldm_value_pdr_hdr
 *
 *  Structure representing PLDM PDR header for unpacked value
 *  Refer to: DSP0248_1.2.0: 28.1 Table 75
 */
struct pldm_value_pdr_hdr {
	uint32_t record_handle;
	uint8_t version;
	uint8_t type;
	uint16_t record_change_num;
	uint16_t length;
};

/** @struct pldm_platform_effecter_auxiliary_names_pdr
 *
 * Structure representing the fixed fields of an Effecter Auxiliary Names PDR
 * (type 13) as defined in DSP0248 v1.3.0, section 28.15, Table 93.
 */
struct pldm_platform_effecter_auxiliary_names_pdr {
	struct pldm_value_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t effecter_id;
	uint8_t effecter_count;
};

/**
 * Minimum length of an Effecter Auxiliary Names PDR, including the common PDR
 * header and the fixed fields defined by DSP0248 v1.3.0, Table 93.
 */
#define PLDM_PLATFORM_EFFECTER_AUXILIARY_NAMES_PDR_MIN_LENGTH 15

/** @struct pldm_platform_effecter_auxiliary_name
 *
 * Structure representing a single effecter entry decoded from an Effecter
 * Auxiliary Names PDR. Use
 * @ref foreach_pldm_platform_effecter_auxiliary_name to iterate each
 * name string within the effecter name set.
 */
struct pldm_platform_effecter_auxiliary_name_set {
	uint8_t name_string_count;
};

/** @struct pldm_platform_effecter_auxiliary_name
 *
 * Structure representing a single (language tag, UTF-16BE name) pair decoded
 * from an effecter's name strings. Both fields point into the original PDR
 * message buffer and include their wire-format terminators. Consumers are
 * responsible for decoding the UTF-16BE name.
 */
struct pldm_platform_effecter_auxiliary_name {
	struct variable_field name_language_tag;
	struct variable_field effecter_name;
};

/** @struct pldm_platform_effecter_auxiliary_names_iter
 *
 * Outer iterator for iterating over effecters in an Effecter Auxiliary Names
 * PDR. Initialized by @ref decode_pldm_platform_effecter_auxiliary_names_pdr.
 */
struct pldm_platform_effecter_auxiliary_name_set_iter {
	struct variable_field field;
	size_t count;
};

LIBPLDM_ITERATOR
bool pldm_platform_effecter_auxiliary_name_set_iter_end(
	const struct pldm_platform_effecter_auxiliary_name_set_iter *iter)
{
	return !iter->count;
}

LIBPLDM_ITERATOR
bool pldm_platform_effecter_auxiliary_name_set_iter_next(
	struct pldm_platform_effecter_auxiliary_name_set_iter *iter)
{
	if (!iter->count) {
		return false;
	}

	iter->count--;
	return true;
}

/** @brief Decode the fixed fields of an Effecter Auxiliary Names PDR and
 *         initialize an iterator over the effecter entries
 *
 * @param[in] data - PDR data
 * @param[in] data_length - Length of PDR data
 * @param[out] pdr - Decoded fixed PDR fields
 * @param[out] iter - Iterator initialized to walk the effecter entries
 *
 * @return 0 on success, negative errno on error
 */
int decode_pldm_platform_effecter_auxiliary_names_pdr(
	const void *data, size_t data_length,
	struct pldm_platform_effecter_auxiliary_names_pdr *pdr,
	struct pldm_platform_effecter_auxiliary_name_set_iter *iter);

/** @brief Decode a single effecter entry from the outer iterator
 *
 * @param[in,out] iter - The outer effecter iterator
 * @param[out] effecter - Decoded effecter entry (name_string_count)
 *
 * @return 0 on success, negative errno on error
 */
int decode_pldm_platform_effecter_auxiliary_name_set_from_iter(
	struct pldm_platform_effecter_auxiliary_name_set_iter *iter,
	struct pldm_platform_effecter_auxiliary_name_set *effecter);

/** @brief Iterate effecters in an Effecter Auxiliary Names PDR
 *
 * @param iter The @ref pldm_platform_effecter_auxiliary_names_iter
 *             lvalue initialized by
 *             @ref decode_pldm_platform_effecter_auxiliary_names_pdr
 * @param effecter The @ref pldm_platform_effecter_auxiliary_name
 *                 lvalue into which the next effecter entry is decoded
 * @param rc An lvalue of type int into which the return code from the decoding
 *           will be placed. Iteration stops once rc is non-zero, including
 *           when the nested
 *           @ref foreach_pldm_platform_effecter_auxiliary_name loop
 *           leaves an error in rc, so that error is preserved.
 *
 * Example use:
 *
 * @code
 * struct pldm_platform_effecter_auxiliary_name_set_iter iter;
 * struct pldm_platform_effecter_auxiliary_name_set effecter;
 * struct pldm_platform_effecter_auxiliary_names_pdr pdr;
 * int rc;
 *
 * rc = decode_pldm_platform_effecter_auxiliary_names_pdr(data, data_length,
 *                                                       &pdr, &iter);
 * if (rc) {
 *     // Handle error
 * }
 *
 * foreach_pldm_platform_effecter_auxiliary_name_set(iter, effecter, rc) {
 *     struct pldm_platform_effecter_auxiliary_name name;
 *
 *     foreach_pldm_platform_effecter_auxiliary_name(
 *             iter, effecter, name, rc) {
 *         // Access name.tag.ptr and name.name.ptr
 *     }
 *
 *     if (rc) {
 *         // Handle name decoding error
 *     }
 * }
 *
 * if (rc) {
 *     // Handle effecter or name decoding error
 * }
 * @endcode
 */
#define foreach_pldm_platform_effecter_auxiliary_name_set(iter, effecter, rc)     \
	for ((rc) = 0;                                                            \
	     !(rc) &&                                                             \
	     !pldm_platform_effecter_auxiliary_name_set_iter_end(&(iter)) &&      \
	     !((rc) = decode_pldm_platform_effecter_auxiliary_name_set_from_iter( \
		       &(iter), &(effecter)));                                    \
	     pldm_platform_effecter_auxiliary_name_set_iter_next(&(iter)))

/** @struct pldm_platform_effecter_auxiliary_name_iter
 *
 * Inner iterator for iterating over name strings within a single effecter.
 * Initialized by
 * @ref pldm_platform_effecter_auxiliary_name_iter_init inside
 * @ref foreach_pldm_platform_effecter_auxiliary_name.
 */
struct pldm_platform_effecter_auxiliary_name_iter {
	struct variable_field *field;
	size_t count;
};

LIBPLDM_ITERATOR
struct pldm_platform_effecter_auxiliary_name_iter
pldm_platform_effecter_auxiliary_name_iter_init(
	struct pldm_platform_effecter_auxiliary_name_set_iter *effecters,
	const struct pldm_platform_effecter_auxiliary_name_set *effecter)
{
	struct pldm_platform_effecter_auxiliary_name_iter iter = {
		&effecters->field, effecter->name_string_count
	};
	return iter;
}

LIBPLDM_ITERATOR
bool pldm_platform_effecter_auxiliary_name_iter_end(
	const struct pldm_platform_effecter_auxiliary_name_iter *iter)
{
	return !iter->count;
}

LIBPLDM_ITERATOR
bool pldm_platform_effecter_auxiliary_name_iter_next(
	struct pldm_platform_effecter_auxiliary_name_iter *iter)
{
	if (!iter->count) {
		return false;
	}

	iter->count--;
	return true;
}

/** @brief Decode one (language tag, UTF16 name) pair from the inner iterator
 *
 * @param[in,out] iter - The inner name iterator
 * @param[out] entry - Decoded name entry
 *
 * @return 0 on success, negative errno on error
 */
int decode_pldm_platform_effecter_auxiliary_name_from_iter(
	struct pldm_platform_effecter_auxiliary_name_iter *iter,
	struct pldm_platform_effecter_auxiliary_name *entry);

/** @brief Iterate name strings within a single effecter
 *
 * @param effecters The outer
 *        @ref pldm_platform_effecter_auxiliary_name_set_iter lvalue
 * @param effecter The @ref pldm_platform_effecter_auxiliary_name_set
 *                 lvalue of the current effecter
 * @param name The @ref pldm_platform_effecter_auxiliary_name lvalue
 *             into which the next name is decoded
 * @param rc An lvalue of type int
 */
#define foreach_pldm_platform_effecter_auxiliary_name(effecters, effecter,     \
						      name, rc)                \
	for (struct pldm_platform_effecter_auxiliary_name_iter name##_iter =   \
		     ((rc) = 0,                                                \
		     pldm_platform_effecter_auxiliary_name_iter_init(          \
			      &(effecters), &(effecter)));                     \
	     (!pldm_platform_effecter_auxiliary_name_iter_end(                 \
		      &(name##_iter)) &&                                       \
	      !((rc) = decode_pldm_platform_effecter_auxiliary_name_from_iter( \
			&(name##_iter), &(name))));                            \
	     pldm_platform_effecter_auxiliary_name_iter_next(&(name##_iter)))

/** @struct pldm_platform_state_sensor_pdr
 *
 *  Structure representing the fixed portion of the State Sensor PDR defined in
 *  `Table 81 - State Sensor PDR` of DSP0248 v1.3.0, up to and including
 *  compositeSensorCount. The trailing variable-length possible_states[] array
 *  is iterated by the caller and is not represented here.
 *
 *  This is the unpacked representation exchanged with
 *  encode_pldm_platform_state_sensor_pdr() and
 *  decode_pldm_platform_state_sensor_pdr(); see @ref pldm_state_sensor_pdr for
 *  the legacy packed representation.
 */
struct pldm_platform_state_sensor_pdr {
	struct pldm_value_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t sensor_id;
	uint16_t entity_type;
	uint16_t entity_instance_number;
	uint16_t container_id;
	uint8_t sensor_init;
	bool8_t sensor_auxiliary_names_pdr;
	uint8_t composite_sensor_count;
};

/** @struct pldm_platform_state_sensor_possible_states
 *
 *  Structure representing the fixed fields of one possible_states entry of the
 *  State Sensor PDR defined in `Table 81 - State Sensor PDR` of DSP0248 v1.3.0,
 *  up to and including possibleStatesSize. The trailing variable-length states[]
 *  bitfield array is iterated with
 *  foreach_pldm_platform_state_sensor_pdr_states() and is not represented here.
 */
struct pldm_platform_state_sensor_possible_states {
	uint16_t state_set_id;
	uint8_t possible_states_size;
};

/** @struct pldm_numeric_sensor_value_pdr
 *
 *  Structure representing PLDM Numeric Sensor PDR for unpacked value
 *  Refer to: DSP0248_1.2.0: 28.4 Table 78
 */
struct pldm_numeric_sensor_value_pdr {
	struct pldm_value_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t sensor_id;
	uint16_t entity_type;
	union {
		uint16_t entity_instance_num;
		uint16_t entity_instance;
	};
	uint16_t container_id;
	uint8_t sensor_init;
	bool8_t sensor_auxiliary_names_pdr;
	uint8_t base_unit;
	int8_t unit_modifier;
	uint8_t rate_unit;
	uint8_t base_oem_unit_handle;
	uint8_t aux_unit;
	int8_t aux_unit_modifier;
	uint8_t aux_rate_unit;
	uint8_t rel;
	uint8_t aux_oem_unit_handle;
	bool8_t is_linear;
	uint8_t sensor_data_size;
	real32_t resolution;
	real32_t offset;
	uint16_t accuracy;
	uint8_t plus_tolerance;
	uint8_t minus_tolerance;
	union_sensor_data_size hysteresis;
	bitfield8_t supported_thresholds;
	bitfield8_t threshold_and_hysteresis_volatility;
	real32_t state_transition_interval;
	real32_t update_interval;
	union_sensor_data_size max_readable;
	union_sensor_data_size min_readable;
	uint8_t range_field_format;
	bitfield8_t range_field_support;
	union_range_field_format nominal_value;
	union_range_field_format normal_max;
	union_range_field_format normal_min;
	union_range_field_format warning_high;
	union_range_field_format warning_low;
	union_range_field_format critical_high;
	union_range_field_format critical_low;
	union_range_field_format fatal_high;
	union_range_field_format fatal_low;
};

typedef char16_t pldm_utf16be;

struct pldm_entity_auxiliary_name {
	/* name_language_tag type is char which terminator is 0x00*/
	char *tag;
	/**
	 * entity_aux_name type is str_utf16be which terminator is 0x00 0x00.
	 * The two bytes of one characters is in BE order.
	 */
	pldm_utf16be *name;
};

struct pldm_entity_auxiliary_names_pdr {
	struct pldm_value_pdr_hdr hdr;
	pldm_entity container;
	uint8_t shared_name_count;
	uint8_t name_string_count;
	struct pldm_entity_auxiliary_name *names;
	size_t auxiliary_name_data_size;
#ifndef __cplusplus
#if defined __has_attribute
	/*
	 * auxiliary_name_data is organised in the fashion of struct-of-arrays, by
	 * contrast to the approach of an array-of-structs. By Table 95 the entity
	 * name data is provided in (ASCII, UTF16-BE) pairs, but we rearrange that
	 * to be an array of UTF16-BE strings followed by an array of ASCII strings,
	 * with the pairs associated by index, to maintain alignment.
	 */
	static_assert(__has_attribute(aligned),
		      "auxiliary_name_data risks undefined behaviour");
	char auxiliary_name_data[]
		__attribute__((aligned(alignof(pldm_utf16be))));
#else
#error ("__has_attribute() support is required to uphold runtime safety")
#endif
#endif
};

/** @struct state_effecter_possible_states
 *
 *  Structure representing state enums for state effecter
 */
struct state_effecter_possible_states {
	uint16_t state_set_id;
	uint8_t possible_states_size;
	bitfield8_t states[1];
} __attribute__((packed));

/** @struct pldm_effecter_aux_name_pdr
 *
 *  Structure representing PLDM aux name numeric effecter value PDR
 */
struct pldm_effecter_aux_name_pdr {
	struct pldm_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t effecter_id;
	uint8_t effecter_count;
	uint8_t effecter_names[1];
} __attribute__((packed));

/** @struct pldm_platform_file_descriptor_pdr
 *
 *  Structure representing PLDM File Descriptor PDR for unpacked value
 *  Refer to: DSP0248_1.3.0: 28.30 Table 108
 */

struct pldm_platform_file_descriptor_pdr {
	struct pldm_value_pdr_hdr hdr;
	uint16_t terminus_handle;
	uint16_t file_identifier;
	pldm_entity container;
	uint16_t superior_directory_file_identifier;
	uint8_t file_classification;
	uint8_t oem_file_classification;
	bitfield16_t file_capabilities;
	ver32_t file_version;
	uint32_t file_maximum_size;
	uint8_t file_maximum_file_descriptor_count;
	struct variable_field file_name;
	struct variable_field oem_file_classification_name;
};

/** @brief Encode PLDM state effecter PDR
 *
 * @param[in,out] effecter               Structure to encode. All members of
 *                                       effecter, except those mentioned in
 *                                       the @note below, should be initialized
 *                                       by the caller.
 * @param[in]     allocation_size        Size of effecter allocation in bytes
 * @param[in]     possible_states        Possible effecter states
 * @param[in]     possible_states_size   Size of possible effecter states in
 *                                       bytes
 * @param[out]    actual_size            Size of effecter PDR. Set to 0 on
 *                                       error.
 * @return int    pldm_completion_codes
 *                PLDM_SUCCESS/PLDM_ERROR/PLDM_ERROR_INVALID_LENGTH
 *
 * @note The effecter parameter will be encoded in place.
 * @note Caller is responsible for allocation of the effecter parameter. Caller
 *       must allocate enough space for the base structure and the
 *       effecter->possible_states array, otherwise the function will fail.
 * @note effecter->hdr.length, .type, and .version will be set appropriately.
 */
int encode_state_effecter_pdr(
	struct pldm_state_effecter_pdr *effecter, size_t allocation_size,
	const struct state_effecter_possible_states *possible_states,
	size_t possible_states_size, size_t *actual_size);

/** @struct set_effecter_state_field
 *
 *  Structure representing a stateField in SetStateEffecterStates command */

typedef struct state_field_for_state_effecter_set {
	uint8_t set_request;	//!< Whether to change the state
	uint8_t effecter_state; //!< Expected state of the effecter
} __attribute__((packed)) set_effecter_state_field;

/** @struct get_sensor_readings_field
 *
 *  Structure representing a stateField in GetStateSensorReadings command */

typedef struct state_field_for_get_state_sensor_readings {
	uint8_t sensor_op_state; //!< The state of the sensor itself
	uint8_t present_state;	 //!< Return a state value
	uint8_t previous_state; //!< The state that the presentState was entered
				//! from. This must be different from the
				//! present state
	uint8_t event_state;	//!< Return a state value from a PLDM State Set
				//! that is associated with the sensor
} __attribute__((packed)) get_sensor_state_field;

/** @struct get_effecter_state_field
 *
 *  Structure representing a stateField in GetStateEffecterStates command
 */
typedef struct state_field_for_get_state_effecter_states {
	uint8_t effecter_op_state; //!< The state of the effecter itself
	uint8_t pending_state; //!< The state that is currently being processed
	uint8_t present_state; //!< Return a state value
} get_effecter_state_field;

/** @struct PLDM_SetStateEffecterStates_Request
 *
 *  Structure representing PLDM set state effecter states request.
 */
struct pldm_set_state_effecter_states_req {
	uint16_t effecter_id;
	uint8_t comp_effecter_count;
	set_effecter_state_field field[8];
} __attribute__((packed));

#define PLDM_SET_STATE_EFFECTER_STATES_MIN_REQ_BYTES 5

/** @struct pldm_get_pdr_repository_info_resp
 *
 *  Structure representing GetPDRRepositoryInfo response packet
 */
struct pldm_pdr_repository_info_resp {
	uint8_t completion_code;
	uint8_t repository_state;
	uint8_t update_time[PLDM_TIMESTAMP104_SIZE];
	uint8_t oem_update_time[PLDM_TIMESTAMP104_SIZE];
	uint32_t record_count;
	uint32_t repository_size;
	uint32_t largest_record_size;
	uint8_t data_transfer_handle_timeout;
} __attribute__((packed));

/** @struct pldm_get_pdr_resp
 *
 *  structure representing GetPDR response packet
 *  transfer CRC is not part of the structure and will be
 *  added at the end of last packet in multipart transfer
 */
struct pldm_get_pdr_resp {
	uint8_t completion_code;
	uint32_t next_record_handle;
	uint32_t next_data_transfer_handle;
	uint8_t transfer_flag;
	uint16_t response_count;
	uint8_t record_data[1];
} __attribute__((packed));

/** @struct pldm_get_pdr_req
 *
 *  structure representing GetPDR request packet
 */
struct pldm_get_pdr_req {
	uint32_t record_handle;
	uint32_t data_transfer_handle;
	uint8_t transfer_op_flag;
	uint16_t request_count;
	uint16_t record_change_number;
} __attribute__((packed));

/** @struct pldm_set_event_receiver_req
 *
 * Structure representing SetEventReceiver command.
 * This structure applies only for MCTP as a transport type.
 */
struct pldm_set_event_receiver_req {
	uint8_t event_message_global_enable;
	uint8_t transport_protocol_type;
	uint8_t event_receiver_address_info;
	uint16_t heartbeat_timer;
} __attribute__((packed));

/** @struct pldm_get_event_receiver_resp
 *
 * Structure representing GetEventReceiver command.
 */
struct pldm_get_event_receiver_resp {
	uint8_t completion_code;
	uint8_t transport_protocol_type;
	union {
		uint8_t mctp_eid;
		struct variable_field vendor_specific;
	} event_receiver_address;
};

/** @struct pldm_event_message_buffer_size_req
 *
 *  Structure representing EventMessageBufferSizes command request data
 */
struct pldm_event_message_buffer_size_req {
	uint16_t event_receiver_max_buffer_size;
} __attribute__((packed));

/** @struct pldm_event_message_buffer_size_resp
 *
 *  Structure representing EventMessageBufferSizes command response data
 */
struct pldm_event_message_buffer_size_resp {
	uint8_t completion_code;
	uint16_t terminus_max_buffer_size;
} __attribute__((packed));

/** @struct pldm_platform_event_message_supported_req
 *
 *  structure representing PlatformEventMessageSupported command request data
 */
struct pldm_event_message_supported_req {
	uint8_t format_version;
} __attribute__((packed));

/** @struct pldm_event_message_supported_response
 *
 *  structure representing EventMessageSupported command response data
 */
struct pldm_event_message_supported_resp {
	uint8_t completion_code;
	uint8_t synchrony_configuration;
	bitfield8_t synchrony_configuration_supported;
	uint8_t number_event_class_returned;
	uint8_t event_class[1];
} __attribute__((packed));

/** @struct pldm_set_numeric_effecter_value_req
 *
 *  structure representing SetNumericEffecterValue request packet
 */
struct pldm_set_numeric_effecter_value_req {
	uint16_t effecter_id;
	uint8_t effecter_data_size;
	uint8_t effecter_value[1];
} __attribute__((packed));

/** @struct pldm_get_state_sensor_readings_req
 *
 *  Structure representing PLDM get state sensor readings request.
 */
struct pldm_get_state_sensor_readings_req {
	uint16_t sensor_id;
	bitfield8_t sensor_rearm;
	uint8_t reserved;
} __attribute__((packed));

/** @struct pldm_get_state_sensor_readings_resp
 *
 *  Structure representing PLDM get state sensor readings response.
 */
struct pldm_get_state_sensor_readings_resp {
	uint8_t completion_code;
	uint8_t comp_sensor_count;
	get_sensor_state_field field[1];
} __attribute__((packed));

/** @struct pldm_get_state_effecter_states_req
 *
 *  structure representing GetStateEffecterStates request packet
 */
struct pldm_get_state_effecter_states_req {
	uint16_t effecter_id;
};

/** @struct pldm_get_state_effecter_states_resp
 *
 *  Structure representing PLDM get state effecter states response.
 */
struct pldm_get_state_effecter_states_resp {
	uint8_t completion_code;
	uint8_t comp_effecter_count;
	get_effecter_state_field field[PLDM_GET_EFFECTER_STATE_FIELD_COUNT_MAX];
};

/** @struct pldm_sensor_event
 *
 *  structure representing sensorEventClass
 */
struct pldm_sensor_event_data {
	uint16_t sensor_id;
	uint8_t sensor_event_class_type;
	uint8_t event_class[1];
} __attribute__((packed));

/** @struct pldm_state_sensor_state
 *
 *  structure representing sensorEventClass for stateSensorState
 */
struct pldm_sensor_event_state_sensor_state {
	uint8_t sensor_offset;
	uint8_t event_state;
	uint8_t previous_event_state;
} __attribute__((packed));

/** @struct pldm_sensor_event_numeric_sensor_state
 *
 *  structure representing sensorEventClass for stateSensorState
 */
struct pldm_sensor_event_numeric_sensor_state {
	uint8_t event_state;
	uint8_t previous_event_state;
	uint8_t sensor_data_size;
	uint8_t present_reading[1];
} __attribute__((packed));

/** @struct pldm_sensor_event_sensor_op_state
 *
 *  structure representing sensorEventClass for SensorOpState
 */
struct pldm_sensor_event_sensor_op_state {
	uint8_t present_op_state;
	uint8_t previous_op_state;
} __attribute__((packed));

/** @struct pldm_message_poll_event
 *
 *  structure representing pldmMessagePollEvent
 */
struct pldm_message_poll_event {
	uint8_t format_version;
	uint16_t event_id;
	uint32_t data_transfer_handle;
};

/** @struct pldm_platform_cper_event
 *
 *  structure representing cperEvent fields
 */
struct pldm_platform_cper_event {
	uint8_t format_version;
	uint8_t format_type;
	uint16_t event_data_length;
#ifndef __cplusplus
	uint8_t event_data[] LIBPLDM_CC_COUNTED_BY(event_data_length);
#endif
};

/** @brief PLDM CPER event format type */
enum pldm_platform_cper_event_format {
	PLDM_PLATFORM_CPER_EVENT_WITH_HEADER = 0x00,
	PLDM_PLATFORM_CPER_EVENT_WITHOUT_HEADER = 0x01
};

/** @struct pldm_platform_event_message_req
 *
 *  structure representing PlatformEventMessage command request data
 */
struct pldm_platform_event_message_req {
	uint8_t format_version;
	uint8_t tid;
	uint8_t event_class;
	uint8_t event_data[1];
} __attribute__((packed));

/** @struct pldm_poll_for_platform_event_message_req
 *
 *  structure representing PollForPlatformEventMessage command request data
 */
struct pldm_poll_for_platform_event_message_req {
	uint8_t format_version;
	uint8_t transfer_operation_flag;
	uint32_t data_transfer_handle;
	uint16_t event_id_to_acknowledge;
};

/** @struct pldm_poll_for_platform_event_message_min_resp
 *
 *  structure representing PollForPlatformEventMessage command response data
 */
struct pldm_poll_for_platform_event_message_min_resp {
	uint8_t completion_code;
	uint8_t tid;
	uint16_t event_id;
};

/** @struct pldm_platform_event_message_response
 *
 *  structure representing PlatformEventMessage command response data
 */
struct pldm_platform_event_message_resp {
	uint8_t completion_code;
	uint8_t platform_event_status;
} __attribute__((packed));

/** @struct pldm_pdr_repository_chg_event_data
 *
 *  structure representing pldmPDRRepositoryChgEvent class eventData
 */
struct pldm_pdr_repository_chg_event_data {
	uint8_t event_data_format;
	uint8_t number_of_change_records;
	uint8_t change_records[1];
} __attribute__((packed));

/** @struct pldm_pdr_repository_chg_event_change_record_data
 *
 *  structure representing pldmPDRRepositoryChgEvent class eventData's change
 *  record data
 */
struct pldm_pdr_repository_change_record_data {
	uint8_t event_data_operation;
	uint8_t number_of_change_entries;
	uint32_t change_entry[1];
} __attribute__((packed));

/** @struct pldm_get_numeric_effecter_value_req
 *
 *  structure representing GetNumericEffecterValue request packet
 */
struct pldm_get_numeric_effecter_value_req {
	uint16_t effecter_id;
} __attribute__((packed));

/** @struct pldm_get_numeric_effecter_value_resp
 *
 *  structure representing GetNumericEffecterValue response packet
 */
struct pldm_get_numeric_effecter_value_resp {
	uint8_t completion_code;
	uint8_t effecter_data_size;
	uint8_t effecter_oper_state;
	uint8_t pending_and_present_values[1];
} __attribute__((packed));

/** @struct pldm_get_sensor_reading_req
 *
 *  Structure representing PLDM get sensor reading request
 */
struct pldm_get_sensor_reading_req {
	uint16_t sensor_id;
	bool8_t rearm_event_state;
} __attribute__((packed));

/** @struct pldm_get_sensor_reading_resp
 *
 *  Structure representing PLDM get sensor reading response
 */
struct pldm_get_sensor_reading_resp {
	uint8_t completion_code;
	uint8_t sensor_data_size;
	uint8_t sensor_operational_state;
	uint8_t sensor_event_message_enable;
	uint8_t present_state;
	uint8_t previous_state;
	uint8_t event_state;
	uint8_t present_reading[1];
} __attribute__((packed));

/* DSP0248 v1.3.0 Table 30 and Table 40 */
#define PLDM_PLATFORM_SET_SENSOR_EVENT_MESSAGE_NO_CHANGE		0x00
#define PLDM_PLATFORM_SET_SENSOR_EVENT_MESSAGE_DISABLE_EVENTS		0x01
#define PLDM_PLATFORM_SET_SENSOR_EVENT_MESSAGE_ENABLE_EVENTS		0x02
#define PLDM_PLATFORM_SET_SENSOR_EVENT_MESSAGE_ENABLE_OP_EVENTS_ONLY	0x03
#define PLDM_PLATFORM_SET_SENSOR_EVENT_MESSAGE_ENABLE_STATE_EVENTS_ONLY 0x04

/** @struct pldm_platform_set_numeric_sensor_enable_req
 *
 *  Structure representing a SetNumericSensorEnable request
 */
struct pldm_platform_set_numeric_sensor_enable_req {
	uint16_t sensor_id;
	uint8_t sensor_operational_state;
	uint8_t sensor_event_message_enable;
};

#define PLDM_PLATFORM_SET_NUMERIC_SENSOR_ENABLE_REQ_BYTES  4
#define PLDM_PLATFORM_SET_NUMERIC_SENSOR_ENABLE_RESP_BYTES 1

/** @struct pldm_platform_set_state_sensor_enables_op_field
 *
 *  Structure representing an opField entry of a SetStateSensorEnables
 *  request, defined in `Table 40 - SetStateSensorEnables opField format`
 *  of DSP0248 v1.3.0
 */
struct pldm_platform_set_state_sensor_enables_op_field {
	uint8_t sensor_operational_state;
	uint8_t sensor_event_message_enable;
};

#define PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_MAX_COUNT 8

/** @struct pldm_platform_set_state_sensor_enables_req
 *
 *  Structure representing a SetStateSensorEnables request, defined in
 *  `Table 39 - SetStateSensorEnables command format` of DSP0248 v1.3.0
 */
struct pldm_platform_set_state_sensor_enables_req {
	uint16_t sensor_id;
	uint8_t composite_sensor_count;
	struct pldm_platform_set_state_sensor_enables_op_field
		op_fields[PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_MAX_COUNT];
};

#define PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_MIN_REQ_BYTES (3 + (2 * 1))
#define PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_MAX_REQ_BYTES                   \
	(3 + (2 * PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_MAX_COUNT))

/** @struct pldm_platform_set_state_sensor_enables_resp
 *
 *  Structure representing a SetStateSensorEnables response
 */
struct pldm_platform_set_state_sensor_enables_resp {
	uint8_t completion_code;
};

#define PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_RESP_BYTES 1

/* Responder */

/* SetNumericEffecterEnable */

/** @struct pldm_platform_set_numeric_effecter_enable_req
 *
 *  @brief SetNumericEffecterEnable request parameters
 *
 *  DSP0248 v1.3.0 Table 47 lists effecterOperationalState as
 *  `{ enabled, disabled = 2, unavailable }`, and defines those values by
 *  reference to GetStateEffecterStates, which in turn defers to the
 *  effecterOperationalState enumeration of Table 49. That enumeration is the
 *  one described by `enum pldm_effecter_oper_state`, and there values 0 and 1
 *  are both flavours of `enabled`. effecter_operational_state must therefore
 *  be one of:
 *  - EFFECTER_OPER_STATE_ENABLED_UPDATEPENDING
 *  - EFFECTER_OPER_STATE_ENABLED_NOUPDATEPENDING
 *  - EFFECTER_OPER_STATE_DISABLED
 *  - EFFECTER_OPER_STATE_UNAVAILABLE
 */
struct pldm_platform_set_numeric_effecter_enable_req {
	uint16_t effecter_id;
	uint8_t effecter_operational_state;
};
#define PLDM_PLATFORM_SET_NUMERIC_EFFECTER_ENABLE_REQ_BYTES  3
#define PLDM_PLATFORM_SET_NUMERIC_EFFECTER_ENABLE_RESP_BYTES 1

/** @brief Create a PLDM request message for SetNumericEffecterEnable
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] req - Pointer to request structure
 *  @param[out] msg - Message will be written to this
 *  @param[in,out] payload_length - Length of the message payload buffer. Will
 *                  be updated to the length of the encoded message, which will
 *                  be less than or equal to the provided value.
 *  @return 0 on success, negative errno value on failure:
 *          - -EINVAL: msg, req, or payload_length is NULL
 *          - -EPROTO: effecter_operational_state has an unsupported value
 *          - -EOVERFLOW: payload_length is insufficient for the message
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'. The payload must be at least
 *         PLDM_PLATFORM_SET_NUMERIC_EFFECTER_ENABLE_REQ_BYTES in size.
 */
int encode_pldm_platform_set_numeric_effecter_enable_req(
	uint8_t instance_id,
	const struct pldm_platform_set_numeric_effecter_enable_req *req,
	struct pldm_msg *msg, size_t *payload_length);

/** @brief Decode a PLDM request message for SetNumericEffecterEnable
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] req - Decoded request parameters
 *  @return 0 on success, negative errno value on failure:
 *          - -EINVAL: msg or req is NULL
 *          - -EPROTO: effecter_operational_state has an unsupported value
 *          - -EOVERFLOW: payload_length is too small
 *          - -EBADMSG: payload_length is too large
 */
int decode_pldm_platform_set_numeric_effecter_enable_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_platform_set_numeric_effecter_enable_req *req);

/** @brief Create a PLDM response message for SetNumericEffecterEnable
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[out] msg - Message will be written to this
 *  @param[in,out] payload_length - Length of the message payload buffer
 *  @return 0 on success, negative errno value on failure:
 *          - -EINVAL: msg is NULL
 *          - -EOVERFLOW: payload_length is insufficient for the message
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'. The payload must be at least
 *         PLDM_PLATFORM_SET_NUMERIC_EFFECTER_ENABLE_RESP_BYTES in size.
 */
int encode_pldm_platform_set_numeric_effecter_enable_resp(
	uint8_t instance_id, uint8_t completion_code, struct pldm_msg *msg,
	size_t *payload_length);

/** @brief Decode a PLDM response message for SetNumericEffecterEnable
 *
 *  @param[in] msg - Response message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] completion_code - Pointer to response msg's PLDM completion code
 *  @return 0 on success, negative errno value on failure:
 *          - -EINVAL: msg or completion_code is NULL
 *          - -EOVERFLOW: payload_length is too small
 *          - -EBADMSG: payload_length is too large
 */
int decode_pldm_platform_set_numeric_effecter_enable_resp(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *completion_code);

/* SetNumericEffecterValue */

/** @brief Decode SetNumericEffecterValue request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] effecter_id - used to identify and access the effecter
 *  @param[out] effecter_data_size - The bit width and format of the setting
 * 				value for the effecter.
 * 				value:{uint8,sint8,uint16,sint16,uint32,sint32}
 *  @param[out] effecter_value - The setting value of numeric effecter being
 * 				requested.
 *  @return pldm_completion_codes
 */
int decode_set_numeric_effecter_value_req(const struct pldm_msg *msg,
					  size_t payload_length,
					  uint16_t *effecter_id,
					  uint8_t *effecter_data_size,
					  uint8_t effecter_value[4]);

/** @brief Create a PLDM response message for SetNumericEffecterValue
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of request message payload
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.body.payload'
 */
int encode_set_numeric_effecter_value_resp(uint8_t instance_id,
					   uint8_t completion_code,
					   struct pldm_msg *msg,
					   size_t payload_length);

/* SetStateEffecterStates */

/** @brief Create a PLDM response message for SetStateEffecterStates
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.body.payload'
 */

int encode_set_state_effecter_states_resp(uint8_t instance_id,
					  uint8_t completion_code,
					  struct pldm_msg *msg);

/** @brief Decode SetStateEffecterStates request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] effecter_id - used to identify and access the effecter
 *  @param[out] comp_effecter_count - number of individual sets of effecter
 *         information. Up to eight sets of state effecter info can be accessed
 *         for a given effecter.
 *  @param[out] field - each unit is an instance of the stateFileld structure
 *         that is used to set the requested state for a particular effecter
 *         within the state effecter. This field holds the starting address of
 *         the stateField values. The user is responsible to allocate the
 *         memory prior to calling this command. Since the state field count is
 *         not known in advance, the user should allocate the maximum size
 *         always, which is 8 in number.
 *  @return pldm_completion_codes
 */

int decode_set_state_effecter_states_req(const struct pldm_msg *msg,
					 size_t payload_length,
					 uint16_t *effecter_id,
					 uint8_t *comp_effecter_count,
					 set_effecter_state_field *field);

/* GetPDR */

/** @brief Create a PLDM response message for GetPDR
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[in] next_record_hndl - The recordHandle for the PDR that is next in
 *        the PDR Repository
 *  @param[in] next_data_transfer_hndl - A handle that identifies the next
 *        portion of the PDR data to be transferred, if any
 *  @param[in] transfer_flag - Indicates the portion of PDR data being
 *        transferred
 *  @param[in] resp_cnt - The number of recordData bytes returned in this
 *        response
 *  @param[in] record_data - PDR data bytes of length resp_cnt
 *  @param[in] transfer_crc - A CRC-8 for the overall PDR. This is present only
 *        in the last part of a PDR being transferred
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_pdr_resp(uint8_t instance_id, uint8_t completion_code,
			uint32_t next_record_hndl,
			uint32_t next_data_transfer_hndl, uint8_t transfer_flag,
			uint16_t resp_cnt, const uint8_t *record_data,
			uint8_t transfer_crc, struct pldm_msg *msg);

/** @brief Decode GetPDR request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] record_hndl - The recordHandle value for the PDR to be retrieved
 *  @param[out] data_transfer_hndl - Handle used to identify a particular
 *         multipart PDR data transfer operation
 *  @param[out] transfer_op_flag - Flag to indicate the first or subsequent
 *         portion of transfer
 *  @param[out] request_cnt - The maximum number of record bytes requested
 *  @param[out] record_chg_num - Used to determine whether the PDR has changed
 *        while PDR transfer is going on
 *  @return pldm_completion_codes
 */

int decode_get_pdr_req(const struct pldm_msg *msg, size_t payload_length,
		       uint32_t *record_hndl, uint32_t *data_transfer_hndl,
		       uint8_t *transfer_op_flag, uint16_t *request_cnt,
		       uint16_t *record_chg_num);

/* GetStateSensorReadings */

/** @brief Decode GetStateSensorReadings request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] sensor_id - used to identify and access the simple or composite
 *         sensor
 *  @param[out] sensor_rearm - Each bit location in this field corresponds to a
 *         particular sensor within the state sensor, where bit [0] corresponds
 *         to the first state sensor (sensor offset 0) and bit [7] corresponds
 *         to the eighth sensor (sensor offset 7), sequentially.
 *  @param[out] reserved - value: 0x00
 *  @return pldm_completion_codes
 */

int decode_get_state_sensor_readings_req(const struct pldm_msg *msg,
					 size_t payload_length,
					 uint16_t *sensor_id,
					 bitfield8_t *sensor_rearm,
					 uint8_t *reserved);

/** @brief Encode GetStateSensorReadings response data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[out] comp_sensor_count - The number of individual sets of sensor
 *         information that this command accesses
 *  @param[out] field - Each stateField is an instance of a stateField structure
 *         that is used to return the present operational state setting and the
 *         present state and event state for a particular set of sensor
 *         information contained within the state sensor
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 */

int encode_get_state_sensor_readings_resp(uint8_t instance_id,
					  uint8_t completion_code,
					  uint8_t comp_sensor_count,
					  get_sensor_state_field *field,
					  struct pldm_msg *msg);

/* GetNumericEffecterValue */

/** @brief Decode GetNumericEffecterValue request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] effecter_id - used to identify and access the effecter
 *  @return pldm_completion_codes
 */
int decode_get_numeric_effecter_value_req(const struct pldm_msg *msg,
					  size_t payload_length,
					  uint16_t *effecter_id);

/** @brief Create a PLDM response message for GetNumericEffecterValue
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[in] effecter_data_size - The bit width and format of the setting
 *             value for the effecter.
 * 	       value:{uint8,sint8,uint16,sint16,uint32,sint32}
 *  @param[in] effecter_oper_state - The state of the effecter itself
 *  @param[in] pending_value - The pending numeric value setting of the
 *             effecter. The effecterDataSize field indicates the number of
 *             bits used for this field
 *  @param[in] present_value - The present numeric value setting of the
 *             effecter. The effecterDataSize indicates the number of bits
 *             used for this field
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of request message payload
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_numeric_effecter_value_resp(
	uint8_t instance_id, uint8_t completion_code,
	uint8_t effecter_data_size, uint8_t effecter_oper_state,
	const uint8_t *pending_value, const uint8_t *present_value,
	struct pldm_msg *msg, size_t payload_length);

/* GetSensorReading */

/** @brief Decode GetSensorReading request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] sensor_id - A handle that is used to identify and access
 *         the sensor
 *  @param[out] rearm_event_state - true =  manually re-arm EventState after
 *         responding to this request, false = no manual re-arm
 *  @return pldm_completion_codes
 */

int decode_get_sensor_reading_req(const struct pldm_msg *msg,
				  size_t payload_length, uint16_t *sensor_id,
				  bool8_t *rearm_event_state);

/** @brief Encode GetSensorReading response data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[out] sensor_data_size - The bit width and format of reading and
 *         threshold values
 *  @param[out] sensor_operational_state - The state of the sensor itself
 *  @param[out] sensor_event_message_enable - value: { noEventGeneration,
 *         eventsDisabled, eventsEnabled, opEventsOnlyEnabled,
 *         stateEventsOnlyEnabled }
 *  @param[out] present_state - The most recently assessed state value monitored
 *         by the sensor
 *  @param[out] previous_state - The state that the presentState was entered
 *         from
 *  @param[out] event_state - Indicates which threshold crossing assertion
 *         events have been detected
 *  @param[out] present_reading - The present value indicated by the sensor
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of request message payload
 *  @return pldm_completion_codes
 */

int encode_get_sensor_reading_resp(uint8_t instance_id, uint8_t completion_code,
				   uint8_t sensor_data_size,
				   uint8_t sensor_operational_state,
				   uint8_t sensor_event_message_enable,
				   uint8_t present_state,
				   uint8_t previous_state, uint8_t event_state,
				   const uint8_t *present_reading,
				   struct pldm_msg *msg, size_t payload_length);

/* Requester */

/*GetPDRRepositoryInfo*/

/** @brief Encode GetPDRRepositoryInfo request data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[out] msg - Message will be written to this
  * @param[in] payload_length - length of request message payload
 *  @return 0 on success
 *         -EINVAL if the input parameters' memory are not allocated,
 *         or message type or instance in request header is invalid
 *         -ENOMSG if the PLDM type in the request header is invalid
 *         -EOVERFLOW if the input message length is invalid
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_pdr_repository_info_req(uint8_t instance_id,
				       struct pldm_msg *msg,
				       size_t payload_length);

/** @brief Encode GetPDRRepositoryInfo response data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[in] repository_state - PLDM repository state
 *  @param[in] update_time - When the standard PDR repository data was
 *                           originally created
 *  @param[in] oem_update_time - when OEM PDRs in the PDR Repository were
 *                               originally created
 *  @param[in] record_count - Total number of PDRs in this repository
 *  @param[in] repository_size - Size of the PDR Repository in bytes
 *  @param[in] largest_record_size - Size of the largest record in the PDR
 * Repository in bytes
 *  @param[in] data_transfer_handle_timeout - Data transmission timeout
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 */
int encode_get_pdr_repository_info_resp(
	uint8_t instance_id, uint8_t completion_code, uint8_t repository_state,
	const uint8_t *update_time, const uint8_t *oem_update_time,
	uint32_t record_count, uint32_t repository_size,
	uint32_t largest_record_size, uint8_t data_transfer_handle_timeout,
	struct pldm_msg *msg);

/** @brief Decode GetPDRRepositoryInfo response data
 *
 *  @param[in] msg - Response message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @param[out] repository_state - PLDM repository state
 *  @param[out] update_time - When the standard PDR repository data was
 *                           originally created
 *  @param[out] oem_update_time - when OEM PDRs in the PDR Repository were
 *                               originally created
 *  @param[out] record_count - Total number of PDRs in this repository
 *  @param[out] repository_size - Size of the PDR Repository in bytes
 *  @param[out] largest_record_size - Size of the largest record in the PDR
 * Repository in bytes
 *  @param[out] data_transfer_handle_timeout - Data transmission timeout
 *  @return pldm_completion_codes
 */
int decode_get_pdr_repository_info_resp(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *completion_code, uint8_t *repository_state,
	uint8_t *update_time, uint8_t *oem_update_time, uint32_t *record_count,
	uint32_t *repository_size, uint32_t *largest_record_size,
	uint8_t *data_transfer_handle_timeout);

/** @brief Decode GetPDRRepositoryInfo response data
 *
 *  @param[in] msg - Response message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] resp - The response structure to populate with the extracted message data. Output member values are host-endian.
 *
 *  @return 0 on success, a negative errno value on failure.
 */
int decode_get_pdr_repository_info_resp_safe(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_pdr_repository_info_resp *resp);

/* GetPDR */

/** @brief Create a PLDM request message for GetPDR
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] record_hndl - The recordHandle value for the PDR to be retrieved
 *  @param[in] data_transfer_hndl - Handle used to identify a particular
 *         multipart PDR data transfer operation
 *  @param[in] transfer_op_flag - Flag to indicate the first or subsequent
 *         portion of transfer
 *  @param[in] request_cnt - The maximum number of record bytes requested
 *  @param[in] record_chg_num - Used to determine whether the PDR has changed
 *        while PDR transfer is going on
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of request message payload
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_pdr_req(uint8_t instance_id, uint32_t record_hndl,
		       uint32_t data_transfer_hndl, uint8_t transfer_op_flag,
		       uint16_t request_cnt, uint16_t record_chg_num,
		       struct pldm_msg *msg, size_t payload_length);

/** @brief Decode GetPDR response data
 *
 *  Note:
 *  * If the return value is not PLDM_SUCCESS, it represents a
 * transport layer error.
 *  * If the completion_code value is not PLDM_SUCCESS, it represents a
 * protocol layer error and all the out-parameters are invalid.
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] completion_code - PLDM completion code
 *  @param[out] next_record_hndl - The recordHandle for the PDR that is next in
 *        the PDR Repository
 *  @param[out] next_data_transfer_hndl - A handle that identifies the next
 *        portion of the PDR data to be transferred, if any
 *  @param[out] transfer_flag - Indicates the portion of PDR data being
 *        transferred
 *  @param[out] resp_cnt - The number of recordData bytes returned in this
 *        response
 *  @param[out] record_data - PDR data bytes of length resp_cnt, or NULL to
 *        skip the copy and place the actual length in resp_cnt.
 *  @param[in] record_data_length - Length of record_data
 *  @param[out] transfer_crc - A CRC-8 for the overall PDR. This is present only
 *        in the last part of a PDR being transferred
 *  @return pldm_completion_codes
 */
int decode_get_pdr_resp(const struct pldm_msg *msg, size_t payload_length,
			uint8_t *completion_code, uint32_t *next_record_hndl,
			uint32_t *next_data_transfer_hndl,
			uint8_t *transfer_flag, uint16_t *resp_cnt,
			uint8_t *record_data, size_t record_data_length,
			uint8_t *transfer_crc);

/** @brief Decode GetPDR response data
 *
 *  Note:
 *  * If the return value is not PLDM_SUCCESS, it represents a
 * transport layer error.
 *  * If the completion_code value is not PLDM_SUCCESS, it represents a
 * protocol layer error and all the out-parameters are invalid.
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] resp - The response structure into which the message will be unpacked
 *  @param[in] resp_len - The size of the resp object in memory
 *  @param[out] transfer_crc - A CRC-8 for the overall PDR. This is present only
 *        in the last part of a PDR being transferred
 *  @return 0 on success, otherwise, a negative errno value on failure
 */
int decode_get_pdr_resp_safe(const struct pldm_msg *msg, size_t payload_length,
			     struct pldm_get_pdr_resp *resp, size_t resp_len,
			     uint8_t *transfer_crc);

/* SetStateEffecterStates */

/** @brief Create a PLDM request message for SetStateEffecterStates
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] effecter_id - used to identify and access the effecter
 *  @param[in] comp_effecter_count - number of individual sets of effecter
 *         information. Up to eight sets of state effecter info can be accessed
 *         for a given effecter.
 *  @param[in] field - each unit is an instance of the stateField structure
 *         that is used to set the requested state for a particular effecter
 *         within the state effecter. This field holds the starting address of
 *         the stateField values. The user is responsible to allocate the
 *         memory prior to calling this command. The user has to allocate the
 *         field parameter as sizeof(set_effecter_state_field) *
 *         comp_effecter_count
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */

int encode_set_state_effecter_states_req(uint8_t instance_id,
					 uint16_t effecter_id,
					 uint8_t comp_effecter_count,
					 set_effecter_state_field *field,
					 struct pldm_msg *msg);

/** @brief Decode SetStateEffecterStates response data
 *
 *  Note:
 *  * If the return value is not PLDM_SUCCESS, it represents a
 * transport layer error.
 *  * If the completion_code value is not PLDM_SUCCESS, it represents a
 * protocol layer error and all the out-parameters are invalid.
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @return pldm_completion_codes
 */
int decode_set_state_effecter_states_resp(const struct pldm_msg *msg,
					  size_t payload_length,
					  uint8_t *completion_code);

/* SetNumericEffecterValue */

/** @brief Create a PLDM request message for SetNumericEffecterValue
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] effecter_id - used to identify and access the effecter
 *  @param[in] effecter_data_size - The bit width and format of the setting
 * 				value for the effecter.
 * 				value:{uint8,sint8,uint16,sint16,uint32,sint32}
 *  @param[in] effecter_value - The setting value of numeric effecter being
 * 				requested.
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_set_numeric_effecter_value_req(uint8_t instance_id,
					  uint16_t effecter_id,
					  uint8_t effecter_data_size,
					  const uint8_t *effecter_value,
					  struct pldm_msg *msg,
					  size_t payload_length);

/** @brief Decode SetNumericEffecterValue response data
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @return pldm_completion_codes
 */
int decode_set_numeric_effecter_value_resp(const struct pldm_msg *msg,
					   size_t payload_length,
					   uint8_t *completion_code);

/** @brief Create a PLDM request message for GetStateSensorReadings
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] sensor_id - used to identify and access the simple or composite
 *         sensor
 *  @param[in] sensor_rearm - Each bit location in this field corresponds to a
 *         particular sensor within the state sensor, where bit [0] corresponds
 *         to the first state sensor (sensor offset 0) and bit [7] corresponds
 *         to the eighth sensor (sensor offset 7), sequentially
 *  @param[in] reserved - value: 0x00
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_state_sensor_readings_req(uint8_t instance_id,
					 uint16_t sensor_id,
					 bitfield8_t sensor_rearm,
					 uint8_t reserved,
					 struct pldm_msg *msg);

/** @brief Decode GetStateSensorReadings response data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @param[in,out] comp_sensor_count - The number of individual sets of sensor
 *         information that this command accesses
 *  @param[out] field - Each stateField is an instance of a stateField structure
 *         that is used to return the present operational state setting and the
 *         present state and event state for a particular set of sensor
 *         information contained within the state sensor
 *  @return pldm_completion_codes
 */

int decode_get_state_sensor_readings_resp(const struct pldm_msg *msg,
					  size_t payload_length,
					  uint8_t *completion_code,
					  uint8_t *comp_sensor_count,
					  get_sensor_state_field *field);

/* GetStateEffecterStates */

/** @brief Decode GetStateEffecterStates request data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] effecter_id - used to identify and access the effecter
 *  @return pldm_completion_codes
 */
int decode_get_state_effecter_states_req(const struct pldm_msg *msg,
					 size_t payload_length,
					 uint16_t *effecter_id);

/** @brief Create a PLDM request message for GetStateEffecterStates
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] effecter_id - used to identify and access the effecter
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of request message payload
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_state_effecter_states_req(uint8_t instance_id,
					 uint16_t effecter_id,
					 struct pldm_msg *msg,
					 size_t payload_length);

/** @brief Decode GetStateEffecterStates response data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] resp - Consists of PLDM completion code, the number
*          of individual sets of effecters information that this command
*          accesses and an instance of a stateField structure that is
*          used to return the present operational state setting and
*          the present state and event state for a particular set of effecter
*          information contained within the state effecter
 *  @return pldm_completion_codes
 */
int decode_get_state_effecter_states_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_get_state_effecter_states_resp *resp);

/** @brief Encode GetStateEffecterStates response data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] resp - Consists of PLDM completion code, the number
*          of individual sets of effecters information that this command
*          accesses and an instance of a stateField structure that is
*          used to return the present operational state setting and
*          the present state and event state for a particular set of effecter
*          information contained within the state effecter
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of response message payload
 *  @return pldm_completion_codes
 */
int encode_get_state_effecter_states_resp(
	uint8_t instance_id, struct pldm_get_state_effecter_states_resp *resp,
	struct pldm_msg *msg, size_t payload_length);

/* PlatformEventMessage */

/** @brief Decode PlatformEventMessage request data
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] format_version - Version of the event format
 *  @param[out] tid - Terminus ID for the terminus that originated the event
 * message
 *  @param[out] event_class - The class of event being sent
 *  @param[out] event_data_offset - Offset where the event data should be read
 * from pldm msg
 *  @return pldm_completion_codes
 */
int decode_platform_event_message_req(const struct pldm_msg *msg,
				      size_t payload_length,
				      uint8_t *format_version, uint8_t *tid,
				      uint8_t *event_class,
				      size_t *event_data_offset);

/** @brief Decode PollForEventMessage request data
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] format_version - Version of the event format
 *  @param[out] transfer_operation_flag - The transfer operation flag
 *  @param[out] data_transfer_handle - The data transfer handle
 *  @param[out] event_id_to_acknowledge - The class of event being sent
 *  from pldm msg
 *  @return pldm_completion_codes
 */
int decode_poll_for_platform_event_message_req(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *format_version, uint8_t *transfer_operation_flag,
	uint32_t *data_transfer_handle, uint16_t *event_id_to_acknowledge);

/** @brief Encode PlatformEventMessage response data
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[in] platform_event_status - Response status of the event message
 * command
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_platform_event_message_resp(uint8_t instance_id,
				       uint8_t completion_code,
				       uint8_t platform_event_status,
				       struct pldm_msg *msg);

/** @brief Encode PollForPlatformEventMessage response data
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[in] tid - Terminus ID
 *  @param[in] event_id - The event id
 *  @param[in] next_data_transfer_handle - The next data transfer handle
 *  @param[in] transfer_flag - The transfer flag
 *  @param[in] event_class - The event class
 *  @param[in] event_data_size - The event data size
 *  @param[in] event_data - The event data
 *  @param[in] checksum - The checksum
 *  @param[out] msg - Message will be written to this
 *  @param[in] payload_length - Length of Response message payload
 *  @return pldm_completion_codes
 *  @note Caller is responsible for memory alloc and dealloc of param
 *  'msg.payload'
 */
int encode_poll_for_platform_event_message_resp(
	uint8_t instance_id, uint8_t completion_code, uint8_t tid,
	uint16_t event_id, uint32_t next_data_transfer_handle,
	uint8_t transfer_flag, uint8_t event_class, uint32_t event_data_size,
	uint8_t *event_data, uint32_t checksum, struct pldm_msg *msg,
	size_t payload_length);

/** @brief Encode PlatformEventMessage request data
 * @param[in] instance_id - Message's instance id
 * @param[in] format_version - Version of the event format
 * @param[in] tid - Terminus ID for the terminus that originated the event
 * message
 * @param[in] event_class - The class of event being sent
 * @param[in] event_data - the event data should be read from pldm msg
 * @param[in] event_data_length - Length of the event data
 * @param[out] msg - Request message
 * @return pldm_completion_codes
 * @note Caller is responsible for memory alloc and dealloc of param
 * 'msg.payload'
 */
int encode_platform_event_message_req(
	uint8_t instance_id, uint8_t format_version, uint8_t tid,
	uint8_t event_class, const uint8_t *event_data,
	size_t event_data_length, struct pldm_msg *msg, size_t payload_length);

/** @brief Encode PollForPlatformEventMessage request data
 *  @param[in] instance_id - Message's instance id
 *  @param[in] format_version - Version of the event format
 *  @param[in] transfer_operation_flag - Transfer operation
 *  @param[in] data_transfer_handle - The data transfer handle
 *  @param[in] event_id_to_acknowledge - the event data to acknowleadge
 *  @param[out] msg - Request message
 *  @return pldm_completion_codes
 *  @note Caller is responsible for memory alloc and dealloc of param
 *  'msg.payload'
 */
int encode_poll_for_platform_event_message_req(uint8_t instance_id,
					       uint8_t format_version,
					       uint8_t transfer_operation_flag,
					       uint32_t data_transfer_handle,
					       uint16_t event_id_to_acknowledge,
					       struct pldm_msg *msg,
					       size_t payload_length);

/** @brief Decode PollForPlatformEventMessage response data
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of Response message payload
 *  @param[out] completion_code - the completion code
 *  @param[out] tid - the tid
 *  @param[out] event_id - The event id
 *  @param[out] next_data_transfer_handle - The next data transfer handle
 *  @param[out] transfer_flag - The transfer flag
 *  @param[out] event_class - The event class
 *  @param[out] event_data_size - The event data size
 *  @param[out] event_data - The event data. The event_data pointer points into
 *  msg.payload and therefore has the same lifetime as msg.payload.
 *  @param[out] event_data_integrity_checksum - The checksum
 *  command
 *  @return pldm_completion_codes
 *  @note Caller is responsible for memory alloc and dealloc of param
 *  'msg.payload'
 */
int decode_poll_for_platform_event_message_resp(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *completion_code, uint8_t *tid, uint16_t *event_id,
	uint32_t *next_data_transfer_handle, uint8_t *transfer_flag,
	uint8_t *event_class, uint32_t *event_data_size, void **event_data,
	uint32_t *event_data_integrity_checksum);

/** @brief Decode PlatformEventMessage response data
 * @param[in] msg - Request message
 * @param[in] payload_length - Length of Response message payload
 * @param[out] completion_code - PLDM completion code
 * @param[out] platform_event_status - Response status of the event message
 * command
 * @return pldm_completion_codes
 */
int decode_platform_event_message_resp(const struct pldm_msg *msg,
				       size_t payload_length,
				       uint8_t *completion_code,
				       uint8_t *platform_event_status);

/** @brief Decode EventMessageBufferSize response data
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of Response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @return pldm_completion_codes
 */
int decode_event_message_buffer_size_resp(const struct pldm_msg *msg,
					  size_t payload_length,
					  uint8_t *completion_code,
					  uint16_t *terminus_max_buffer_size);

/** @brief Encode EventMessageBufferSize request data
 *  @param[in] instance_id - Message's instance id
 *  @param[in] event_receiver_max_buffer_size - Max buffer size
 *  @param[out] msg - Request message
 *  @return pldm_completion_codes
 *  @note Caller is responsible for memory alloc and dealloc of param
 *  'msg.payload'
 */
int encode_event_message_buffer_size_req(uint8_t instance_id,
					 uint16_t event_receiver_max_buffer_size,
					 struct pldm_msg *msg);

/** @brief Encode EventMessageSupported request data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] format_version - Version of the event format
 *  @param[out] msg - Request message
 *
 *  @return pldm_completion_codes
 *  @note Caller is responsible for memory alloc and dealloc of param
 *  'msg.payload'
 */
int encode_event_message_supported_req(uint8_t instance_id,
				       uint8_t format_version,
				       struct pldm_msg *msg);

/** @brief Decode EventMessageSupported response data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of Response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @param[out] synchrony_config - the synchrony configuration
 *  @param[out] synchrony_config_support - the synchrony configuration support
 *  @param[out] number_event_class_returned - PLDM completion code
 *  @param[out] event_class - the event classes
 *  @param[in] event_class_count - the event class count
 *
 *  @return pldm_completion_codes
 */
int decode_event_message_supported_resp(const struct pldm_msg *msg,
					size_t payload_length,
					uint8_t *completion_code,
					uint8_t *synchrony_config,
					bitfield8_t *synchrony_config_support,
					uint8_t *number_event_class_returned,
					uint8_t *event_class,
					uint8_t event_class_count);

/** @brief Decode sensorEventData response data
 *
 *  @param[in] event_data - event data from the response message
 *  @param[in] event_data_length - length of the event data
 *  @param[out] sensor_id -  sensorID value of the sensor
 *  @param[out] sensor_event_class_type - Type of sensor event class
 *  @param[out] event_class_data_offset - Offset where the event class data
 * should be read from event data
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'event_data'
 */
int decode_sensor_event_data(const uint8_t *event_data,
			     size_t event_data_length, uint16_t *sensor_id,
			     uint8_t *sensor_event_class_type,
			     size_t *event_class_data_offset);

/** @brief Decode sensorOpState response data
 *
 *  @param[in] sensor_data - sensor_data for sensorEventClass = sensorOpState
 *  @param[in] sensor_data_length - Length of sensor_data
 *  @param[out] present_op_state - The sensorOperationalState value from the
 * state change that triggered the event message
 *  @param[out] previous_op_state - The sensorOperationalState value for the
 * state from which the present state was entered
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'sensor_data'
 */
int decode_sensor_op_data(const uint8_t *sensor_data, size_t sensor_data_length,
			  uint8_t *present_op_state,
			  uint8_t *previous_op_state);

/** @brief Decode stateSensorState response data
 *
 *  @param[in] sensor_data - sensor_data for sensorEventClass = stateSensorState
 *  @param[in] sensor_data_length - Length of sensor_data
 *  @param[out] sensor_offset - Identifies which state sensor within a composite
 * state sensor the event is being returned for
 *  @param[out] event_state - The event state value from the state change that
 * triggered the event message
 *  @param[out] previous_event_state - The event state value for the state from
 * which the present event state was entered
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'sensor_data'
 */
int decode_state_sensor_data(const uint8_t *sensor_data,
			     size_t sensor_data_length, uint8_t *sensor_offset,
			     uint8_t *event_state,
			     uint8_t *previous_event_state);

/** @brief Decode numericSensorState response data
 *
 *  @param[in] sensor_data - sensor_data for sensorEventClass =
 * numericSensorState
 *  @param[in] sensor_data_length - Length of sensor_data
 *  @param[out] event_state - The eventState value from the state change that
 * triggered the event message
 *  @param[out] previous_event_state - The eventState value for the state from
 * which the present state was entered
 *  @param[out] sensor_data_size - The bit width and format of reading and
 * threshold values that the sensor returns
 *  @param[out] present_reading - The present value indicated by the sensor
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'sensor_data'
 */
int decode_numeric_sensor_data(const uint8_t *sensor_data,
			       size_t sensor_data_length, uint8_t *event_state,
			       uint8_t *previous_event_state,
			       uint8_t *sensor_data_size,
			       uint32_t *present_reading);

/** @brief Decode Numeric Sensor Pdr data
 *
 *  @param[in] pdr_data - pdr data for numeric sensor
 *  @param[in] pdr_data_length - Length of pdr data
 *  @param[out] pdr_value - unpacked numeric sensor PDR struct
 */
int decode_numeric_sensor_pdr_data(
	const void *pdr_data, size_t pdr_data_length,
	struct pldm_numeric_sensor_value_pdr *pdr_value);

/** @brief Decode State Sensor PDR data
 *
 *  Decodes the fixed portion of a State Sensor PDR as defined in
 *  `Table 81 - State Sensor PDR` of DSP0248 v1.3.0, up to and including
 *  compositeSensorCount, into @ref pldm_platform_state_sensor_pdr. The
 *  variable-length possible_states[] array that follows compositeSensorCount
 *  is not decoded here; iterate it from @p pdr_data once compositeSensorCount
 *  is known.
 *
 *  @param[in] pdr_data - pdr data for state sensor
 *  @param[in] pdr_data_length - Length of pdr data
 *  @param[out] pdr_value - unpacked state sensor PDR struct (fixed fields)
 *  @return 0 on success, otherwise a negative errno value:
 *          -EINVAL - @p pdr_data or @p pdr_value is NULL
 *          -EOVERFLOW - @p pdr_data_length is shorter than the fixed portion,
 *                       or hdr.length does not cover the fixed fields
 *                       or exceeds the available data after the header
 */
int decode_pldm_platform_state_sensor_pdr(
	const void *pdr_data, size_t pdr_data_length,
	struct pldm_platform_state_sensor_pdr *pdr_value);

/** @brief Encode State Sensor PDR data
 *
 *  Encodes the fixed portion of a State Sensor PDR as defined in
 *  `Table 81 - State Sensor PDR` of DSP0248 v1.3.0, up to and including
 *  compositeSensorCount, from @ref pldm_platform_state_sensor_pdr. The
 *  variable-length possible_states[] array that follows compositeSensorCount
 *  is not encoded here; append one entry per composite sensor with
 *  encode_pldm_platform_state_sensor_possible_states(), starting at @p data
 *  advanced by the returned @p data_len.
 *
 *  hdr.length is encoded as supplied. Since the per-entry possibleStatesSize
 *  values are not visible here, it is range checked against the smallest and
 *  largest encoding of compositeSensorCount entries rather than matched
 *  exactly.
 *
 *  @param[in] pdr - unpacked state sensor PDR struct (fixed fields)
 *  @param[out] data - buffer to receive the encoded PDR data
 *  @param[in,out] data_len - on entry the length of @p data, on success the
 *                            number of bytes written
 *  @return 0 on success, otherwise a negative errno value:
 *          -EINVAL - @p pdr, @p data or @p data_len is NULL, pdr->hdr.length
 *                    is out of range, or pdr->composite_sensor_count is
 *                    outside 1..PLDM_PLATFORM_STATE_SENSOR_MAX_COMPOSITE_COUNT
 *          -EOVERFLOW - @p data is shorter than the fixed portion
 */
int encode_pldm_platform_state_sensor_pdr(
	const struct pldm_platform_state_sensor_pdr *pdr, void *data,
	size_t *data_len);

/**
 * @brief Encode one possible_states entry of a State Sensor PDR
 *
 * Encodes stateSetID, possibleStatesSize and the possibleStates bitfield of
 * one composite sensor entry of `Table 81 - State Sensor PDR` of DSP0248
 * v1.3.0. Call once per composite sensor, appending each entry after the
 * fixed portion written by encode_pldm_platform_state_sensor_pdr().
 *
 * @param[in]     states          - Fixed fields of the entry.
 * @param[in]     possible_states - The possibleStates bitfield. Its length
 *                                  must equal states->possible_states_size.
 * @param[out]    data            - Buffer to receive the encoded entry.
 * @param[in,out] data_len        - On entry the length of @p data, on success
 *                                  the number of bytes written.
 *
 * @retval  0          - Success.
 * @retval -EINVAL     - Invalid input pointers, states->possible_states_size
 *                       is zero, or possible_states->length does not equal
 *                       states->possible_states_size.
 * @retval -EOVERFLOW  - Buffer too small for entry.
 */
int encode_pldm_platform_state_sensor_possible_states(
	const struct pldm_platform_state_sensor_possible_states *states,
	const struct variable_field *possible_states, void *data,
	size_t *data_len);

/* GetNumericEffecterValue */

/** @brief Create a PLDM request message for GetNumericEffecterValue
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] effecter_id - used to identify and access the effecter
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'msg.payload'
 */
int encode_get_numeric_effecter_value_req(uint8_t instance_id,
					  uint16_t effecter_id,
					  struct pldm_msg *msg);

/** @brief Create a PLDM response message for GetNumericEffecterValue
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of request message payload
 *  @param[out] completion_code - PLDM completion code
 *  @param[out] effecter_data_size - The bit width and format of the setting
 *		value for the effecter.
 *		value:{uint8,sint8,uint16,sint16,uint32,sint32}
 *  @param[out] effecter_oper_state - The state of the effecter itself
 *  @param[out] pending_value - The pending numeric value setting of the
 *              effecter. The effecterDataSize field indicates the number of
 *              bits used for this field
 *  @param[out] present_value - The present numeric value setting of the
 *              effecter. The effecterDataSize indicates the number of bits
 *              used for this field
 *  @return pldm_completion_codes
 */
int decode_get_numeric_effecter_value_resp(const struct pldm_msg *msg,
					   size_t payload_length,
					   uint8_t *completion_code,
					   uint8_t *effecter_data_size,
					   uint8_t *effecter_oper_state,
					   uint8_t *pending_value,
					   uint8_t *present_value);

/** @brief Decode pldmPDRRepositoryChgEvent response data
 *
 *  @param[in] event_data - eventData for pldmPDRRepositoryChgEvent
 *  @param[in] event_data_size - Length of event_data
 *  @param[out] event_data_format - This field indicates if the changedRecords
 * are of PDR Types or PDR Record Handles
 *  @param[out] number_of_change_records - The number of changeRecords following
 * this field
 *  @param[out] change_record_data_offset - Identifies where changeRecord data
 * is located within event_data
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'event_data'
 */
int decode_pldm_pdr_repository_chg_event_data(
	const uint8_t *event_data, size_t event_data_size,
	uint8_t *event_data_format, uint8_t *number_of_change_records,
	size_t *change_record_data_offset);

/** @brief Decode pldmMessagePollEvent event data type
 *
 *  @param[in] event_data - event data from the response message
 *  @param[in] event_data_length - length of the event data
 *  @param[out] poll_event - the decoded pldm_message_poll_event struct
 *  @return error code
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'event_data'
 */
int decode_pldm_message_poll_event_data(
	const void *event_data, size_t event_data_length,
	struct pldm_message_poll_event *poll_event);

/** @brief Encode pldmMessagePollEvent event data type
 *
 *  @param[in] poll_event - the encoded pldm_message_poll_event struct
 *  @param[out] event_data - event data to the response message
 *  @param[in] event_data_length - length of the event data
 *  @return error code
 *  @note The caller is responsible for allocating and deallocating the
 *        event_data
 */
int encode_pldm_message_poll_event_data(
	const struct pldm_message_poll_event *poll_event, void *event_data,
	size_t event_data_length);

/** @brief Encode PLDM PDR Repository Change eventData
 *  @param[in] event_data_format - Format of this event data (e.g.
 * FORMAT_IS_PDR_HANDLES)
 *  @param[in] number_of_change_records - Number of changeRecords in this
 * eventData
 *  @param[in] event_data_operations - Array of eventDataOperations
 *      (e.g. RECORDS_ADDED) for each changeRecord in this eventData. This array
 * should contain number_of_change_records elements.
 *  @param[in] numbers_of_change_entries - Array of numbers of changeEntrys
 *      for each changeRecord in this eventData. This array should contain
 *      number_of_change_records elements.
 *  @param[in] change_entries - 2-dimensional array of arrays of changeEntrys,
 *      one array per changeRecord in this eventData. The toplevel array should
 *      contain number_of_change_records elements. Each subarray [i] should
 *      contain numbers_of_change_entries[i] elements.
 *  @param[in] event_data - The eventData will be encoded into this. This entire
 *      structure must be max_change_records_size long. It must be large enough
 *      to accommodate the data to be encoded. The caller is responsible for
 *      allocating and deallocating it, including the variable-size
 *      'event_data.change_records' field. If this parameter is NULL,
 *      PLDM_SUCCESS will be returned and actual_change_records_size will be set
 *      to reflect the required size of the structure.
 *  @param[out] actual_change_records_size - The actual number of meaningful
 *      encoded bytes in event_data. The caller can over-allocate memory and use
 *      this output to determine the real size of the structure.
 *  @param[in] max_change_records_size - The size of event_data in bytes. If the
 *      encoded message would be larger than this value, an error is returned.
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 * 'event_data.change_records'
 */
int encode_pldm_pdr_repository_chg_event_data(
	uint8_t event_data_format, uint8_t number_of_change_records,
	const uint8_t *event_data_operations,
	const uint8_t *numbers_of_change_entries,
	const uint32_t *const *change_entries,
	struct pldm_pdr_repository_chg_event_data *event_data,
	size_t *actual_change_records_size, size_t max_change_records_size);

/** @brief Encode event data for a PLDM Sensor Event
 *
 *  @param[out] event_data              The object to store the encoded event in
 *  @param[in] event_data_size          Size of the allocation for event_data
 *  @param[in] sensor_id                Sensor ID
 *  @param[in] sensor_event_class       Sensor event class
 *  @param[in] sensor_offset            Offset
 *  @param[in] event_state              Event state
 *  @param[in] previous_event_state     Previous event state
 *  @param[out] actual_event_data_size  The real size in bytes of the event_data
 *  @return int pldm_completion_codes   PLDM_SUCCESS/PLDM_ERROR_INVALID_LENGTH
 *  @note If event_data is NULL, then *actual_event_data_size will be set to
 *        reflect the size of the event data, and PLDM_SUCCESS will be returned.
 *  @note The caller is responsible for allocating and deallocating the
 *        event_data
 */
int encode_sensor_event_data(struct pldm_sensor_event_data *event_data,
			     size_t event_data_size, uint16_t sensor_id,
			     enum sensor_event_class_states sensor_event_class,
			     uint8_t sensor_offset, uint8_t event_state,
			     uint8_t previous_event_state,
			     size_t *actual_event_data_size);

/** @brief Decode PldmPDRRepositoryChangeRecord response data
 *
 *  @param[in] change_record_data - changeRecordData for
 * pldmPDRRepositoryChgEvent
 *  @param[in] change_record_data_size - Length of change_record_data
 *  @param[out] event_data_operation - This field indicates the changeEntries
 * operation types
 *  @param[out] number_of_change_entries - The number of changeEntries following
 * this field
 *  @param[out] change_entry_data_offset - Identifies where changeEntries data
 * is located within change_record_data
 *  @return pldm_completion_codes
 *  @note  Caller is responsible for memory alloc and dealloc of param
 *         'change_record_data'
 */
int decode_pldm_pdr_repository_change_record_data(
	const uint8_t *change_record_data, size_t change_record_data_size,
	uint8_t *event_data_operation, uint8_t *number_of_change_entries,
	size_t *change_entry_data_offset);

/* SetNumericSensorEnable */

/** @brief Encode SetNumericSensorEnable request
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] req - Request parameters
 *  @param[out] msg - Request message
 *  @param[in,out] payload_length - Size of the buffer on input; set to the
 *                                  actual encoded length on output
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EOVERFLOW if payload_length is too small
 */
int encode_pldm_platform_set_numeric_sensor_enable_req(
	uint8_t instance_id,
	const struct pldm_platform_set_numeric_sensor_enable_req *req,
	struct pldm_msg *msg, size_t *payload_length);

/** @brief Decode SetNumericSensorEnable response
 *
 *  @param[in] msg - PLDM response message.
 *  @param[in] payload_length - Length of response message.
 *  @param[out] completion_code - PLDM completion code.
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EOVERFLOW if payload is too short
 *                      -EBADMSG if payload is too long
 */
int decode_pldm_platform_set_numeric_sensor_enable_resp(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *completion_code);

/* SetStateSensorEnables */

/** @brief Encode SetStateSensorEnables request
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] req - Request parameters. .composite_sensor_count must be in the
 *                   range 1..PLDM_PLATFORM_SET_STATE_SENSOR_ENABLES_MAX_COUNT,
 *                   and only that many entries of .op_fields are encoded.
 *  @param[out] msg - Request message
 *  @param[in,out] payload_length - Size of the buffer on input; set to the
 *                                  actual encoded length on output
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EOVERFLOW if payload_length is too small
 */
int encode_pldm_platform_set_state_sensor_enables_req(
	uint8_t instance_id,
	const struct pldm_platform_set_state_sensor_enables_req *req,
	struct pldm_msg *msg, size_t *payload_length);

/** @brief Decode SetStateSensorEnables response
 *
 *  @param[in] msg - PLDM response message.
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] resp - Returned decoded response.
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EOVERFLOW if payload is too short
 *                      -EBADMSG if payload is too long
 */
int decode_pldm_platform_set_state_sensor_enables_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_platform_set_state_sensor_enables_resp *resp);

/** @brief Encode SetStateSensorEnables response
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] resp - Response parameters
 *  @param[out] msg - Response message
 *  @param[in,out] payload_length - Size of the buffer on input; set to the
 *                                  actual encoded length on output
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EOVERFLOW if payload_length is too small
 */
int encode_pldm_platform_set_state_sensor_enables_resp(
	uint8_t instance_id,
	const struct pldm_platform_set_state_sensor_enables_resp *resp,
	struct pldm_msg *msg, size_t *payload_length);

/* GetSensorReading */

/** @brief Encode GetSensorReading request data
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] sensor_id - A handle that is used to identify and access the
 *         sensor
 *  @param[in] rearm_event_state - true =  manually re-arm EventState after
 *         responding to this request, false = no manual re-arm
 *  @param[out] msg - Message will be written to this
 *  @return pldm_completion_codes
 *  @note	Caller is responsible for memory alloc and dealloc of param
 * 		'msg.payload'
 */
int encode_get_sensor_reading_req(uint8_t instance_id, uint16_t sensor_id,
				  bool8_t rearm_event_state,
				  struct pldm_msg *msg);

/** @brief Decode GetSensorReading response data
 *
 *  @param[in] msg - Request message
 *  @param[in] payload_length - Length of response message payload
 *  @param[out] completion_code - PLDM completion code
 *  @param[out] sensor_data_size - The bit width and format of reading and
 *         threshold values
 *  @param[out] sensor_operational_state - The state of the sensor itself
 *  @param[out] sensor_event_message_enable - value: { noEventGeneration,
 *         eventsDisabled, eventsEnabled, opEventsOnlyEnabled,
 *         stateEventsOnlyEnabled }
 *  @param[out] present_state - The most recently assessed state value monitored
 *         by the sensor
 *  @param[out] previous_state - The state that the presentState was entered
 *         from
 *  @param[out] event_state - Indicates which threshold crossing assertion
 *         events have been detected
 *  @param[out] present_reading - The present value indicated by the sensor
 *  @return pldm_completion_codes
 */

int decode_get_sensor_reading_resp(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *completion_code, uint8_t *sensor_data_size,
	uint8_t *sensor_operational_state, uint8_t *sensor_event_message_enable,
	uint8_t *present_state, uint8_t *previous_state, uint8_t *event_state,
	uint8_t *present_reading);

/** @brief Encode the GetEventReceiver request message
 *
 * @param[in] instance_id - Message's instance id
 * @param[out] msg - Argument to capture the Message
 * @param[in] payload_length - length of request message payload
 * @return 0 on success
 *         -EINVAL if the input parameters' memory are not allocated,
 *         or message type or instance in request header is invalid
 *         -ENOMSG if the PLDM type in the request header is invalid
 *         -EOVERFLOW if the input message length is invalid
 */
int encode_get_event_receiver_req(uint8_t instance_id, struct pldm_msg *msg,
				  size_t payload_length);

/** @brief Decode the GetEventReceiver response message
 *
 * @param[in] msg - Request message
 * @param[in] payload_length - Length of response message payload
 * @param[out] resp - Structure to store decoded response
 * @return 0 on success
 *         -EINVAL if the input parameters' memory are not allocated,
 *         or message type or instance in request header is invalid
 *         -ENOMSG if the PLDM type in the request header is invalid
 *         -EOVERFLOW if the input message length is invalid
 *         -ENOTSUP if the transport protocol is not supported
 */
int decode_get_event_receiver_resp(const struct pldm_msg *msg,
				   size_t payload_length,
				   struct pldm_get_event_receiver_resp *resp);

/** @brief Encode the GetEventReceiver response message
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] event_receiver_info -  Structure to encode. All members,
 *  except those mentioned in the @note below, should be initialized by
 * the caller.
 *  @param[out] msg - Argument to capture the Message
 *  @param[in,out] payload_length - The length of the supplied buffer for
 payload
 * @return 0 on success
 *         -EINVAL if the input parameters' memory are not allocated,
 *         or message type or instance in request header is invalid
 *         -ENOMSG if the PLDM type in the request header is invalid
 *         -EOVERFLOW if the input message length is invalid
 *
 * @note Caller is responsible for the allocation of the event_receiver_address_info
 *       parameter. For MCTP transport event_receiver_info.mctp_eid should be set. For other
 *       protocol types event_receiver_info.vendor_specific should be used.
 */
int encode_get_event_receiver_resp(
	uint8_t instance_id,
	struct pldm_get_event_receiver_resp *event_receiver_info,
	struct pldm_msg *msg, size_t *payload_length);

/** @brief Encode the SetEventReceiver request message
 *
 * @param[in] instance_id - Message's instance id
 * @param[in] event_message_global_enable - This value is used to enable or
 *        disable event message generation from the terminus value: {
 *        disable, enableAsync, enablePolling, enableAsyncKeepAlive }
 * @param[in] transport_protocol_type - This value is provided in the request
 *        to help the responder verify that the content of the
 *        eventReceiverAddressInfo field used in this request is correct for
 *        the messaging protocol supported by the terminus.
 * @param[in] event_receiver_address_info - this value is a medium and
 *        protocol-specific address that the responder should use when
 *        transmitting event messages using the indicated protocol
 * @param[in] heartbeat_timer - Amount of time in seconds after each elapsing
 *        of which the terminus shall emit a heartbeat event to the receiver
 * @param[out] msg - Argument to capture the Message
 * @return pldm_completion_codes
 */
int encode_set_event_receiver_req(uint8_t instance_id,
				  uint8_t event_message_global_enable,
				  uint8_t transport_protocol_type,
				  uint8_t event_receiver_address_info,
				  uint16_t heartbeat_timer,
				  struct pldm_msg *msg);

/** @brief Decode the SetEventReceiver response message
 *
 * @param[in] msg - Request message
 * @param[in] payload_length - Length of response message payload
 * @param[out] completion_code - PLDM completion code
 * @return pldm_completion_codes
 */
int decode_set_event_receiver_resp(const struct pldm_msg *msg,
				   size_t payload_length,
				   uint8_t *completion_code);

/** @brief Decode the SetEventReceiver request message
 *
 * @param[in] msg - Request message
 * @param[in] payload_length - Length of request message payload
 * @param[out] event_message_global_enable - This value is used to enable or
 *        disable event message generation from the terminus value: {
 *        disable, enableAsync, enablePolling, enableAsyncKeepAlive }
 * @param[out] transport_protocol_type - This value is provided in the request
 *        to help the responder verify that the content of the
 *        eventReceiverAddressInfo field used in this request is correct for
 *        the messaging protocol supported by the terminus.
 * @param[out] event_receiver_address_info - This value is a medium and
 *        protocol-specific address that the responder should use when
 *        transmitting event messages using the indicated protocol
 * @param[out] heartbeat_timer - Amount of time in seconds after each elapsing
 *        of which the terminus shall emit a heartbeat event to the receiver
 * @return pldm_completion_codes
 */
int decode_set_event_receiver_req(const struct pldm_msg *msg,
				  size_t payload_length,
				  uint8_t *event_message_global_enable,
				  uint8_t *transport_protocol_type,
				  uint8_t *event_receiver_address_info,
				  uint16_t *heartbeat_timer);

/** @brief Encode the SetEventReceiver response message
 *
 *  @param[in] instance_id - Message's instance id
 *  @param[in] completion_code - PLDM completion code
 *  @param[out] msg - Argument to capture the Message
 *  @return pldm_completion_codes
 */
int encode_set_event_receiver_resp(uint8_t instance_id, uint8_t completion_code,
				   struct pldm_msg *msg);

/** @brief Decode Numeric effecter Pdr data
 *
 *  @param[in] pdr_data - PDR data of the numeric effecter in DSP0248_1.2.2
 *         table 87. This must be a pointer to the PDR data in the GetPDR
 *         message body
 *  @param[in] pdr_data_length - Length of pdr data
 *  @param[out] pdr_value - the numeric effecter PDR data struct
 */
int decode_numeric_effecter_pdr_data(
	const void *pdr_data, size_t pdr_data_length,
	struct pldm_numeric_effecter_value_pdr *pdr_value);

/** @brief Decode data fields from Entity Auxiliary name PDR
 *
 *  @note Use case:
 *        1. Call `decode_entity_auxiliary_names_pdr()` to decode the Entity
 *           Auxiliary names PDR raw data to the PDR data fields in
 *           `struct pldm_entity_auxiliary_names_pdr` equivalent the fields in
 *           `table 95` of DSP0248_1.2.2. Excepts the entity language tags and
 *           names.
 *        2. Use the decoded `name_string_count` and size of
 *           `struct pldm_entity_auxiliary_name` to allocate memory for the
 *           `struct pldm_entity_auxiliary_name *names` field in
 *           `struct pldm_entity_auxiliary_names_pdr`.
 *        3. Call `decode_pldm_entity_auxiliary_names_pdr_index()` to decode
 *           `auxiliary_name_data[]` in `struct pldm_entity_auxiliary_names_pdr`
 *           to the entity language tags and names in
 *           `struct pldm_entity_auxiliary_name`.
 *
 *  @param[in] data - PLDM response message which includes the entity
 *                        auxiliary name PDRs in DSP0248_1.2.2 table 95.
 *  @param[in] data_length - Length of response message payload
 *  @param[out] pdr - Entity auxiliary names pdr struct
 *  @param[out] pdr_length - Entity auxiliary names pdr struct
 *
 *  @return error code
 */
int decode_entity_auxiliary_names_pdr(
	const void *data, size_t data_length,
	struct pldm_entity_auxiliary_names_pdr *pdr, size_t pdr_length);

/** @brief Decode Entity Auxiliary name data. The API will update the name
 *         directly to names field in the pdr struct.
 *
 *  @pre The API will decode `auxiliary_name_data[]` array in
 *       `struct pldm_entity_auxiliary_names_pdr pdr` to
 *       the entity auxiliary language tags and names in
 *       `struct pldm_entity_auxiliary_name *names` of the same pdr struct.
 *       Before call the API, the caller has to allocate memory for the `names`
 *       struct with the number of name(`name_string_count`) in PDR and size of
 *       `struct pldm_entity_auxiliary_name`.
 *       The value of `auxiliary_name_data` and `name_string_count` are decoded
 *       by `decode_entity_auxiliary_names_pdr()` method so the caller has to
 *       call that API first.
 *
 *  @param[out] pdr_value - Entity auxiliary names pdr struct
 *  @return error code
 */
int decode_pldm_entity_auxiliary_names_pdr_index(
	struct pldm_entity_auxiliary_names_pdr *pdr_value);

/** @brief Decode PLDM Platform CPER event data type
 *
 *  @param[in] event_data - event data from the response message
 *  @param[in] event_data_length - length of the event data
 *  @param[out] cper_event - the decoded pldm_platform_cper_event struct
 *  @param[in] cper_event_length - the length of cper event
 *  @return error code
 */
int decode_pldm_platform_cper_event(const void *event_data,
				    size_t event_data_length,
				    struct pldm_platform_cper_event *cper_event,
				    size_t cper_event_length);

/** @brief Helper function to response CPER event event data
 *
 *  @param[in] event - the decoded pldm_platform_cper_event struct
 *  @return cper event event data array pointer
 */
uint8_t *
pldm_platform_cper_event_event_data(struct pldm_platform_cper_event *event);

/** @brief Encode data in to File Descriptor PDR
 *
 *  @param[in] pdr - Populated pldm_platform_file_descriptor_pdr struct
 *  @param[out] data - Pointer to a buffer to save encoded PDR data
 *  @param[in,out] data_len - Length of the response PDR buffer (data)
 *
 *  @return error code: 0 on success
 *          -EINVAL if the input values are invalid
 *          -EBADMSG if the original length of the data buffer is larger
 *          than the target extract length
 *          -EOVERFLOW if the original length of the data buffer is smaller
 *          than the target extract length
 */
int encode_pldm_platform_file_descriptor_pdr(
	const struct pldm_platform_file_descriptor_pdr *pdr, void *data,
	size_t *data_len);

/** @brief Decode data fields from File Descriptor PDR
 *
 *  @param[in] data - PLDM response message which includes the File
 *                        Descriptor PDR in DSP0248_1.3.0 table 108.
 *  @param[in] data_length - Length of response message payload
 *  @param[out] pdr - pointer to the decoded pdr struct
 *
 *  @return error code: 0 on success
 *          -EINVAL if 1. the input and output parameters' memory are not
 *                     allocated
 *          -EBADMSG if the original length of the data buffer is larger
 *          than the target extract length
 *          -EOVERFLOW if the original length of the data buffer is smaller
 *          than the target extract length
 */
int decode_pldm_platform_file_descriptor_pdr(
	const void *data, size_t data_length,
	struct pldm_platform_file_descriptor_pdr *pdr);

/** @brief Decode SetNumericSensorEnable request
 *
 *  @param[in] msg - PLDM request message.
 *  @param[in] payload_length - Length of request message.
 *  @param[out] req - Returned decoded request.
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EPROTO if the input request message is invalid
 *                      -EBADMSG if the input request message is too long
 *                      -EOVERFLOW if the input request message is too short.
 */
int decode_set_numeric_sensor_enable_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_platform_set_numeric_sensor_enable_req *req);

/** @brief Decode SetStateSensorEnables request
 *
 *  @param[in] msg - PLDM request message.
 *  @param[in] payload_length - Length of request message.
 *  @param[out] req - Returned decoded request. .composite_sensor_count is set
 *                    to the number of populated entries of .op_fields.
 *
 *  @return error code: 0 on success
 *                      -EINVAL if the function input parameters are incorrect
 *                      -EPROTO if the input request message is invalid
 *                      -EBADMSG if the input request message is too long
 *                      -EOVERFLOW if the input request message is too short.
 */
int decode_pldm_platform_set_state_sensor_enables_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_platform_set_state_sensor_enables_req *req);

/** @struct pldm_platform_redfish_resource_pdr
 *
 *  Structure representing Redfish Resource PDR
 */
struct pldm_platform_redfish_resource_pdr {
	struct pldm_value_pdr_hdr hdr;
	uint32_t resource_id;
	bitfield8_t resource_flags;
	uint32_t containing_resource_id;
	struct variable_field proposed_containing_resource_name;
	struct variable_field sub_uri;
	uint16_t additional_resource_id_count;
	struct variable_field additional_resources;
	ver32_t major_schema_version;
	uint16_t major_schema_dictionary_length_bytes;
	uint32_t major_schema_dictionary_signature;
	struct variable_field major_schema_name;
	uint16_t oem_count;
	struct variable_field oem_names;
};

/**
 * Minimum length of Redfish Resource PDR, including size of CommonHeader,
 * ResourceID, ResourceFlags, ContainingResourceID,
 * ProposedContainingResourceLengthBytes, '\0', SubURILengthBytes, '\0',
 * AdditionalResourceIDCount, MajorSchemaVersion, MajorSchemaDictionaryLengthBytes,
 * MajorSchemaDictionarySignature, MajorSchemaNameLength, '\0', OEMCount.
 */
#define PLDM_PLATFORM_REDFISH_RESOURCE_PDR_MIN_LENGTH 41

/** @brief Decode data fields from Redfish Resource PDR
 *
 *  @param[in] data - PLDM response message which includes the Redfish Resource PDR
 *                        from DSP0248_1.3.0 table 104.
 *  @param[in] data_length - Length of response message payload
 *  @param[out] pdr - Redfish resource pdr struct
 *
 *  @return error code
 *
 * Example use of the function is as follows:
 *
 * @code
 * struct pldm_platform_redfish_resource_pdr pdr;
 * struct pldm_platform_redfish_resource_pdr_additional_resource additional_resource;
 * struct pldm_platform_redfish_resource_pdr_oem_name oem_name;
 * int rc;
 *
 * rc = decode_pldm_platform_redfish_resource_pdr(data, data_length, &pdr);
 * if (rc) {
 *     // Handle any error from decoding the fixed-portion of response
 * }
 *
 * foreach_pldm_platform_redfish_resource_pdr_additional_resource(pdr, additional_resource, rc) {
 *     // Do something with the decoded Additional Resource
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 *
 * foreach_pldm_platform_redfish_resource_pdr_oem_name(pdr, oem_name, rc) {
 *     // Do something with the decoded OEMName
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 * @endcode
 */
int decode_pldm_platform_redfish_resource_pdr(
	const void *data, size_t data_length,
	struct pldm_platform_redfish_resource_pdr *pdr);

/** @struct pldm_platform_redfish_resource_pdr_additional_resource
 *
 *  Structure representing individual AdditionalResource from the Redfish Resource PDR
 *  defined in Table 104 - Redfish Resource PDR format from DSP0248_1.3.0
 */
struct pldm_platform_redfish_resource_pdr_additional_resource {
	uint32_t id;
	struct variable_field sub_uri;
};

struct pldm_platform_redfish_resource_pdr_additional_resource_iter {
	struct variable_field field;
	size_t entries;
};

LIBPLDM_ITERATOR
struct pldm_platform_redfish_resource_pdr_additional_resource_iter
pldm_platform_redfish_resource_pdr_additional_resource_iter_init(
	const struct pldm_platform_redfish_resource_pdr *pdr)
{
	struct pldm_platform_redfish_resource_pdr_additional_resource_iter iter;

	iter.field = pdr->additional_resources;
	iter.entries = pdr->additional_resource_id_count;

	return iter;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_resource_pdr_additional_resource_iter_end(
	const struct pldm_platform_redfish_resource_pdr_additional_resource_iter
		*iter)
{
	return iter->entries == 0;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_resource_pdr_additional_resource_iter_next(
	struct pldm_platform_redfish_resource_pdr_additional_resource_iter *iter)
{
	if (!iter->entries) {
		return false;
	}
	iter->entries--;
	return true;
}

int decode_pldm_platform_redfish_resource_pdr_additional_resource_from_iter(
	struct pldm_platform_redfish_resource_pdr_additional_resource_iter *iter,
	struct pldm_platform_redfish_resource_pdr_additional_resource
		*additional_resource);

/** @brief Iterator for Additional Resources from the Redfish Resource PDR
 *
 * @param pdr The struct pldm_platform_redfish_resource_pdr lvalue
 *                           used as the out-value from the corresponding call to
 *                           decode_pldm_platform_redfish_resource_pdr()
 * @param additional_resource The struct pldm_platform_redfish_resource_pdr_additional_resource
 *                            lvalue into which the next parameter table entry should be decoded
 * @param rc An lvalue of type int into which the return code from the decoding
 *           will be placed
 *
 * Example use of the macro is as follows:
 *
 * @code
 * struct pldm_platform_redfish_resource_pdr pdr;
 * struct pldm_platform_redfish_resource_pdr_additional_resource additional_resource;
 * int rc;
 *
 * rc = decode_pldm_platform_redfish_resource_pdr(..., &pdr);
 * if (rc) {
 *     // Handle any error from decoding the fixed-portion of response
 * }
 *
 * foreach_pldm_platform_redfish_resource_pdr_additional_resource(pdr, additional_resource, rc) {
 *     // Do something with the decoded Additional Resource
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 * @endcode
 */
#define foreach_pldm_platform_redfish_resource_pdr_additional_resource(                        \
	pdr, additional_resource, rc)                                                          \
	for (struct pldm_platform_redfish_resource_pdr_additional_resource_iter                \
		     additional_resource##_iter =                                              \
			     ((rc) = 0,                                                        \
			     pldm_platform_redfish_resource_pdr_additional_resource_iter_init( \
				      &(pdr)));                                                \
	     !(rc) &&                                                                          \
	     !pldm_platform_redfish_resource_pdr_additional_resource_iter_end(                 \
		     &(additional_resource##_iter)) &&                                         \
	     !((rc) = decode_pldm_platform_redfish_resource_pdr_additional_resource_from_iter( \
		       &(additional_resource##_iter),                                          \
		       &(additional_resource)));                                               \
	     pldm_platform_redfish_resource_pdr_additional_resource_iter_next(                 \
		     &(additional_resource##_iter)))

/** @struct pldm_platform_redfish_resource_pdr_oem_name
 *
 *  Structure representing individual OEMName from the Redfish Resource PDR
 *  defined in Table 104 - Redfish Resource PDR format from DSP0248_1.3.0
 */
struct pldm_platform_redfish_resource_pdr_oem_name {
	struct variable_field name;
};

struct pldm_platform_redfish_resource_pdr_oem_name_iter {
	struct variable_field field;
	size_t entries;
};

LIBPLDM_ITERATOR
struct pldm_platform_redfish_resource_pdr_oem_name_iter
pldm_platform_redfish_resource_pdr_oem_name_iter_init(
	const struct pldm_platform_redfish_resource_pdr *pdr)
{
	struct pldm_platform_redfish_resource_pdr_oem_name_iter iter;

	iter.field = pdr->oem_names;
	iter.entries = pdr->oem_count;

	return iter;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_resource_pdr_oem_name_iter_end(
	const struct pldm_platform_redfish_resource_pdr_oem_name_iter *iter)
{
	return iter->entries == 0;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_resource_pdr_oem_name_iter_next(
	struct pldm_platform_redfish_resource_pdr_oem_name_iter *iter)
{
	if (!iter->entries) {
		return false;
	}
	iter->entries--;
	return true;
}

int decode_pldm_platform_redfish_resource_pdr_oem_name_from_iter(
	struct pldm_platform_redfish_resource_pdr_oem_name_iter *iter,
	struct pldm_platform_redfish_resource_pdr_oem_name *oem_name);

/** @brief Iterator for OEM Names from the Redfish Resource PDR
 *
 * @param pdr The struct pldm_platform_redfish_resource_pdr lvalue
 *                           used as the out-value from the corresponding call to
 *                           decode_pldm_platform_redfish_resource_pdr()
 * @param oem_name The struct pldm_platform_redfish_resource_pdr_oem_name lvalue
 *                 into which the next parameter table entry should be decoded
 * @param rc An lvalue of type int into which the return code from the decoding
 *           will be placed
 *
 * Example use of the macro is as follows:
 *
 * @code
 * struct pldm_platform_redfish_resource_pdr pdr;
 * struct pldm_platform_redfish_resource_pdr_oem_name oem_name;
 * int rc;
 *
 * rc = decode_pldm_platform_redfish_resource_pdr(..., &pdr);
 * if (rc) {
 *     // Handle any error from decoding the fixed-portion of response
 * }
 *
 * foreach_pldm_platform_redfish_resource_pdr_oem_name(pdr, oem_name, rc) {
 *     // Do something with the decoded OEMName
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 * @endcode
 */
#define foreach_pldm_platform_redfish_resource_pdr_oem_name(pdr, oem_name, rc)      \
	for (struct pldm_platform_redfish_resource_pdr_oem_name_iter                \
		     oem_name##_iter =                                              \
			     ((rc) = 0,                                             \
			     pldm_platform_redfish_resource_pdr_oem_name_iter_init( \
				      &(pdr)));                                     \
	     !(rc) &&                                                               \
	     !pldm_platform_redfish_resource_pdr_oem_name_iter_end(                 \
		     &(oem_name##_iter)) &&                                         \
	     !((rc) = decode_pldm_platform_redfish_resource_pdr_oem_name_from_iter( \
		       &(oem_name##_iter), &(oem_name)));                           \
	     pldm_platform_redfish_resource_pdr_oem_name_iter_next(                 \
		     &(oem_name##_iter)))

/** @struct pldm_platform_redfish_action_pdr
 *
 *  Structure representing Redfish Action PDR
 */
struct pldm_platform_redfish_action_pdr {
	struct pldm_value_pdr_hdr hdr;
	uint8_t action_pdr_index;
	uint16_t related_resource_count;
	struct variable_field related_resources;
	uint8_t action_count;
	struct variable_field actions;
};

/**
 * Minimum length of Redfish Action PDR, including size of CommonHeader,
 * ActionPDRIndex, RelatedResourceCount, ActionCount.
 */
#define PLDM_PLATFORM_REDFISH_ACTION_PDR_MIN_LENGTH 14

/** @brief Decode data fields from Redfish Action PDR
 *
 *  @param[in] data - PLDM response message which includes the Redfish Action PDR
 *                        from DSP0248_1.3.0 table 106.
 *  @param[in] data_length - Length of response message payload
 *  @param[out] pdr - Redfish resource pdr struct
 *
 *  @return error code
 *
 * Example use of the function is as follows:
 *
 * @code
 * struct pldm_platform_redfish_action_pdr pdr;
 * uint32_t resource_id;
 * struct pldm_platform_redfish_action_pdr_action action;
 * int rc;
 *
 * rc = decode_pldm_platform_redfish_action_pdr(data, data_length, &pdr);
 * if (rc) {
 *     // Handle any error from decoding the fixed-portion of response
 * }
 *
 * foreach_pldm_platform_redfish_action_pdr_related_resource_id(pdr, resource_id, rc) {
 *     // Do something with the decoded related resource id
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 *
 * foreach_pldm_platform_redfish_action_pdr_action(pdr, action, rc) {
 *     // Do something with the decoded action
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 * @endcode
 */
int decode_pldm_platform_redfish_action_pdr(
	const void *data, size_t data_length,
	struct pldm_platform_redfish_action_pdr *pdr);

struct pldm_platform_redfish_action_pdr_related_resource_id_iter {
	struct variable_field field;
	size_t entries;
};

LIBPLDM_ITERATOR
struct pldm_platform_redfish_action_pdr_related_resource_id_iter
pldm_platform_redfish_action_pdr_related_resource_id_iter_init(
	const struct pldm_platform_redfish_action_pdr *pdr)
{
	struct pldm_platform_redfish_action_pdr_related_resource_id_iter iter;

	iter.field = pdr->related_resources;
	iter.entries = pdr->related_resource_count;

	return iter;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_action_pdr_related_resource_id_iter_end(
	const struct pldm_platform_redfish_action_pdr_related_resource_id_iter
		*iter)
{
	return iter->entries == 0;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_action_pdr_related_resource_id_iter_next(
	struct pldm_platform_redfish_action_pdr_related_resource_id_iter *iter)
{
	if (!iter->entries) {
		return false;
	}
	iter->entries--;
	return true;
}

int decode_pldm_platform_redfish_action_pdr_related_resource_id_from_iter(
	struct pldm_platform_redfish_action_pdr_related_resource_id_iter *iter,
	uint32_t *res);

/** @brief Iterator for related resources from the Redfish Action PDR
 *
 * @param pdr The struct pldm_platform_redfish_action_pdr lvalue
 *                           used as the out-value from the corresponding call to
 *                           decode_pldm_platform_redfish_action_pdr()
 * @param res The "uint32_t res" lvalue into which the next parameter table entry should be decoded
 * @param rc An lvalue of type int into which the return code from the decoding
 *           will be placed
 *
 * Example use of the macro is as follows:
 *
 * @code
 * struct pldm_platform_redfish_action_pdr pdr;
 * uint32_t resource_id;
 * int rc;
 *
 * rc = decode_pldm_platform_redfish_action_pdr(..., &pdr);
 * if (rc) {
 *     // Handle any error from decoding the fixed-portion of response
 * }
 *
 * foreach_pldm_platform_redfish_action_pdr_related_resource_id(pdr, resource_id, rc) {
 *     // Do something with the decoded related resource id
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 * @endcode
 */
#define foreach_pldm_platform_redfish_action_pdr_related_resource_id(pdr, res,               \
								     rc)                     \
	for (struct pldm_platform_redfish_action_pdr_related_resource_id_iter                \
		     res##_iter =                                                            \
			     ((rc) = 0,                                                      \
			     pldm_platform_redfish_action_pdr_related_resource_id_iter_init( \
				      &(pdr)));                                              \
	     !(rc) &&                                                                        \
	     !pldm_platform_redfish_action_pdr_related_resource_id_iter_end(                 \
		     &(res##_iter)) &&                                                       \
	     !((rc) = decode_pldm_platform_redfish_action_pdr_related_resource_id_from_iter( \
		       &(res##_iter), &(res)));                                              \
	     pldm_platform_redfish_action_pdr_related_resource_id_iter_next(                 \
		     &(res##_iter)))

/** @struct pldm_platform_redfish_action_pdr_action
 *
 *  Structure representing individual Action from the Redfish Action PDR
 *  defined in Table 106 - Redfish Action PDR format from DSP0248_1.3.0
 */
struct pldm_platform_redfish_action_pdr_action {
	struct variable_field name;
	struct variable_field path;
};

struct pldm_platform_redfish_action_pdr_action_iter {
	struct variable_field field;
	size_t entries;
};

LIBPLDM_ITERATOR
struct pldm_platform_redfish_action_pdr_action_iter
pldm_platform_redfish_action_pdr_action_iter_init(
	const struct pldm_platform_redfish_action_pdr *pdr)
{
	struct pldm_platform_redfish_action_pdr_action_iter iter;

	iter.field = pdr->actions;
	iter.entries = pdr->action_count;

	return iter;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_action_pdr_action_iter_end(
	const struct pldm_platform_redfish_action_pdr_action_iter *iter)
{
	return iter->entries == 0;
}

LIBPLDM_ITERATOR
bool pldm_platform_redfish_action_pdr_action_iter_next(
	struct pldm_platform_redfish_action_pdr_action_iter *iter)
{
	if (!iter->entries) {
		return false;
	}
	iter->entries--;
	return true;
}

int decode_pldm_platform_redfish_action_pdr_action_from_iter(
	struct pldm_platform_redfish_action_pdr_action_iter *iter,
	struct pldm_platform_redfish_action_pdr_action *action);

/** @brief Iterator for actions from the Redfish Action PDR
 *
 * @param pdr The struct pldm_platform_redfish_action_pdr lvalue
 *                           used as the out-value from the corresponding call to
 *                           decode_pldm_platform_redfish_action_pdr()
 * @param action The pldm_platform_redfish_action_pdr_action lvalue
 *               into which the next parameter table entry should be decoded
 * @param rc An lvalue of type int into which the return code from the decoding
 *           will be placed
 *
 * Example use of the macro is as follows:
 *
 * @code
 * struct pldm_platform_redfish_action_pdr pdr;
 * struct pldm_platform_redfish_action_pdr_action action;
 * int rc;
 *
 * rc = decode_pldm_platform_redfish_action_pdr(..., &pdr);
 * if (rc) {
 *     // Handle any error from decoding the fixed-portion of response
 * }
 *
 * foreach_pldm_platform_redfish_action_pdr_action(pdr, action, rc) {
 *     // Do something with the decoded action
 * }
 *
 * if (rc) {
 *     // Handle any decoding error while iterating the variable-length set of
 *     // parameter entries
 * }
 * @endcode
 */

#define foreach_pldm_platform_redfish_action_pdr_action(pdr, action, rc)         \
	for (struct pldm_platform_redfish_action_pdr_action_iter action##_iter = \
		     ((rc) = 0,                                                  \
		     pldm_platform_redfish_action_pdr_action_iter_init(          \
			      &(pdr)));                                          \
	     !(rc) &&                                                            \
	     !pldm_platform_redfish_action_pdr_action_iter_end(                  \
		     &(action##_iter)) &&                                        \
	     !((rc) = decode_pldm_platform_redfish_action_pdr_action_from_iter(  \
		       &(action##_iter), &(action)));                            \
	     pldm_platform_redfish_action_pdr_action_iter_next(                  \
		     &(action##_iter)))

/**
 * @struct pldm_platform_state_effecter_pdr_iter
 * @brief Iterator context for traversing the possible_states array of a
 *        PLDM State Effecter PDR
 *
 * This iterator provides safe traversal of the variable-length possible_states[]
 * flexible array member within a pldm_state_effecter_pdr structure.
 *
 * The iterator tracks:
 * - Current position and remaining bytes in the buffer (field)
 * - The total number of possible_states entries (total_count)
 * - The current iteration index
 */
struct pldm_platform_state_effecter_pdr_iter {
	struct variable_field field;
	struct variable_field current_states;
	uint8_t total_count;
	uint8_t current_index;
};

/**
 * @brief Initialize iterator for State Effecter PDR possible_states array
 *
 * @param[in]  pdr      - Pointer to the State Effecter PDR structure
 * @param[in]  pdr_size - Size of the PDR buffer (needed due to flexible array)
 * @param[out] rc       - Pointer to receive return code
 *
 * @retval  0         - Success
 * @retval -EINVAL    - Invalid input
 * @retval -EOVERFLOW - Buffer too small
 */
struct pldm_platform_state_effecter_pdr_iter
pldm_platform_state_effecter_pdr_iter_init(
	const struct pldm_state_effecter_pdr *pdr, size_t pdr_size, int *rc);

LIBPLDM_ITERATOR
bool pldm_platform_state_effecter_pdr_iter_end(
	const struct pldm_platform_state_effecter_pdr_iter *iter)
{
	return iter->current_index >= iter->total_count;
}

LIBPLDM_ITERATOR
bool pldm_platform_state_effecter_pdr_iter_next(
	struct pldm_platform_state_effecter_pdr_iter *iter)
{
	if (iter->current_index >= iter->total_count) {
		return false;
	}
	iter->current_index++;
	return true;
}

/**
 * @brief Decode a state_effecter_possible_states entry from the iterator
 *
 * @param[in,out] iter   - Iterator previously initialized with
 *                         pldm_platform_state_effecter_pdr_iter_init().
 * @param[out]    states - Caller-provided storage to receive decoded entry.
 *
 * @retval  0          - Success.
 * @retval -EINVAL     - Invalid input pointers.
 * @retval -EOVERFLOW  - Buffer too small for entry.
 */
int decode_pldm_platform_state_effecter_pdr_from_iter(
	struct pldm_platform_state_effecter_pdr_iter *iter,
	struct state_effecter_possible_states *states);

/**
 * @brief Iterate over the bitfield8_t states within a
 *        state_effecter_possible_states entry
 *
 * @param states A pointer to the possible_states entry
 * @param bitfield An lvalue of type bitfield8_t that receives the
 *                      current bitfield element
 * @param rc An lvalue of type int that holds the status result of iteration
 *
 * @p rc is set to 0 on successful iteration. Otherwise, on error, @p rc is set to:
 * - -EINVAL if parameter values are invalid
 * - -EOVERFLOW if buffer bounds are exceeded
 *
 * The loop body is not executed if iterator initialization fails. After the loop
 * completes, check @p rc to determine if iteration was successful or if an error
 * occurred during traversal.
 */
#define foreach_pldm_platform_state_effecter_pdr_states(states, bitfield, rc)            \
	for (struct pldm_platform_state_effecter_pdr_possible_states_iter                \
		     bitfield##_iter =                                                   \
			     pldm_platform_state_effecter_pdr_possible_states_iter_init( \
				     &states##_iter, &(rc));                             \
	     !(rc) &&                                                                    \
	     !pldm_platform_state_effecter_pdr_possible_states_iter_end(                 \
		     &bitfield##_iter) &&                                                \
	     !((rc) = decode_pldm_platform_state_effecter_pdr_possible_states_from_iter( \
		       &bitfield##_iter, &(bitfield)));                                  \
	     pldm_platform_state_effecter_pdr_possible_states_iter_next(                 \
		     &bitfield##_iter))

/**
 * @struct pldm_platform_state_effecter_pdr_possible_states_iter
 * @brief Iterator context for traversing the bitfield8_t states array within
 *        a state_effecter_possible_states entry
 *
 * This iterator provides safe traversal of the variable-length states[] array
 * contained within a single state_effecter_possible_states structure. Each
 * bitfield8_t element represents the possible state values (bits 0-7) for
 * the corresponding State Set, where a set bit indicates that state value
 * is supported by the effecter.
 *
 * The iterator tracks:
 * - Current position and remaining bytes in the buffer (field)
 * - The total number of bitfield entries (total_count)
 * - The current iteration index
 */
struct pldm_platform_state_effecter_pdr_possible_states_iter {
	struct variable_field field;
	uint8_t total_count;
	uint8_t current_index;
};

/**
 * @brief Initialize iterator over bitfield8_t states within a single
 *        state_effecter_possible_states entry.
 *
 * @param[in]  outer_iter - Outer iterator with current_states set by
 *                          decode_pldm_platform_state_effecter_pdr_possible_states_from_iter().
 * @param[out] rc         - Pointer to receive return code.
 *
 * @return Initialized iterator. On error, returns zeroed iterator and sets *rc:
 * @retval -EINVAL   - outer_iter is NULL.
 */
struct pldm_platform_state_effecter_pdr_possible_states_iter
pldm_platform_state_effecter_pdr_possible_states_iter_init(
	const struct pldm_platform_state_effecter_pdr_iter *outer_iter,
	int *rc);

LIBPLDM_ITERATOR
bool pldm_platform_state_effecter_pdr_possible_states_iter_end(
	const struct pldm_platform_state_effecter_pdr_possible_states_iter *iter)
{
	return iter->current_index >= iter->total_count;
}

LIBPLDM_ITERATOR
bool pldm_platform_state_effecter_pdr_possible_states_iter_next(
	struct pldm_platform_state_effecter_pdr_possible_states_iter *iter)
{
	if (iter->current_index >= iter->total_count) {
		return false;
	}
	iter->current_index++;
	return true;
}

/**
 * @brief Decode next bitfield8_t entry from the states iterator
 *
 * @param[in,out] iter  - Iterator previously initialized with
 *                       pldm_platform_state_effecter_pdr_possible_states_iter_init().
 * @param[out]    state - Caller-provided storage to receive current
 *                       bitfield8_t entry.
 *
 * @retval  0          - Success.
 * @retval -EINVAL     - Invalid input pointers.
 * @retval -EOVERFLOW  - Buffer too small for entry.
 */
int decode_pldm_platform_state_effecter_pdr_possible_states_from_iter(
	struct pldm_platform_state_effecter_pdr_possible_states_iter *iter,
	bitfield8_t *state);

/**
 * @brief Iterate over the possible_states entries in a State Effecter PDR
 *
 * @param pdr Pointer to the State Effecter PDR
 *                (struct pldm_state_effecter_pdr *)
 * @param pdr_size Total size in bytes of the PDR buffer pointed to by
 *                     @p pdr. Must be at least
 *                     sizeof(struct pldm_state_effecter_pdr).
 * @param states A pointer to possible_states entry
 * @param rc An lvalue of type int that holds the status result of iteration
 *
 * @p rc is set to 0 on successful iteration. Otherwise, on error, @p rc is set to:
 * - -EINVAL if parameter values are invalid
 * - -EOVERFLOW if the PDR buffer is too small or buffer bounds are exceeded
 *
 * The loop body is not executed if iterator initialization fails. After the loop
 * completes, check @p rc to determine if iteration was successful or if an error
 * occurred during traversal.
 *
 * Example use of the macro is as follows:
 *
 * @code
 * struct state_effecter_possible_states states;
 * int rc;
 *
 * foreach_pldm_platform_state_effecter_pdr_possible_states(pdr, pdrData.size(),
 *                                                  states, rc) {
 *     // Process states.state_set_id, states.possible_states_size, etc.
 *
 *     bitfield8_t bitfield;
 *     foreach_pldm_platform_state_effecter_pdr_states(states, bitfield, rc) {
 *         // Process bitfield.byte
 *     }
 *     if (rc) {
 *         return rc;
 *     }
 * }
 * if (rc) {
 *     return rc;
 * }
 * @endcode
 */
#define foreach_pldm_platform_state_effecter_pdr_possible_states(              \
	pdr, pdr_size, states, rc)                                             \
	for (struct pldm_platform_state_effecter_pdr_iter states##_iter =      \
		     pldm_platform_state_effecter_pdr_iter_init(               \
			     (pdr), (pdr_size), &(rc));                        \
	     !(rc) &&                                                          \
	     !pldm_platform_state_effecter_pdr_iter_end(&states##_iter) &&     \
	     !((rc) = decode_pldm_platform_state_effecter_pdr_from_iter(       \
		       &states##_iter, &(states)));                            \
	     pldm_platform_state_effecter_pdr_iter_next(&states##_iter))

/**
 * @struct pldm_platform_state_sensor_pdr_possible_states_iter
 * @brief Iterator context for traversing the possible_states array of a
 *        PLDM State Sensor PDR
 *
 * This iterator provides safe traversal of the variable-length possible_states[]
 * region that follows compositeSensorCount in a State Sensor PDR
 * (DSP0248 v1.3.0 Table 81).
 *
 * The iterator tracks:
 * - Current position and remaining bytes in the buffer (field)
 * - The total number of possible_states entries (total_count)
 * - The current iteration index
 */
struct pldm_platform_state_sensor_pdr_possible_states_iter {
	struct variable_field field;
	struct variable_field current_states;
	uint8_t total_count;
	uint8_t current_index;
};

/**
 * @brief Initialize iterator for State Sensor PDR possible_states array
 *
 * Decodes the fixed portion of the PDR with
 * decode_pldm_platform_state_sensor_pdr() to obtain compositeSensorCount and
 * the offset of the first possible_states entry.
 *
 * @param[in]  pdr_data        - Pointer to the State Sensor PDR wire data
 * @param[in]  pdr_data_length - Length in bytes of @p pdr_data
 * @param[out] rc              - Pointer to receive return code
 *
 * @retval  0         - Success
 * @retval -EINVAL    - Invalid input
 * @retval -EOVERFLOW - Buffer too small
 */
struct pldm_platform_state_sensor_pdr_possible_states_iter
pldm_platform_state_sensor_pdr_possible_states_iter_init(const void *pdr_data,
							 size_t pdr_data_length,
							 int *rc);

LIBPLDM_ITERATOR
bool pldm_platform_state_sensor_pdr_possible_states_iter_end(
	const struct pldm_platform_state_sensor_pdr_possible_states_iter *iter)
{
	return iter->current_index >= iter->total_count;
}

LIBPLDM_ITERATOR
bool pldm_platform_state_sensor_pdr_possible_states_iter_next(
	struct pldm_platform_state_sensor_pdr_possible_states_iter *iter)
{
	if (iter->current_index >= iter->total_count) {
		return false;
	}
	iter->current_index++;
	return true;
}

/**
 * @brief Decode a possible_states entry from the iterator
 *
 * @param[in,out] iter   - Iterator previously initialized with
 *                         pldm_platform_state_sensor_pdr_possible_states_iter_init().
 * @param[out]    states - Caller-provided storage to receive decoded entry.
 *
 * @retval  0          - Success.
 * @retval -EINVAL     - Invalid input pointers.
 * @retval -EOVERFLOW  - Buffer too small for entry.
 */
int decode_pldm_platform_state_sensor_pdr_possible_states_from_iter(
	struct pldm_platform_state_sensor_pdr_possible_states_iter *iter,
	struct pldm_platform_state_sensor_possible_states *states);

/**
 * @struct pldm_platform_state_sensor_pdr_states_iter
 * @brief Iterator context for traversing the bitfield8_t states array within
 *        a possible_states entry of a State Sensor PDR
 *
 * This iterator provides safe traversal of the variable-length states[] array
 * contained within a single possible_states entry. Each bitfield8_t element
 * represents the possible state values (bits 0-7) for the corresponding State
 * Set, where a set bit indicates that state value is supported by the sensor.
 *
 * The iterator tracks:
 * - Current position and remaining bytes in the buffer (field)
 * - The total number of bitfield entries (total_count)
 * - The current iteration index
 */
struct pldm_platform_state_sensor_pdr_states_iter {
	struct variable_field field;
	uint8_t total_count;
	uint8_t current_index;
};

/**
 * @brief Initialize iterator over bitfield8_t states within a single
 *        possible_states entry of a State Sensor PDR.
 *
 * @param[in]  outer_iter - Outer iterator with current_states set by
 *                          decode_pldm_platform_state_sensor_pdr_possible_states_from_iter().
 * @param[out] rc         - Pointer to receive return code.
 *
 * @return Initialized iterator. On error, returns zeroed iterator and sets *rc:
 * @retval -EINVAL   - outer_iter is NULL.
 */
struct pldm_platform_state_sensor_pdr_states_iter
pldm_platform_state_sensor_pdr_states_iter_init(
	const struct pldm_platform_state_sensor_pdr_possible_states_iter
		*outer_iter,
	int *rc);

LIBPLDM_ITERATOR
bool pldm_platform_state_sensor_pdr_states_iter_end(
	const struct pldm_platform_state_sensor_pdr_states_iter *iter)
{
	return iter->current_index >= iter->total_count;
}

LIBPLDM_ITERATOR
bool pldm_platform_state_sensor_pdr_states_iter_next(
	struct pldm_platform_state_sensor_pdr_states_iter *iter)
{
	if (iter->current_index >= iter->total_count) {
		return false;
	}
	iter->current_index++;
	return true;
}

/**
 * @brief Decode next bitfield8_t entry from the states iterator
 *
 * @param[in,out] iter  - Iterator previously initialized with
 *                       pldm_platform_state_sensor_pdr_states_iter_init().
 * @param[out]    state - Caller-provided storage to receive current
 *                       bitfield8_t entry.
 *
 * @retval  0          - Success.
 * @retval -EINVAL     - Invalid input pointers.
 * @retval -EOVERFLOW  - Buffer too small for entry.
 */
int decode_pldm_platform_state_sensor_pdr_states_from_iter(
	struct pldm_platform_state_sensor_pdr_states_iter *iter,
	bitfield8_t *state);

/**
 * @brief Iterate over the bitfield8_t states within a possible_states entry
 *        of a State Sensor PDR
 *
 * @param[in] states A pointer to the possible_states entry
 * @param[out] bitfield An lvalue of type @ref "bitfield8_t" that receives the
 *                      current bitfield element
 * @param[out] rc An lvalue of type int that holds the status result of iteration
 *
 * @p rc is set to 0 on successful iteration. Otherwise, on error, @p rc is set to:
 * - -EINVAL if parameter values are invalid
 * - -EOVERFLOW if buffer bounds are exceeded
 *
 * The loop body is not executed if iterator initialization fails. After the loop
 * completes, check @p rc to determine if iteration was successful or if an error
 * occurred during traversal.
 */
#define foreach_pldm_platform_state_sensor_pdr_states(states, bitfield, rc)      \
	for (struct pldm_platform_state_sensor_pdr_states_iter bitfield##_iter = \
		     pldm_platform_state_sensor_pdr_states_iter_init(            \
			     &states##_iter, &(rc));                             \
	     !(rc) &&                                                            \
	     !pldm_platform_state_sensor_pdr_states_iter_end(                    \
		     &bitfield##_iter) &&                                        \
	     !((rc) = decode_pldm_platform_state_sensor_pdr_states_from_iter(    \
		       &bitfield##_iter, &(bitfield)));                          \
	     pldm_platform_state_sensor_pdr_states_iter_next(                    \
		     &bitfield##_iter))

/**
 * @brief Iterate over the possible_states entries in a State Sensor PDR
 *
 * @param[in] pdr Pointer to the State Sensor PDR wire data (const void *)
 * @param[in] pdr_size Total size in bytes of the PDR buffer pointed to by
 *                     @p pdr. Must be at least
 *                     PLDM_PLATFORM_STATE_SENSOR_PDR_MIN_LENGTH.
 * @param[out] states A pointer to possible_states entry
 * @param[out] rc An lvalue of type int that holds the status result of iteration
 *
 * @p rc is set to 0 on successful iteration. Otherwise, on error, @p rc is set to:
 * - -EINVAL if parameter values are invalid
 * - -EOVERFLOW if the PDR buffer is too small or buffer bounds are exceeded
 *
 * The loop body is not executed if iterator initialization fails. After the loop
 * completes, check @p rc to determine if iteration was successful or if an error
 * occurred during traversal.
 *
 * Example use of the macro is as follows:
 *
 * @code
 * struct pldm_platform_state_sensor_possible_states states;
 * int rc;
 *
 * foreach_pldm_platform_state_sensor_pdr_possible_states(pdr, pdr_size,
 *                                                        states, rc) {
 *     // Process states.state_set_id, states.possible_states_size
 *
 *     bitfield8_t bitfield;
 *     foreach_pldm_platform_state_sensor_pdr_states(states, bitfield, rc) {
 *         // Process bitfield.byte
 *     }
 *     if (rc) {
 *         return rc;
 *     }
 * }
 * if (rc) {
 *     return rc;
 * }
 * @endcode
 */
#define foreach_pldm_platform_state_sensor_pdr_possible_states(pdr, pdr_size,          \
							       states, rc)             \
	for (struct pldm_platform_state_sensor_pdr_possible_states_iter                \
		     states##_iter =                                                   \
			     pldm_platform_state_sensor_pdr_possible_states_iter_init( \
				     (pdr), (pdr_size), &(rc));                        \
	     !(rc) &&                                                                  \
	     !pldm_platform_state_sensor_pdr_possible_states_iter_end(                 \
		     &states##_iter) &&                                                \
	     !((rc) = decode_pldm_platform_state_sensor_pdr_possible_states_from_iter( \
		       &states##_iter, &(states)));                                    \
	     pldm_platform_state_sensor_pdr_possible_states_iter_next(                 \
		     &states##_iter))

#ifdef __cplusplus
}
#endif
