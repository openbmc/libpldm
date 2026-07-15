/* SPDX-License-Identifier: Apache-2.0 OR GPL-2.0-or-later */
#include "api.h"
#include "compiler.h"
#include "dsp/base.h"
#include "msgbuf.h"
#include <libpldm/base.h>
#include <libpldm/pldm_types.h>
#include <libpldm/rde.h>

#include "environ/errno.h"
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* A varstring's code unit is one byte for the single-byte formats and two for
 * the UTF-16 formats, per DSP0218 Table 2. */
static size_t rde_varstring_code_unit_size(uint8_t string_format)
{
	switch (string_format) {
	case PLDM_RDE_VARSTRING_UTF_16:
	case PLDM_RDE_VARSTRING_UTF_16LE:
	case PLDM_RDE_VARSTRING_UTF_16BE:
		return 2;
	default:
		return 1;
	}
}

/* A varstring is well formed per DSP0218 Table 2: stringFormat names a defined
 * format, and stringData is NULL-terminated with a length that counts the
 * terminator, holds whole code units, and fits the uint8 stringLengthBytes
 * wire field. */
static bool rde_varstring_valid(const struct pldm_rde_varstring *varstring)
{
	const uint8_t *tail;
	size_t unit;

	if (varstring->string_format > PLDM_RDE_VARSTRING_MAX) {
		return false;
	}

	unit = rde_varstring_code_unit_size(varstring->string_format);
	if (varstring->string_data.ptr == NULL ||
	    varstring->string_data.length < unit ||
	    varstring->string_data.length > UINT8_MAX ||
	    varstring->string_data.length % unit != 0) {
		return false;
	}

	/* The trailing code unit is the NULL terminator; checking its first
	 * and last byte covers both widths. */
	tail = varstring->string_data.ptr + varstring->string_data.length -
	       unit;
	return tail[0] == '\0' && tail[unit - 1] == '\0';
}

/* Encode a response carrying only the completion code, which each command's
 * own clause in DSP0218 states its non-SUCCESS response reduces to. The caller
 * emits the PLDM header first. */
static int encode_rde_cc_only_resp(struct pldm_msg *msg,
				   uint8_t completion_code,
				   size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	rc = pldm_msgbuf_init_errno(buf, sizeof(completion_code), msg->payload,
				    *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, completion_code);
	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_negotiate_redfish_parameters_req(
	uint8_t instance_id,
	const struct pldm_rde_negotiate_redfish_parameters_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (req->mc_concurrency_support == 0) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(
		PLDM_REQUEST, instance_id, PLDM_RDE,
		PLDM_RDE_CMD_NEGOTIATE_REDFISH_PARAMETERS, msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->mc_concurrency_support);
	pldm_msgbuf_insert(buf, req->mc_feature_support.value);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_negotiate_redfish_parameters_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_negotiate_redfish_parameters_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES,
		msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->mc_concurrency_support);
	pldm_msgbuf_extract(buf, req->mc_feature_support.value);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* A zero concurrency value is invalid per DSP0218 Table 52. */
	if (req->mc_concurrency_support == 0) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_negotiate_redfish_parameters_resp(
	uint8_t instance_id,
	const struct pldm_rde_negotiate_redfish_parameters_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(
		PLDM_RESPONSE, instance_id, PLDM_RDE,
		PLDM_RDE_CMD_NEGOTIATE_REDFISH_PARAMETERS, msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	if (resp->device_concurrency_support == 0) {
		return -EINVAL;
	}
	if (!rde_varstring_valid(&resp->provider_name)) {
		return -EINVAL;
	}

	/* RESP_MIN_BYTES already budgets the mandatory NULL terminator, which
	 * string_data.length also counts, so add only the bytes beyond it. */
	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES -
			1 + resp->provider_name.string_data.length,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->device_concurrency_support);
	pldm_msgbuf_insert(buf, resp->device_capabilities_flags.byte);
	pldm_msgbuf_insert(buf, resp->device_feature_support.value);
	pldm_msgbuf_insert(buf, resp->device_configuration_signature);
	pldm_msgbuf_insert(buf, resp->provider_name.string_format);
	pldm_msgbuf_insert_uint8(
		buf, (uint8_t)resp->provider_name.string_data.length);
	rc = pldm_msgbuf_insert_array_uint8(
		buf, resp->provider_name.string_data.length,
		resp->provider_name.string_data.ptr,
		resp->provider_name.string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_negotiate_redfish_parameters_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_negotiate_redfish_parameters_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES,
		msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf, resp->device_concurrency_support);
	pldm_msgbuf_extract(buf, resp->device_capabilities_flags.byte);
	pldm_msgbuf_extract(buf, resp->device_feature_support.value);
	pldm_msgbuf_extract(buf, resp->device_configuration_signature);
	pldm_msgbuf_extract(buf, resp->provider_name.string_format);
	rc = pldm_msgbuf_extract_uint8_to_size(
		buf, resp->provider_name.string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	resp->provider_name.string_data.ptr = NULL;
	rc = pldm_msgbuf_span_required(
		buf, resp->provider_name.string_data.length,
		(const void **)&resp->provider_name.string_data.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* DeviceConcurrencySupport must be non-zero per DSP0218 Table 52. */
	if (resp->device_concurrency_support == 0) {
		return -EPROTO;
	}
	if (!rde_varstring_valid(&resp->provider_name)) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_negotiate_medium_parameters_req(
	uint8_t instance_id,
	const struct pldm_rde_negotiate_medium_parameters_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (req->mc_maximum_transfer_chunk_size_bytes <
	    PLDM_RDE_MIN_TRANSFER_SIZE_BYTES) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(
		PLDM_REQUEST, instance_id, PLDM_RDE,
		PLDM_RDE_CMD_NEGOTIATE_MEDIUM_PARAMETERS, msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->mc_maximum_transfer_chunk_size_bytes);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_negotiate_medium_parameters_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_negotiate_medium_parameters_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES,
		msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->mc_maximum_transfer_chunk_size_bytes);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* The MC must support a transfer size of at least
	 * PLDM_RDE_MIN_TRANSFER_SIZE_BYTES per DSP0218 Table 53. */
	if (req->mc_maximum_transfer_chunk_size_bytes <
	    PLDM_RDE_MIN_TRANSFER_SIZE_BYTES) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_negotiate_medium_parameters_resp(
	uint8_t instance_id,
	const struct pldm_rde_negotiate_medium_parameters_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	/* Validate before writing the header so -EINVAL leaves msg
	 * untouched, matching the request encoder. Error responses skip the
	 * check as they carry only the completion code.
	 */
	if (resp->completion_code == PLDM_SUCCESS &&
	    resp->device_maximum_transfer_chunk_size_bytes <
		    PLDM_RDE_MIN_TRANSFER_SIZE_BYTES) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(
		PLDM_RESPONSE, instance_id, PLDM_RDE,
		PLDM_RDE_CMD_NEGOTIATE_MEDIUM_PARAMETERS, msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->device_maximum_transfer_chunk_size_bytes);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_negotiate_medium_parameters_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_negotiate_medium_parameters_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES,
		msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf,
			    resp->device_maximum_transfer_chunk_size_bytes);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* The RDE Device must support a transfer size of at least
	 * PLDM_RDE_MIN_TRANSFER_SIZE_BYTES per DSP0218 Table 53. */
	if (resp->device_maximum_transfer_chunk_size_bytes <
	    PLDM_RDE_MIN_TRANSFER_SIZE_BYTES) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_get_schema_dictionary_req(
	uint8_t instance_id,
	const struct pldm_rde_get_schema_dictionary_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (req->requested_schema_class > PLDM_RDE_SCHEMA_CLASS_MAX) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_GET_SCHEMA_DICTIONARY,
					   msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->resource_id);
	pldm_msgbuf_insert(buf, req->requested_schema_class);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_get_schema_dictionary_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_get_schema_dictionary_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->resource_id);
	pldm_msgbuf_extract(buf, req->requested_schema_class);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* RequestedSchemaClass must be a defined schemaClass per DSP0218
	 * Table 3. */
	if (req->requested_schema_class > PLDM_RDE_SCHEMA_CLASS_MAX) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_get_schema_dictionary_resp(
	uint8_t instance_id,
	const struct pldm_rde_get_schema_dictionary_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_GET_SCHEMA_DICTIONARY,
					   msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->dictionary_format);
	pldm_msgbuf_insert(buf, resp->transfer_handle);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_get_schema_dictionary_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_get_schema_dictionary_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf, resp->dictionary_format);
	pldm_msgbuf_extract(buf, resp->transfer_handle);

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_varstring_from_iter(struct pldm_rde_varstring_iter *iter,
					struct pldm_rde_varstring *varstring)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (iter == NULL || iter->field.ptr == NULL || varstring == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_VARSTRING_HEADER_BYTES,
				    iter->field.ptr, iter->field.length);
	if (rc) {
		return rc;
	}

	pldm_msgbuf_extract(buf, varstring->string_format);
	rc = pldm_msgbuf_extract_uint8_to_size(buf,
					       varstring->string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	varstring->string_data.ptr = NULL;
	rc = pldm_msgbuf_span_required(
		buf, varstring->string_data.length,
		(const void **)&varstring->string_data.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}
	iter->field.ptr = NULL;
	iter->field.length = 0;
	if (iter->count == 1) {
		/* The last entry hands no tail back, so the span must have been
		 * consumed exactly; see the API documentation in rde.h.
		 */
		rc = pldm_msgbuf_complete_consumed(buf);
	} else {
		pldm_msgbuf_span_remaining(buf, (const void **)&iter->field.ptr,
					   &iter->field.length);
		rc = pldm_msgbuf_complete(buf);
	}
	if (rc) {
		return rc;
	}

	if (!rde_varstring_valid(varstring)) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_get_schema_uri_req(
	uint8_t instance_id, const struct pldm_rde_get_schema_uri_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (req->requested_schema_class > PLDM_RDE_SCHEMA_CLASS_MAX) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_GET_SCHEMA_URI, msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->resource_id);
	pldm_msgbuf_insert(buf, req->requested_schema_class);
	pldm_msgbuf_insert(buf, req->oem_extension_number);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_get_schema_uri_req(const struct pldm_msg *msg,
				       size_t payload_length,
				       struct pldm_rde_get_schema_uri_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->resource_id);
	pldm_msgbuf_extract(buf, req->requested_schema_class);
	pldm_msgbuf_extract(buf, req->oem_extension_number);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* RequestedSchemaClass must be a defined schemaClass per DSP0218
	 * Table 3. */
	if (req->requested_schema_class > PLDM_RDE_SCHEMA_CLASS_MAX) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_get_schema_uri_resp(
	uint8_t instance_id, const struct pldm_rde_get_schema_uri_resp *resp,
	const struct pldm_rde_varstring *uris, struct pldm_msg *msg,
	size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	size_t needed;
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_GET_SCHEMA_URI, msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	/* StringFragmentCount must be non-zero per DSP0218 Table 55. */
	if (resp->string_fragment_count == 0 || uris == NULL) {
		return -EINVAL;
	}

	needed = PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES;
	for (uint8_t i = 0; i < resp->string_fragment_count; i++) {
		if (!rde_varstring_valid(&uris[i])) {
			return -EINVAL;
		}
		needed += (size_t)PLDM_RDE_VARSTRING_HEADER_BYTES +
			  uris[i].string_data.length;
	}

	rc = pldm_msgbuf_init_errno(buf, needed, msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->string_fragment_count);

	for (uint8_t i = 0; i < resp->string_fragment_count; i++) {
		pldm_msgbuf_insert(buf, uris[i].string_format);
		pldm_msgbuf_insert_uint8(buf,
					 (uint8_t)uris[i].string_data.length);
		rc = pldm_msgbuf_insert_array_uint8(buf,
						    uris[i].string_data.length,
						    uris[i].string_data.ptr,
						    uris[i].string_data.length);
		if (rc) {
			return pldm_msgbuf_discard(buf, rc);
		}
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_get_schema_uri_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_get_schema_uri_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	const void *remaining = NULL;
	size_t remaining_length = 0;
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	/* Leave the fragment span empty so the error and short paths are safe
	 * to iterate. */
	resp->fragments.ptr = NULL;
	resp->fragments.length = 0;
	resp->string_fragment_count = 0;

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	/* count > 0 guarantees at least one fragment, so a success response is
	 * at least the fixed fields plus one varstring header and its NULL
	 * terminator. */
	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_GET_SCHEMA_URI_RESP_MIN_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf, resp->string_fragment_count);

	rc = pldm_msgbuf_span_remaining(buf, &remaining, &remaining_length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	rc = pldm_msgbuf_complete(buf);
	if (rc) {
		return rc;
	}

	/* StringFragmentCount must be non-zero per DSP0218 Table 55. The
	 * fragment bytes are validated lazily as the fragments are walked. */
	if (resp->string_fragment_count == 0) {
		return -EPROTO;
	}
	resp->fragments.ptr = remaining;
	resp->fragments.length = remaining_length;
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_get_resource_etag_req(
	uint8_t instance_id, const struct pldm_rde_get_resource_etag_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_GET_RESOURCE_ETAG, msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->resource_id);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_get_resource_etag_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_get_resource_etag_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->resource_id);

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_get_resource_etag_resp(
	uint8_t instance_id, const struct pldm_rde_get_resource_etag_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_GET_RESOURCE_ETAG, msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	if (!rde_varstring_valid(&resp->etag)) {
		return -EINVAL;
	}

	/* RESP_MIN_BYTES already budgets the mandatory NULL terminator, which
	 * string_data.length also counts, so add only the bytes beyond it. */
	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_GET_RESOURCE_ETAG_RESP_MIN_BYTES - 1 +
			resp->etag.string_data.length,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->etag.string_format);
	pldm_msgbuf_insert_uint8(buf, (uint8_t)resp->etag.string_data.length);
	rc = pldm_msgbuf_insert_array_uint8(buf, resp->etag.string_data.length,
					    resp->etag.string_data.ptr,
					    resp->etag.string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_get_resource_etag_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_get_resource_etag_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_GET_RESOURCE_ETAG_RESP_MIN_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf, resp->etag.string_format);
	rc = pldm_msgbuf_extract_uint8_to_size(buf,
					       resp->etag.string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	resp->etag.string_data.ptr = NULL;
	rc = pldm_msgbuf_span_required(
		buf, resp->etag.string_data.length,
		(const void **)&resp->etag.string_data.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	if (!rde_varstring_valid(&resp->etag)) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_init_req(
	uint8_t instance_id, const struct pldm_rde_operation_init_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (req->operation_type > PLDM_RDE_OPERATION_TYPE_MAX) {
		return -EINVAL;
	}
	if (req->operation_locator.length > UINT8_MAX) {
		return -EINVAL;
	}
	if (req->operation_locator.length > 0 &&
	    req->operation_locator.ptr == NULL) {
		return -EINVAL;
	}
	if (req->request_payload.length > 0 &&
	    req->request_payload.ptr == NULL) {
		return -EINVAL;
	}
	/* RequestPayloadLength is a uint32 on the wire; the guard is a no-op
	 * where size_t cannot exceed it. */
#if SIZE_MAX > UINT32_MAX
	if (req->request_payload.length > UINT32_MAX) {
		return -EINVAL;
	}
#endif

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_INIT,
					   msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_OPERATION_INIT_REQ_FIXED_BYTES +
			req->operation_locator.length +
			req->request_payload.length,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->resource_id);
	pldm_msgbuf_insert(buf, req->operation_id);
	pldm_msgbuf_insert(buf, req->operation_type);
	pldm_msgbuf_insert(buf, req->operation_flags.byte);
	pldm_msgbuf_insert(buf, req->send_data_transfer_handle);
	pldm_msgbuf_insert_uint8(buf, (uint8_t)req->operation_locator.length);
	pldm_msgbuf_insert_uint32(buf, (uint32_t)req->request_payload.length);

	if (req->operation_locator.length > 0) {
		rc = pldm_msgbuf_insert_array_uint8(
			buf, req->operation_locator.length,
			req->operation_locator.ptr,
			req->operation_locator.length);
		if (rc) {
			return pldm_msgbuf_discard(buf, rc);
		}
	}
	if (req->request_payload.length > 0) {
		rc = pldm_msgbuf_insert_array_uint8(
			buf, req->request_payload.length,
			req->request_payload.ptr, req->request_payload.length);
		if (rc) {
			return pldm_msgbuf_discard(buf, rc);
		}
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_init_req(const struct pldm_msg *msg,
				       size_t payload_length,
				       struct pldm_rde_operation_init_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_OPERATION_INIT_REQ_FIXED_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->resource_id);
	pldm_msgbuf_extract(buf, req->operation_id);
	pldm_msgbuf_extract(buf, req->operation_type);
	pldm_msgbuf_extract(buf, req->operation_flags.byte);
	pldm_msgbuf_extract(buf, req->send_data_transfer_handle);
	rc = pldm_msgbuf_extract_uint8_to_size(buf,
					       req->operation_locator.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}
	rc = pldm_msgbuf_extract_uint32_to_size(buf,
						req->request_payload.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	req->operation_locator.ptr = NULL;
	rc = pldm_msgbuf_span_required(
		buf, req->operation_locator.length,
		(const void **)&req->operation_locator.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	req->request_payload.ptr = NULL;
	rc = pldm_msgbuf_span_required(
		buf, req->request_payload.length,
		(const void **)&req->request_payload.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	/* OperationType must be a defined operation per DSP0218 Table 64. */
	if (req->operation_type > PLDM_RDE_OPERATION_TYPE_MAX) {
		return -EPROTO;
	}
	return 0;
}

/* Encode the RDEOperationInit/RDEOperationStatus response body, which is
 * byte-identical for both commands per DSP0218 Table 68. The caller emits the
 * PLDM header for its own command code first. Both commands return every
 * Response Data field even with a non-SUCCESS completion code (DSP0218
 * 12.1, 12.5), so no completion code reaches a shorter encoding. Parameters
 * are decomposed so the helper privileges neither command's response struct.
 */
static int encode_rde_operation_resp_body(
	struct pldm_msg *msg, uint8_t completion_code, uint8_t operation_status,
	uint8_t completion_percentage, uint32_t completion_time_seconds,
	uint8_t operation_execution_flags, uint32_t result_transfer_handle,
	uint8_t permission_flags, const struct pldm_rde_varstring *etag,
	const struct variable_field *response_payload, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	/* OperationStatus must be a defined status per DSP0218 Table 64. */
	if (operation_status > PLDM_RDE_OPERATION_STATUS_MAX) {
		return -EINVAL;
	}
	if (!rde_varstring_valid(etag)) {
		return -EINVAL;
	}
	if (response_payload->length > 0 && response_payload->ptr == NULL) {
		return -EINVAL;
	}
	/* ResponsePayloadLength is a uint32 on the wire; the guard is a no-op
	 * where size_t cannot exceed it. */
#if SIZE_MAX > UINT32_MAX
	if (response_payload->length > UINT32_MAX) {
		return -EINVAL;
	}
#endif

	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES +
			PLDM_RDE_VARSTRING_HEADER_BYTES +
			etag->string_data.length + response_payload->length,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, completion_code);
	pldm_msgbuf_insert(buf, operation_status);
	pldm_msgbuf_insert(buf, completion_percentage);
	pldm_msgbuf_insert(buf, completion_time_seconds);
	pldm_msgbuf_insert(buf, operation_execution_flags);
	pldm_msgbuf_insert(buf, result_transfer_handle);
	pldm_msgbuf_insert(buf, permission_flags);
	pldm_msgbuf_insert_uint32(buf, (uint32_t)response_payload->length);
	pldm_msgbuf_insert(buf, etag->string_format);
	pldm_msgbuf_insert_uint8(buf, (uint8_t)etag->string_data.length);
	rc = pldm_msgbuf_insert_array_uint8(buf, etag->string_data.length,
					    etag->string_data.ptr,
					    etag->string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}
	if (response_payload->length > 0) {
		rc = pldm_msgbuf_insert_array_uint8(buf,
						    response_payload->length,
						    response_payload->ptr,
						    response_payload->length);
		if (rc) {
			return pldm_msgbuf_discard(buf, rc);
		}
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

/* Decode the RDEOperationInit/RDEOperationStatus response body. Both commands
 * return every Response Data field even with a non-SUCCESS completion code
 * (DSP0218 12.1, 12.5), so the completion code does not shorten the frame.
 * See encode_rde_operation_resp_body. */
static int decode_rde_operation_resp_body(
	const struct pldm_msg *msg, size_t payload_length,
	uint8_t *completion_code, uint8_t *operation_status,
	uint8_t *completion_percentage, uint32_t *completion_time_seconds,
	uint8_t *operation_execution_flags, uint32_t *result_transfer_handle,
	uint8_t *permission_flags, struct pldm_rde_varstring *etag,
	struct variable_field *response_payload)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	/* The response always carries a NULL-terminated ETag varstring, so the
	 * floor budgets it beyond the fixed prefix. */
	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract_p(buf, completion_code);
	pldm_msgbuf_extract_p(buf, operation_status);
	pldm_msgbuf_extract_p(buf, completion_percentage);
	pldm_msgbuf_extract_p(buf, completion_time_seconds);
	pldm_msgbuf_extract_p(buf, operation_execution_flags);
	pldm_msgbuf_extract_p(buf, result_transfer_handle);
	pldm_msgbuf_extract_p(buf, permission_flags);
	rc = pldm_msgbuf_extract_uint32_to_size(buf, response_payload->length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}
	pldm_msgbuf_extract(buf, etag->string_format);
	rc = pldm_msgbuf_extract_uint8_to_size(buf, etag->string_data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	etag->string_data.ptr = NULL;
	rc = pldm_msgbuf_span_required(buf, etag->string_data.length,
				       (const void **)&etag->string_data.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	response_payload->ptr = NULL;
	rc = pldm_msgbuf_span_required(buf, response_payload->length,
				       (const void **)&response_payload->ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	if (!rde_varstring_valid(etag)) {
		return -EPROTO;
	}
	/* OperationStatus must be a defined status per DSP0218 Table 64. */
	if (*operation_status > PLDM_RDE_OPERATION_STATUS_MAX) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_init_resp(
	uint8_t instance_id, const struct pldm_rde_operation_init_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_INIT,
					   msg);
	if (rc) {
		return rc;
	}

	/* Every Response Data field is emitted even for a non-SUCCESS
	 * completion code, per DSP0218 12.1. */
	return encode_rde_operation_resp_body(
		msg, resp->completion_code, resp->operation_status,
		resp->completion_percentage, resp->completion_time_seconds,
		resp->operation_execution_flags.byte,
		resp->result_transfer_handle, resp->permission_flags.byte,
		&resp->etag, &resp->response_payload, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_init_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_operation_init_resp *resp)
{
	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	/* Every Response Data field is present even for a non-SUCCESS
	 * completion code, per DSP0218 12.1, so the completion code is
	 * extracted with the rest of the body rather than short-circuiting
	 * the decode. */
	return decode_rde_operation_resp_body(
		msg, payload_length, &resp->completion_code,
		&resp->operation_status, &resp->completion_percentage,
		&resp->completion_time_seconds,
		&resp->operation_execution_flags.byte,
		&resp->result_transfer_handle, &resp->permission_flags.byte,
		&resp->etag, &resp->response_payload);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_complete_req(
	uint8_t instance_id, const struct pldm_rde_operation_complete_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_COMPLETE,
					   msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->resource_id);
	pldm_msgbuf_insert(buf, req->operation_id);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_complete_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_operation_complete_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->resource_id);
	pldm_msgbuf_extract(buf, req->operation_id);

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_complete_resp(
	uint8_t instance_id,
	const struct pldm_rde_operation_complete_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_COMPLETE,
					   msg);
	if (rc) {
		return rc;
	}

	/* The response carries only the completion code per DSP0218 Table 67. */
	return encode_rde_cc_only_resp(msg, resp->completion_code,
				       payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_complete_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_operation_complete_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_status_req(
	uint8_t instance_id, const struct pldm_rde_operation_status_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_STATUS,
					   msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_OPERATION_STATUS_REQ_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->resource_id);
	pldm_msgbuf_insert(buf, req->operation_id);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_status_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_operation_status_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_OPERATION_STATUS_REQ_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->resource_id);
	pldm_msgbuf_extract(buf, req->operation_id);

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_status_resp(
	uint8_t instance_id, const struct pldm_rde_operation_status_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_STATUS,
					   msg);
	if (rc) {
		return rc;
	}

	/* Every Response Data field is emitted even for a non-SUCCESS
	 * completion code, per DSP0218 12.5. */
	return encode_rde_operation_resp_body(
		msg, resp->completion_code, resp->operation_status,
		resp->completion_percentage, resp->completion_time_seconds,
		resp->operation_execution_flags.byte,
		resp->result_transfer_handle, resp->permission_flags.byte,
		&resp->etag, &resp->response_payload, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_status_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_operation_status_resp *resp)
{
	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	/* Every Response Data field is present even for a non-SUCCESS
	 * completion code, per DSP0218 12.5, so the completion code is
	 * extracted with the rest of the body rather than short-circuiting
	 * the decode. */
	return decode_rde_operation_resp_body(
		msg, payload_length, &resp->completion_code,
		&resp->operation_status, &resp->completion_percentage,
		&resp->completion_time_seconds,
		&resp->operation_execution_flags.byte,
		&resp->result_transfer_handle, &resp->permission_flags.byte,
		&resp->etag, &resp->response_payload);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_enumerate_req(uint8_t instance_id,
					    struct pldm_msg *msg,
					    size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_ENUMERATE,
					   msg);
	if (rc) {
		return rc;
	}

	/* The request carries no parameters. */
	rc = pldm_msgbuf_init_errno(buf, 0, msg->payload, *payload_length);
	if (rc) {
		return rc;
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_enumerate_req(const struct pldm_msg *msg,
					    size_t payload_length)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL) {
		return -EINVAL;
	}

	/* The request carries no parameters, so the payload must be empty. */
	rc = pldm_msgbuf_init_errno(buf, 0, msg->payload, payload_length);
	if (rc) {
		return rc;
	}

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_op_entry_from_iter(
	struct pldm_rde_operation_enumerate_iter *iter,
	struct pldm_rde_op_entry *entry)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	const void *tail = NULL;
	size_t tail_len = 0;
	int rc;

	if (iter == NULL || iter->field.ptr == NULL || entry == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES,
				    iter->field.ptr, iter->field.length);
	if (rc) {
		return rc;
	}

	pldm_msgbuf_extract(buf, entry->resource_id);
	pldm_msgbuf_extract(buf, entry->operation_id);
	pldm_msgbuf_extract(buf, entry->operation_type);

	pldm_msgbuf_span_remaining(buf, &tail, &tail_len);

	rc = pldm_msgbuf_complete(buf);
	if (rc) {
		return rc;
	}

	/* OperationType must be a defined operation per DSP0218 Table 64. */
	if (entry->operation_type > PLDM_RDE_OPERATION_TYPE_MAX) {
		return -EPROTO;
	}

	/* Advance only on success, so a failed decode leaves the iterator as
	 * the caller passed it.
	 */
	iter->field.ptr = tail;
	iter->field.length = tail_len;
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_operation_enumerate_resp(
	uint8_t instance_id,
	const struct pldm_rde_operation_enumerate_resp *resp,
	const struct pldm_rde_op_entry *operations, struct pldm_msg *msg,
	size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_OPERATION_ENUMERATE,
					   msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	if (resp->operation_count > 0 && operations == NULL) {
		return -EINVAL;
	}
	for (uint16_t i = 0; i < resp->operation_count; i++) {
		if (operations[i].operation_type >
		    PLDM_RDE_OPERATION_TYPE_MAX) {
			return -EINVAL;
		}
	}

	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES +
			(size_t)resp->operation_count *
				PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->operation_count);

	for (uint16_t i = 0; i < resp->operation_count; i++) {
		pldm_msgbuf_insert(buf, operations[i].resource_id);
		pldm_msgbuf_insert(buf, operations[i].operation_id);
		pldm_msgbuf_insert(buf, operations[i].operation_type);
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_operation_enumerate_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_operation_enumerate_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	const void *remaining = NULL;
	size_t remaining_length = 0;
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	/* Leave the entries empty so the error and short paths are safe to
	 * iterate. */
	resp->entries.ptr = NULL;
	resp->entries.length = 0;
	resp->operation_count = 0;

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	rc = pldm_msgbuf_init_errno(
		buf, PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES,
		msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf, resp->operation_count);

	rc = pldm_msgbuf_span_remaining(buf, &remaining, &remaining_length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	rc = pldm_msgbuf_complete(buf);
	if (rc) {
		return rc;
	}

	/* Every entry is a fixed PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES, so
	 * the trailing bytes must hold exactly operation_count of them. */
	if (remaining_length !=
	    (size_t)resp->operation_count *
		    PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES) {
		return -EBADMSG;
	}

	resp->entries.ptr = remaining;
	resp->entries.length = remaining_length;
	return 0;
}

/* A multipart transfer appends a 32-bit data integrity checksum only on the
 * final chunk, indicated by a transfer flag of END or START_AND_END per
 * DSP0218 Tables 71 and 72. Shared by RDEMultipartSend and
 * RDEMultipartReceive. */
static bool pldm_rde_transfer_flag_has_checksum(uint8_t transfer_flag)
{
	return transfer_flag == PLDM_RDE_TRANSFER_FLAG_END ||
	       transfer_flag == PLDM_RDE_TRANSFER_FLAG_START_AND_END;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_multipart_send_req(
	uint8_t instance_id, const struct pldm_rde_multipart_send_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	bool has_checksum;
	size_t checksum_size;
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (req->transfer_flag > PLDM_RDE_TRANSFER_FLAG_MAX) {
		return -EINVAL;
	}
	if (req->data.length > 0 && req->data.ptr == NULL) {
		return -EINVAL;
	}
	has_checksum = pldm_rde_transfer_flag_has_checksum(req->transfer_flag);
	checksum_size = has_checksum ? sizeof(req->data_integrity_checksum) : 0;
	/* DataLengthBytes (data plus the trailing checksum) is a uint32 on the
	 * wire; the guard is a no-op where size_t cannot exceed it. */
#if SIZE_MAX > UINT32_MAX
	if (req->data.length > (size_t)UINT32_MAX - checksum_size) {
		return -EINVAL;
	}
#endif

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_MULTIPART_SEND,
					   msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES +
			req->data.length + checksum_size,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->data_transfer_handle);
	pldm_msgbuf_insert(buf, req->operation_id);
	pldm_msgbuf_insert(buf, req->transfer_flag);
	pldm_msgbuf_insert(buf, req->next_data_transfer_handle);
	/* DataLengthBytes counts the data plus the trailing checksum, if any. */
	pldm_msgbuf_insert_uint32(buf,
				  (uint32_t)(req->data.length + checksum_size));

	if (req->data.length > 0) {
		rc = pldm_msgbuf_insert_array_uint8(
			buf, req->data.length, req->data.ptr, req->data.length);
		if (rc) {
			return pldm_msgbuf_discard(buf, rc);
		}
	}
	if (has_checksum) {
		pldm_msgbuf_insert(buf, req->data_integrity_checksum);
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_multipart_send_req(const struct pldm_msg *msg,
				       size_t payload_length,
				       struct pldm_rde_multipart_send_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	size_t checksum_size;
	bool has_checksum;
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->data_transfer_handle);
	pldm_msgbuf_extract(buf, req->operation_id);
	pldm_msgbuf_extract(buf, req->transfer_flag);
	pldm_msgbuf_extract(buf, req->next_data_transfer_handle);
	/* data.length receives the on-wire DataLengthBytes, which counts the
	 * data plus any trailing checksum; it is reduced to the data length
	 * once the checksum size is known. */
	rc = pldm_msgbuf_extract_uint32_to_size(buf, req->data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	/* TransferFlag governs whether a trailing checksum is present, so it
	 * must be valid before the data span can be sized. */
	if (req->transfer_flag > PLDM_RDE_TRANSFER_FLAG_MAX) {
		return pldm_msgbuf_discard(buf, -EPROTO);
	}
	has_checksum = pldm_rde_transfer_flag_has_checksum(req->transfer_flag);
	checksum_size = has_checksum ? sizeof(req->data_integrity_checksum) : 0;
	if (req->data.length < checksum_size) {
		return pldm_msgbuf_discard(buf, -EBADMSG);
	}
	req->data.length -= checksum_size;

	req->data.ptr = NULL;
	rc = pldm_msgbuf_span_required(buf, req->data.length,
				       (const void **)&req->data.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	if (has_checksum) {
		pldm_msgbuf_extract(buf, req->data_integrity_checksum);
	} else {
		req->data_integrity_checksum = 0;
	}

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_multipart_send_resp(
	uint8_t instance_id, const struct pldm_rde_multipart_send_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_MULTIPART_SEND,
					   msg);
	if (rc) {
		return rc;
	}

	/* Every non-SUCCESS completion code carries only the completion code
	 * except ERROR_BAD_CHECKSUM, which still reports transfer_operation so
	 * the RDE Device may request a restart per DSP0218 Table 71. */
	if (resp->completion_code != PLDM_SUCCESS &&
	    resp->completion_code != PLDM_RDE_CC_ERROR_BAD_CHECKSUM) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	if (resp->transfer_operation > PLDM_RDE_TRANSFER_OPERATION_MAX) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_MULTIPART_SEND_RESP_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->transfer_operation);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_multipart_send_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_multipart_send_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, sizeof(resp->completion_code),
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);

	/* A non-SUCCESS response other than ERROR_BAD_CHECKSUM carries only the
	 * completion code. */
	if (resp->completion_code != PLDM_SUCCESS &&
	    resp->completion_code != PLDM_RDE_CC_ERROR_BAD_CHECKSUM) {
		resp->transfer_operation = 0;
		return pldm_msgbuf_discard(buf, 0);
	}

	pldm_msgbuf_extract(buf, resp->transfer_operation);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	if (resp->transfer_operation > PLDM_RDE_TRANSFER_OPERATION_MAX) {
		return -EPROTO;
	}
	return 0;
}

/* A receive request carries only these three operations per DSP0218 Table 72;
 * COMPLETE is a response-only value the enum also holds (Table 71), so the
 * accepted values are named rather than bounded. */
static bool rde_multipart_receive_operation_valid(uint8_t transfer_operation)
{
	switch (transfer_operation) {
	case PLDM_RDE_TRANSFER_OPERATION_FIRST_PART:
	case PLDM_RDE_TRANSFER_OPERATION_NEXT_PART:
	case PLDM_RDE_TRANSFER_OPERATION_ABORT:
		return true;
	default:
		return false;
	}
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_multipart_receive_req(
	uint8_t instance_id, const struct pldm_rde_multipart_receive_req *req,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL || payload_length == NULL) {
		return -EINVAL;
	}
	if (!rde_multipart_receive_operation_valid(req->transfer_operation)) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_REQUEST, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_MULTIPART_RECEIVE,
					   msg);
	if (rc) {
		return rc;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES,
				    msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, req->data_transfer_handle);
	pldm_msgbuf_insert(buf, req->operation_id);
	pldm_msgbuf_insert(buf, req->transfer_operation);

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_multipart_receive_req(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_multipart_receive_req *req)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || req == NULL) {
		return -EINVAL;
	}

	rc = pldm_msgbuf_init_errno(buf, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, req->data_transfer_handle);
	pldm_msgbuf_extract(buf, req->operation_id);
	pldm_msgbuf_extract(buf, req->transfer_operation);

	rc = pldm_msgbuf_complete_consumed(buf);
	if (rc) {
		return rc;
	}

	if (!rde_multipart_receive_operation_valid(req->transfer_operation)) {
		return -EPROTO;
	}
	return 0;
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_multipart_receive_resp(
	uint8_t instance_id, const struct pldm_rde_multipart_receive_resp *resp,
	struct pldm_msg *msg, size_t *payload_length)
{
	PLDM_MSGBUF_RW_DEFINE_P(buf);
	bool has_checksum;
	size_t checksum_size;
	int rc;

	if (msg == NULL || resp == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	/* Validate before writing the header so -EINVAL leaves msg untouched,
	 * matching the request encoder. Error responses skip the checks as
	 * they carry only the completion code.
	 */
	has_checksum = pldm_rde_transfer_flag_has_checksum(resp->transfer_flag);
	checksum_size = has_checksum ? sizeof(resp->data_integrity_checksum) :
				       0;
	if (resp->completion_code == PLDM_SUCCESS) {
		if (resp->transfer_flag > PLDM_RDE_TRANSFER_FLAG_MAX) {
			return -EINVAL;
		}
		if (resp->data.length > 0 && resp->data.ptr == NULL) {
			return -EINVAL;
		}
		/* DataLengthBytes (data plus the trailing checksum) is a
		 * uint32 on the wire; the guard is a no-op where size_t
		 * cannot exceed it. */
#if SIZE_MAX > UINT32_MAX
		if (resp->data.length > (size_t)UINT32_MAX - checksum_size) {
			return -EINVAL;
		}
#endif
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_MULTIPART_RECEIVE,
					   msg);
	if (rc) {
		return rc;
	}

	/* An error response carries only the completion code. */
	if (resp->completion_code != PLDM_SUCCESS) {
		return encode_rde_cc_only_resp(msg, resp->completion_code,
					       payload_length);
	}

	rc = pldm_msgbuf_init_errno(
		buf,
		(size_t)PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES +
			resp->data.length + checksum_size,
		msg->payload, *payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_insert(buf, resp->completion_code);
	pldm_msgbuf_insert(buf, resp->transfer_flag);
	pldm_msgbuf_insert(buf, resp->next_data_transfer_handle);
	/* DataLengthBytes counts the data plus the trailing checksum, if any. */
	pldm_msgbuf_insert_uint32(
		buf, (uint32_t)(resp->data.length + checksum_size));

	if (resp->data.length > 0) {
		rc = pldm_msgbuf_insert_array_uint8(buf, resp->data.length,
						    resp->data.ptr,
						    resp->data.length);
		if (rc) {
			return pldm_msgbuf_discard(buf, rc);
		}
	}
	if (has_checksum) {
		pldm_msgbuf_insert(buf, resp->data_integrity_checksum);
	}

	return pldm_msgbuf_complete_used(buf, *payload_length, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_multipart_receive_resp(
	const struct pldm_msg *msg, size_t payload_length,
	struct pldm_rde_multipart_receive_resp *resp)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	size_t checksum_size;
	bool has_checksum;
	int rc;

	if (msg == NULL || resp == NULL) {
		return -EINVAL;
	}

	rc = pldm_msg_has_error(msg, payload_length);
	if (rc) {
		resp->completion_code = rc;
		return 0;
	}

	rc = pldm_msgbuf_init_errno(buf,
				    PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES,
				    msg->payload, payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract(buf, resp->completion_code);
	pldm_msgbuf_extract(buf, resp->transfer_flag);
	pldm_msgbuf_extract(buf, resp->next_data_transfer_handle);
	/* data.length receives the on-wire DataLengthBytes, which counts the
	 * data plus any trailing checksum; it is reduced to the data length
	 * once the checksum size is known. */
	rc = pldm_msgbuf_extract_uint32_to_size(buf, resp->data.length);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	/* TransferFlag governs whether a trailing checksum is present, so it
	 * must be valid before the data span can be sized. */
	if (resp->transfer_flag > PLDM_RDE_TRANSFER_FLAG_MAX) {
		return pldm_msgbuf_discard(buf, -EPROTO);
	}
	has_checksum = pldm_rde_transfer_flag_has_checksum(resp->transfer_flag);
	checksum_size = has_checksum ? sizeof(resp->data_integrity_checksum) :
				       0;
	if (resp->data.length < checksum_size) {
		return pldm_msgbuf_discard(buf, -EBADMSG);
	}
	resp->data.length -= checksum_size;

	resp->data.ptr = NULL;
	rc = pldm_msgbuf_span_required(buf, resp->data.length,
				       (const void **)&resp->data.ptr);
	if (rc) {
		return pldm_msgbuf_discard(buf, rc);
	}

	if (has_checksum) {
		pldm_msgbuf_extract(buf, resp->data_integrity_checksum);
	} else {
		resp->data_integrity_checksum = 0;
	}

	return pldm_msgbuf_complete_consumed(buf);
}

LIBPLDM_ABI_TESTING
int encode_pldm_rde_multipart_receive_abort_resp(uint8_t instance_id,
						 struct pldm_msg *msg,
						 size_t *payload_length)
{
	int rc;

	if (msg == NULL || payload_length == NULL) {
		return -EINVAL;
	}

	rc = encode_pldm_header_only_errno(PLDM_RESPONSE, instance_id, PLDM_RDE,
					   PLDM_RDE_CMD_RDE_MULTIPART_RECEIVE,
					   msg);
	if (rc) {
		return rc;
	}

	/* An aborted transfer is acknowledged with a SUCCESS completion code and
	 * no further fields per DSP0218 Table 72. */
	return encode_rde_cc_only_resp(msg, PLDM_SUCCESS, payload_length);
}

LIBPLDM_ABI_TESTING
int decode_pldm_rde_multipart_receive_abort_resp(const struct pldm_msg *msg,
						 size_t payload_length,
						 uint8_t *completion_code)
{
	PLDM_MSGBUF_RO_DEFINE_P(buf);
	int rc;

	if (msg == NULL || completion_code == NULL) {
		return -EINVAL;
	}

	/* The acknowledgment carries the completion code alone, every later
	 * field omitted per DSP0218 Table 72. */
	rc = pldm_msgbuf_init_errno(buf, sizeof(*completion_code), msg->payload,
				    payload_length);
	if (rc) {
		return rc;
	}
	pldm_msgbuf_extract_p(buf, completion_code);

	return pldm_msgbuf_complete_consumed(buf);
}
