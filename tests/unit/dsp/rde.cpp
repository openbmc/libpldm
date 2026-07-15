#include <libpldm/base.h>
#include <libpldm/pldm_types.h>
#include <libpldm/rde.h>

#include <array>
#include <cerrno>
#include <cstring>
#include <span>
#include <string>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

static constexpr auto hdrSize = sizeof(pldm_msg_hdr);

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_negotiate_redfish_parameters_req req = {};
    req.mc_concurrency_support = 3;
    req.mc_feature_support.value = 0x00ab;

    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES;
    ASSERT_EQ(
        encode_pldm_rde_negotiate_redfish_parameters_req(0, &req, msg, &reqLen),
        0);
    EXPECT_EQ(reqLen, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES);

    // DSP0218 Table 52: uint8 MCConcurrencySupport, bitfield16
    // MCFeatureSupport (LE)
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload,
                           PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>({0x03, 0xab, 0x00}));

    struct pldm_rde_negotiate_redfish_parameters_req decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_negotiate_redfish_parameters_req(
            msg, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES, &decoded),
        0);
    EXPECT_EQ(decoded.mc_concurrency_support, req.mc_concurrency_support);
    EXPECT_EQ(decoded.mc_feature_support.value, req.mc_feature_support.value);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, requestRejectsBadArgs)
{
    struct pldm_rde_negotiate_redfish_parameters_req req = {};
    req.mc_concurrency_support = 0; // invalid: must be non-zero
    pldm_msg msg{};

    size_t reqLen = PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_req(0, &req, &msg,
                                                               &reqLen),
              -EINVAL);
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_req(0, nullptr, &msg,
                                                               &reqLen),
              -EINVAL);

    // A zero concurrency value on the wire is rejected on decode.
    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* wire = reinterpret_cast<pldm_msg*>(reqMsg.data());
    struct pldm_rde_negotiate_redfish_parameters_req decoded = {};
    EXPECT_EQ(
        decode_pldm_rde_negotiate_redfish_parameters_req(
            wire, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_REQ_BYTES, &decoded),
        -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, encodeDecodeResponseRoundTrip)
{
    // A varstring's string_data includes the NULL terminator per DSP0218
    // Table 2.
    const std::array<uint8_t, 5> providerName{'A', 'C', 'M', 'E', '\0'};

    struct pldm_rde_negotiate_redfish_parameters_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.device_concurrency_support = 2;
    resp.device_capabilities_flags.byte = 0x05;
    resp.device_feature_support.value = 0x00c3;
    resp.device_configuration_signature = 0xdeadbeef;
    resp.provider_name.string_format = PLDM_RDE_VARSTRING_ASCII;
    resp.provider_name.string_data.ptr = providerName.data();
    resp.provider_name.string_data.length = providerName.size();

    // RESP_MIN_BYTES budgets the mandatory NULL, which string_data.length also
    // counts, so the wire length is RESP_MIN_BYTES - 1 plus the full name.
    size_t payloadLen = PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES -
                        1 + providerName.size();
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    ASSERT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &payloadLen),
              0);
    EXPECT_EQ(payloadLen, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES -
                              1 + providerName.size());

    // DSP0218 Table 52, LE: CC, DeviceConcurrencySupport,
    // DeviceCapabilitiesFlags, DeviceFeatureSupport(2),
    // DeviceConfigurationSignature(4), varstring {format, length incl. NULL}
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, payloadLen),
        testing::ElementsAreArray<uint8_t>(
            {PLDM_SUCCESS, 0x02, 0x05, 0xc3, 0x00, 0xef, 0xbe, 0xad, 0xde,
             PLDM_RDE_VARSTRING_ASCII, 0x05, 'A', 'C', 'M', 'E', '\0'}));

    struct pldm_rde_negotiate_redfish_parameters_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_negotiate_redfish_parameters_resp(msg, payloadLen,
                                                                &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.device_concurrency_support,
              resp.device_concurrency_support);
    EXPECT_EQ(decoded.device_capabilities_flags.byte,
              resp.device_capabilities_flags.byte);
    EXPECT_EQ(decoded.device_feature_support.value,
              resp.device_feature_support.value);
    EXPECT_EQ(decoded.device_configuration_signature,
              resp.device_configuration_signature);
    EXPECT_EQ(decoded.provider_name.string_format,
              resp.provider_name.string_format);
    ASSERT_EQ(decoded.provider_name.string_data.length, providerName.size());
    EXPECT_EQ(0, memcmp(decoded.provider_name.string_data.ptr,
                        providerName.data(), providerName.size()));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, responseErrorIsCompletionCodeOnly)
{
    struct pldm_rde_negotiate_redfish_parameters_resp resp = {};
    resp.completion_code = PLDM_ERROR;
    // device_concurrency_support left zero: an error response must not
    // require it, since only the completion code is emitted.

    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &respLen),
              0);
    EXPECT_EQ(respLen, sizeof(resp.completion_code));
    EXPECT_EQ(msg->payload[0], PLDM_ERROR);

    struct pldm_rde_negotiate_redfish_parameters_resp decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_negotiate_redfish_parameters_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_ERROR);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, decodeResponseRejectsZeroConcurrency)
{
    // cc=SUCCESS, device_concurrency_support=0 (invalid), and a valid
    // NULL-only provider name so decode reaches the concurrency check.
    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 0;  // device_concurrency_support
    msg->payload[10] = 1; // provider_name string_length_bytes: the NULL only

    struct pldm_rde_negotiate_redfish_parameters_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_negotiate_redfish_parameters_resp(
                  msg, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES,
                  &decoded),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, responseRejectsNullAndOversizedName)
{
    struct pldm_rde_negotiate_redfish_parameters_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.device_concurrency_support = 1;
    pldm_msg msg{};

    size_t respLen = 64;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, nullptr,
                                                                &msg, &respLen),
              -EINVAL);

    // An empty provider name omits the mandatory NULL terminator.
    const std::array<uint8_t, 1> name{'\0'};
    resp.provider_name.string_data.ptr = name.data();
    resp.provider_name.string_data.length = 0;
    respLen = 512;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, &msg,
                                                                &respLen),
              -EINVAL);

    // provider_name longer than a uint8 length field can express.
    resp.provider_name.string_data.length = 256;
    respLen = 512;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, &msg,
                                                                &respLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, responseRejectsMalformedProviderName)
{
    struct pldm_rde_negotiate_redfish_parameters_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.device_concurrency_support = 1;
    pldm_msg msg{};

    // A provider name whose last byte is not the mandatory NULL terminator.
    const std::array<uint8_t, 2> unterminated{'a', 'b'};
    resp.provider_name.string_format = PLDM_RDE_VARSTRING_ASCII;
    resp.provider_name.string_data.ptr = unterminated.data();
    resp.provider_name.string_data.length = unterminated.size();
    size_t respLen = 512;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, &msg,
                                                                &respLen),
              -EINVAL);

    // invalid stringFormat: MAX + 1
    const std::array<uint8_t, 2> terminated{'a', '\0'};
    resp.provider_name.string_format = PLDM_RDE_VARSTRING_MAX + 1;
    resp.provider_name.string_data.ptr = terminated.data();
    resp.provider_name.string_data.length = terminated.size();
    respLen = 512;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, &msg,
                                                                &respLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, responseRejectsMalformedUtf16ProviderName)
{
    // DSP0218 Table 2 terminates stringData, so a UTF-16 provider name ends
    // in a two-byte NULL code unit and its byte length is even.
    struct pldm_rde_negotiate_redfish_parameters_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.device_concurrency_support = 1;

    // The accepted cases below encode, so the buffer holds a full response
    // with the longest provider name this test supplies.
    const size_t payloadLen =
        PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES + 4;
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    // "A" in UTF-16LE plus a full terminator is 4 bytes and is accepted.
    const std::array<uint8_t, 4> utf16Ok{'A', 0x00, 0x00, 0x00};
    resp.provider_name.string_format = PLDM_RDE_VARSTRING_UTF_16LE;
    resp.provider_name.string_data.ptr = utf16Ok.data();
    resp.provider_name.string_data.length = utf16Ok.size();
    size_t respLen = payloadLen;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &respLen),
              0);

    // An odd byte length splits a code unit, even though the last byte is
    // NULL.
    const std::array<uint8_t, 3> oddLength{'A', 0x00, 0x00};
    resp.provider_name.string_data.ptr = oddLength.data();
    resp.provider_name.string_data.length = oddLength.size();
    respLen = payloadLen;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &respLen),
              -EINVAL);

    // An even length whose final code unit is only half NULL.
    const std::array<uint8_t, 4> halfTerminator{'A', 0x00, 0x41, 0x00};
    resp.provider_name.string_data.ptr = halfTerminator.data();
    resp.provider_name.string_data.length = halfTerminator.size();
    respLen = payloadLen;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &respLen),
              -EINVAL);

    // A lone NULL byte is shorter than the two-byte terminator.
    const std::array<uint8_t, 1> tooShort{0x00};
    resp.provider_name.string_data.ptr = tooShort.data();
    resp.provider_name.string_data.length = tooShort.size();
    respLen = payloadLen;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &respLen),
              -EINVAL);

    // The same single byte is a valid ASCII provider name, so the rejection
    // above is the UTF-16 terminator width rather than the length alone.
    resp.provider_name.string_format = PLDM_RDE_VARSTRING_ASCII;
    respLen = payloadLen;
    EXPECT_EQ(encode_pldm_rde_negotiate_redfish_parameters_resp(0, &resp, msg,
                                                                &respLen),
              0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters, decodeResponseRejectsMalformedProviderName)
{
    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 1; // device_concurrency_support
    msg->payload[9] = PLDM_RDE_VARSTRING_ASCII;
    msg->payload[10] = 1;   // provider_name string_length_bytes
    msg->payload[11] = 'x'; // not the mandatory NULL terminator

    struct pldm_rde_negotiate_redfish_parameters_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_negotiate_redfish_parameters_resp(
                  msg, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES,
                  &decoded),
              -EPROTO);

    // invalid stringFormat: MAX + 1
    msg->payload[9] = PLDM_RDE_VARSTRING_MAX + 1;
    msg->payload[11] = '\0';
    EXPECT_EQ(decode_pldm_rde_negotiate_redfish_parameters_resp(
                  msg, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES,
                  &decoded),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateRedfishParameters,
     decodeResponseRejectsMalformedUtf16ProviderName)
{
    // A UTF-16 provider name ends in a two-byte NULL code unit per DSP0218
    // Table 2, so a single NULL byte is a malformed name on the decode side
    // as well; the shared varstring check guards both directions.
    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 1; // device_concurrency_support
    msg->payload[9] = PLDM_RDE_VARSTRING_UTF_16LE;
    msg->payload[10] = 1;    // provider_name string_length_bytes
    msg->payload[11] = '\0'; // half of the two-byte terminator

    struct pldm_rde_negotiate_redfish_parameters_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_negotiate_redfish_parameters_resp(
                  msg, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES,
                  &decoded),
              -EPROTO);

    // The same one-byte name is well formed for a single-byte format, so the
    // rejection above is the UTF-16 terminator width.
    msg->payload[9] = PLDM_RDE_VARSTRING_ASCII;
    EXPECT_EQ(decode_pldm_rde_negotiate_redfish_parameters_resp(
                  msg, PLDM_RDE_NEGOTIATE_REDFISH_PARAMETERS_RESP_MIN_BYTES,
                  &decoded),
              0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateMediumParameters, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_negotiate_medium_parameters_req req = {};
    req.mc_maximum_transfer_chunk_size_bytes = 256;

    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES;
    ASSERT_EQ(
        encode_pldm_rde_negotiate_medium_parameters_req(0, &req, msg, &reqLen),
        0);
    EXPECT_EQ(reqLen, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES);
    EXPECT_EQ(msg->hdr.request, PLDM_REQUEST);
    EXPECT_EQ(msg->hdr.type, PLDM_RDE);
    EXPECT_EQ(msg->hdr.command, PLDM_RDE_CMD_NEGOTIATE_MEDIUM_PARAMETERS);

    // DSP0218 Table 53: uint32 MCMaximumTransferChunkSizeBytes (LE)
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload,
                           PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>({0x00, 0x01, 0x00, 0x00}));

    struct pldm_rde_negotiate_medium_parameters_req decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_negotiate_medium_parameters_req(
            msg, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES, &decoded),
        0);
    EXPECT_EQ(decoded.mc_maximum_transfer_chunk_size_bytes,
              req.mc_maximum_transfer_chunk_size_bytes);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateMediumParameters, encodeDecodeResponseRoundTrip)
{
    struct pldm_rde_negotiate_medium_parameters_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.device_maximum_transfer_chunk_size_bytes = 512;

    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES;
    ASSERT_EQ(encode_pldm_rde_negotiate_medium_parameters_resp(0, &resp, msg,
                                                               &respLen),
              0);
    EXPECT_EQ(respLen, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES);
    EXPECT_EQ(msg->hdr.request, PLDM_RESPONSE);
    EXPECT_EQ(msg->hdr.type, PLDM_RDE);
    EXPECT_EQ(msg->hdr.command, PLDM_RDE_CMD_NEGOTIATE_MEDIUM_PARAMETERS);

    // DSP0218 Table 53: enum8 CompletionCode, uint32
    // DeviceMaximumTransferChunkSizeBytes (LE)
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload,
                           PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES),
        testing::ElementsAreArray<uint8_t>(
            {PLDM_SUCCESS, 0x00, 0x02, 0x00, 0x00}));

    struct pldm_rde_negotiate_medium_parameters_resp decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_negotiate_medium_parameters_resp(
            msg, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES, &decoded),
        0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.device_maximum_transfer_chunk_size_bytes,
              resp.device_maximum_transfer_chunk_size_bytes);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateMediumParameters, responseErrorIsCompletionCodeOnly)
{
    struct pldm_rde_negotiate_medium_parameters_resp resp = {};
    resp.completion_code = PLDM_ERROR;
    // device_maximum_transfer_chunk_size_bytes left zero: an error response
    // must not require it, since only the completion code is emitted.

    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_negotiate_medium_parameters_resp(0, &resp, msg,
                                                               &respLen),
              0);
    EXPECT_EQ(respLen, sizeof(resp.completion_code));
    EXPECT_EQ(msg->payload[0], PLDM_ERROR);

    struct pldm_rde_negotiate_medium_parameters_resp decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_negotiate_medium_parameters_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_ERROR);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateMediumParameters, requestRejectsBadArgs)
{
    struct pldm_rde_negotiate_medium_parameters_req req = {};
    // invalid: below the 64-byte minimum transfer size.
    req.mc_maximum_transfer_chunk_size_bytes =
        PLDM_RDE_MIN_TRANSFER_SIZE_BYTES - 1;

    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES;
    EXPECT_EQ(
        encode_pldm_rde_negotiate_medium_parameters_req(0, &req, msg, &reqLen),
        -EINVAL);
    EXPECT_EQ(encode_pldm_rde_negotiate_medium_parameters_req(0, nullptr, msg,
                                                              &reqLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(NegotiateMediumParameters, rejectsBelowMinimumChunkSize)
{
    // DSP0218 Table 53: both sides must support at least
    // PLDM_RDE_MIN_TRANSFER_SIZE_BYTES, so every codec rejects a smaller
    // value. Brace-init guards the single-byte wire encoding used below.
    constexpr uint8_t belowMin{PLDM_RDE_MIN_TRANSFER_SIZE_BYTES - 1};

    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* req = reinterpret_cast<pldm_msg*>(reqMsg.data());
    req->payload[0] = belowMin;

    struct pldm_rde_negotiate_medium_parameters_req decodedReq = {};
    EXPECT_EQ(
        decode_pldm_rde_negotiate_medium_parameters_req(
            req, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_REQ_BYTES, &decodedReq),
        -EPROTO);

    struct pldm_rde_negotiate_medium_parameters_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.device_maximum_transfer_chunk_size_bytes = belowMin;

    std::array<uint8_t,
               hdrSize + PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* respWire = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES;
    EXPECT_EQ(encode_pldm_rde_negotiate_medium_parameters_resp(
                  0, &resp, respWire, &respLen),
              -EINVAL);
    // The failed encode must leave the message untouched.
    EXPECT_EQ(respMsg, decltype(respMsg){});

    respWire->payload[0] = PLDM_SUCCESS;
    respWire->payload[1] = belowMin;

    struct pldm_rde_negotiate_medium_parameters_resp decodedResp = {};
    EXPECT_EQ(decode_pldm_rde_negotiate_medium_parameters_resp(
                  respWire, PLDM_RDE_NEGOTIATE_MEDIUM_PARAMETERS_RESP_BYTES,
                  &decodedResp),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaDictionary, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_get_schema_dictionary_req req = {};
    req.resource_id = 0xdeadbeef;
    // Non-zero, so an encoder that skips the field fails on the zeroed buffer
    req.requested_schema_class = PLDM_RDE_SCHEMA_CLASS_REGISTRY;

    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES;
    ASSERT_EQ(encode_pldm_rde_get_schema_dictionary_req(0, &req, msg, &reqLen),
              0);
    EXPECT_EQ(reqLen, PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES);

    // DSP0218 Table 54: uint32 ResourceID (LE), schemaClass
    // RequestedSchemaClass
    EXPECT_THAT(std::span<uint8_t>(msg->payload,
                                   PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES),
                testing::ElementsAreArray<uint8_t>(
                    {0xef, 0xbe, 0xad, 0xde, PLDM_RDE_SCHEMA_CLASS_REGISTRY}));

    struct pldm_rde_get_schema_dictionary_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_dictionary_req(
                  msg, PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.resource_id, req.resource_id);
    EXPECT_EQ(decoded.requested_schema_class, req.requested_schema_class);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaDictionary, encodeDecodeResponseRoundTrip)
{
    struct pldm_rde_get_schema_dictionary_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.dictionary_format = 1;
    resp.transfer_handle = 0x12345678;

    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES;
    ASSERT_EQ(
        encode_pldm_rde_get_schema_dictionary_resp(0, &resp, msg, &respLen), 0);
    EXPECT_EQ(respLen, PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES);

    // DSP0218 Table 54: enum8 CompletionCode, uint8 DictionaryFormat,
    // uint32 TransferHandle (LE)
    EXPECT_THAT(std::span<uint8_t>(msg->payload,
                                   PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES),
                testing::ElementsAreArray<uint8_t>(
                    {PLDM_SUCCESS, 0x01, 0x78, 0x56, 0x34, 0x12}));

    struct pldm_rde_get_schema_dictionary_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_dictionary_resp(
                  msg, PLDM_RDE_GET_SCHEMA_DICTIONARY_RESP_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.dictionary_format, resp.dictionary_format);
    EXPECT_EQ(decoded.transfer_handle, resp.transfer_handle);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaDictionary, responseErrorIsCompletionCodeOnly)
{
    struct pldm_rde_get_schema_dictionary_resp resp = {};
    resp.completion_code = PLDM_ERROR;
    // dictionary_format and transfer_handle left zero: an error response must
    // not require them, since only the completion code is emitted.

    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(
        encode_pldm_rde_get_schema_dictionary_resp(0, &resp, msg, &respLen), 0);
    EXPECT_EQ(respLen, sizeof(resp.completion_code));
    EXPECT_EQ(msg->payload[0], PLDM_ERROR);

    struct pldm_rde_get_schema_dictionary_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_dictionary_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_ERROR);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaDictionary, requestRejectsBadArgs)
{
    struct pldm_rde_get_schema_dictionary_req req = {};
    // invalid schemaClass: MAX + 1
    req.requested_schema_class = PLDM_RDE_SCHEMA_CLASS_MAX + 1;
    pldm_msg msg{};

    size_t reqLen = PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES;
    EXPECT_EQ(encode_pldm_rde_get_schema_dictionary_req(0, &req, &msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(
        encode_pldm_rde_get_schema_dictionary_req(0, nullptr, &msg, &reqLen),
        -EINVAL);

    // invalid schemaClass: MAX + 1, rejected on decode
    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES>
        wireMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* wire = reinterpret_cast<pldm_msg*>(wireMsg.data());
    // RequestedSchemaClass, after the uint32 ResourceID
    wire->payload[4] = PLDM_RDE_SCHEMA_CLASS_MAX + 1;
    struct pldm_rde_get_schema_dictionary_req decoded = {};
    EXPECT_EQ(decode_pldm_rde_get_schema_dictionary_req(
                  wire, PLDM_RDE_GET_SCHEMA_DICTIONARY_REQ_BYTES, &decoded),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_get_schema_uri_req req = {};
    req.resource_id = 0x0a0b0c0d;
    // Non-zero, so an encoder that skips a field fails on the zeroed buffer
    req.requested_schema_class = PLDM_RDE_SCHEMA_CLASS_ANNOTATION;
    req.oem_extension_number = 1;

    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES> reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES;
    ASSERT_EQ(encode_pldm_rde_get_schema_uri_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES);

    // DSP0218 Table 55: uint32 ResourceID (LE), schemaClass
    // RequestedSchemaClass, uint8 OEMExtensionNumber
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>(
            {0x0d, 0x0c, 0x0b, 0x0a, PLDM_RDE_SCHEMA_CLASS_ANNOTATION, 0x01}));

    struct pldm_rde_get_schema_uri_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_uri_req(
                  msg, PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.resource_id, req.resource_id);
    EXPECT_EQ(decoded.requested_schema_class, req.requested_schema_class);
    EXPECT_EQ(decoded.oem_extension_number, req.oem_extension_number);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, encodeDecodeResponseRoundTripWalksFragments)
{
    // Fragment lengths include the null terminator per DSP0218 Table 2.
    const char frag0[] = "/redfish/v1/";
    const char frag1[] = "Systems";
    std::array<struct pldm_rde_varstring, 2> uris{};
    uris[0].string_format = PLDM_RDE_VARSTRING_ASCII;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    uris[0].string_data.ptr = reinterpret_cast<const uint8_t*>(frag0);
    uris[0].string_data.length = sizeof(frag0);
    uris[1].string_format = PLDM_RDE_VARSTRING_ASCII;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    uris[1].string_data.ptr = reinterpret_cast<const uint8_t*>(frag1);
    uris[1].string_data.length = sizeof(frag1);

    const size_t payloadLen =
        PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES +
        (PLDM_RDE_VARSTRING_HEADER_BYTES + sizeof(frag0)) +
        (PLDM_RDE_VARSTRING_HEADER_BYTES + sizeof(frag1));
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    struct pldm_rde_get_schema_uri_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.string_fragment_count = 2;

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_get_schema_uri_resp(0, &resp, uris.data(), msg,
                                                  &encLen),
              0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 55: CC, StringFragmentCount, then each fragment as a
    // varstring {format, length incl. NULL, data}
    constexpr uint8_t ascii = PLDM_RDE_VARSTRING_ASCII;
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, payloadLen),
        testing::ElementsAreArray<uint8_t>(
            {PLDM_SUCCESS, 2,   ascii, 13,  '/', 'r', 'e',  'd',   'f', 'i',
             's',          'h', '/',   'v', '1', '/', '\0', ascii, 8,   'S',
             'y',          's', 't',   'e', 'm', 's', '\0'}));

    struct pldm_rde_get_schema_uri_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_uri_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.string_fragment_count, 2);

    std::vector<std::string> got;
    struct pldm_rde_varstring frag = {};
    int rc = 0;
    foreach_pldm_rde_get_schema_uri_fragment(decoded, frag, rc)
    {
        EXPECT_EQ(frag.string_format, PLDM_RDE_VARSTRING_ASCII);
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        got.emplace_back(reinterpret_cast<const char*>(frag.string_data.ptr),
                         frag.string_data.length);
    }
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(got.size(), 2U);
    EXPECT_EQ(got[0], std::string(frag0, sizeof(frag0)));
    EXPECT_EQ(got[1], std::string(frag1, sizeof(frag1)));

    // The fragments can be walked again: the macro re-inits from decoded.
    size_t secondPass = 0;
    foreach_pldm_rde_get_schema_uri_fragment(decoded, frag, rc)
    {
        secondPass++;
    }
    ASSERT_EQ(rc, 0);
    EXPECT_EQ(secondPass, 2U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, responseErrorIsCompletionCodeOnly)
{
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    // An error response requires no fragments, so uris may be null.
    struct pldm_rde_get_schema_uri_resp resp = {};
    resp.completion_code = PLDM_ERROR;
    size_t respLen = 1;
    ASSERT_EQ(
        encode_pldm_rde_get_schema_uri_resp(0, &resp, nullptr, msg, &respLen),
        0);
    EXPECT_EQ(respLen, 1U);
    EXPECT_EQ(msg->payload[0], PLDM_ERROR);

    struct pldm_rde_get_schema_uri_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_uri_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_ERROR);
    EXPECT_EQ(decoded.string_fragment_count, 0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, requestRejectsBadArgs)
{
    struct pldm_rde_get_schema_uri_req req = {};
    // invalid schemaClass: MAX + 1
    req.requested_schema_class = PLDM_RDE_SCHEMA_CLASS_MAX + 1;
    pldm_msg msg{};

    size_t reqLen = PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES;
    EXPECT_EQ(encode_pldm_rde_get_schema_uri_req(0, &req, &msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(encode_pldm_rde_get_schema_uri_req(0, nullptr, &msg, &reqLen),
              -EINVAL);

    // A success response with a zero fragment count is rejected on encode.
    pldm_msg respMsg{};
    size_t respLen = PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES;
    struct pldm_rde_get_schema_uri_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.string_fragment_count = 0;
    struct pldm_rde_varstring uri = {};
    EXPECT_EQ(
        encode_pldm_rde_get_schema_uri_resp(0, &resp, &uri, &respMsg, &respLen),
        -EINVAL);

    // invalid schemaClass: MAX + 1, rejected on decode
    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES> wireMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* wire = reinterpret_cast<pldm_msg*>(wireMsg.data());
    // RequestedSchemaClass, after the uint32 ResourceID
    wire->payload[4] = PLDM_RDE_SCHEMA_CLASS_MAX + 1;
    struct pldm_rde_get_schema_uri_req decoded = {};
    EXPECT_EQ(decode_pldm_rde_get_schema_uri_req(
                  wire, PLDM_RDE_GET_SCHEMA_URI_REQ_BYTES, &decoded),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, decodeResponseRejectsMissingFragment)
{
    // A success response with count > 0 must carry at least one varstring
    // header, so a payload of only the fixed fields is too short.
    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 1; // string_fragment_count

    struct pldm_rde_get_schema_uri_resp decoded = {};
    EXPECT_NE(decode_pldm_rde_get_schema_uri_resp(
                  msg, PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES, &decoded),
              0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, responseRejectsMalformedFragment)
{
    pldm_msg msg{};
    size_t respLen = 64;
    struct pldm_rde_get_schema_uri_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.string_fragment_count = 1;

    // A fragment whose last byte is not the mandatory NULL terminator.
    const std::array<uint8_t, 2> unterminated{'a', 'b'};
    struct pldm_rde_varstring uri = {};
    uri.string_format = PLDM_RDE_VARSTRING_ASCII;
    uri.string_data.ptr = unterminated.data();
    uri.string_data.length = unterminated.size();
    EXPECT_EQ(
        encode_pldm_rde_get_schema_uri_resp(0, &resp, &uri, &msg, &respLen),
        -EINVAL);

    // invalid stringFormat: MAX + 1
    const std::array<uint8_t, 2> terminated{'a', '\0'};
    uri.string_format = PLDM_RDE_VARSTRING_MAX + 1;
    uri.string_data.ptr = terminated.data();
    uri.string_data.length = terminated.size();
    respLen = 64;
    EXPECT_EQ(
        encode_pldm_rde_get_schema_uri_resp(0, &resp, &uri, &msg, &respLen),
        -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetSchemaURI, decodeRejectsUnterminatedFragment)
{
    // Fixed fields, then one varstring whose single data byte is not the
    // mandatory NULL terminator.
    std::array<uint8_t, hdrSize + PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES +
                            PLDM_RDE_VARSTRING_HEADER_BYTES + 1>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 1; // string_fragment_count
    msg->payload[2] = PLDM_RDE_VARSTRING_ASCII;
    msg->payload[3] = 1;   // fragment string_length_bytes
    msg->payload[4] = 'x'; // not the mandatory NULL terminator

    const size_t payloadLen = PLDM_RDE_GET_SCHEMA_URI_RESP_FIXED_BYTES +
                              PLDM_RDE_VARSTRING_HEADER_BYTES + 1;
    struct pldm_rde_get_schema_uri_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_schema_uri_resp(msg, payloadLen, &decoded),
              0);

    // The fragment bytes are validated lazily, so the walk reports the error.
    struct pldm_rde_varstring frag = {};
    int rc = 0;
    size_t seen = 0;
    foreach_pldm_rde_get_schema_uri_fragment(decoded, frag, rc)
    {
        seen++;
    }
    EXPECT_EQ(rc, -EPROTO);
    EXPECT_EQ(seen, 0U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetResourceETag, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_get_resource_etag_req req = {};
    // Distinct bytes, so a byte-order mistake shows on the wire
    req.resource_id = 0x01020304;

    std::array<uint8_t, hdrSize + PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES;
    ASSERT_EQ(encode_pldm_rde_get_resource_etag_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES);

    // DSP0218 Table 56: uint32 ResourceID (LE)
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>({0x04, 0x03, 0x02, 0x01}));

    struct pldm_rde_get_resource_etag_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_resource_etag_req(
                  msg, PLDM_RDE_GET_RESOURCE_ETAG_REQ_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.resource_id, req.resource_id);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetResourceETag, encodeDecodeResponseRoundTrip)
{
    // ETag length includes the NULL terminator per DSP0218 Table 2.
    const char etag[] = "\"abc123\"";

    struct pldm_rde_get_resource_etag_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);

    // RESP_MIN_BYTES budgets the mandatory NULL, which the etag length also
    // counts, so the wire length is RESP_MIN_BYTES - 1 plus the full etag.
    const size_t payloadLen =
        PLDM_RDE_GET_RESOURCE_ETAG_RESP_MIN_BYTES - 1 + sizeof(etag);
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, msg, &encLen),
              0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 56: CC, then ETag as a varstring {format, length incl.
    // NULL, data}
    constexpr uint8_t utf8 = PLDM_RDE_VARSTRING_UTF_8;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>({PLDM_SUCCESS, utf8, 9, '"',
                                                    'a', 'b', 'c', '1', '2',
                                                    '3', '"', '\0'}));

    struct pldm_rde_get_resource_etag_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_resource_etag_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.etag.string_format, PLDM_RDE_VARSTRING_UTF_8);
    ASSERT_EQ(decoded.etag.string_data.length, sizeof(etag));
    EXPECT_EQ(0, memcmp(decoded.etag.string_data.ptr, etag, sizeof(etag)));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetResourceETag, responseErrorIsCompletionCodeOnly)
{
    struct pldm_rde_get_resource_etag_resp resp = {};
    resp.completion_code = PLDM_RDE_CC_ETAG_CALCULATION_ONGOING;
    // etag left empty: an error response must not require it.

    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, msg, &respLen),
              0);
    EXPECT_EQ(respLen, sizeof(resp.completion_code));
    EXPECT_EQ(msg->payload[0], PLDM_RDE_CC_ETAG_CALCULATION_ONGOING);

    struct pldm_rde_get_resource_etag_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_get_resource_etag_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_RDE_CC_ETAG_CALCULATION_ONGOING);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetResourceETag, responseRejectsBadEtag)
{
    pldm_msg msg{};
    size_t respLen = 64;

    // A success response with an empty etag is rejected: the etag must
    // include the NULL terminator.
    struct pldm_rde_get_resource_etag_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    const char etag[] = "x";
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = 0;
    EXPECT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // A non-empty etag with a null pointer is rejected.
    resp.etag.string_data.ptr = nullptr;
    resp.etag.string_data.length = sizeof(etag);
    EXPECT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // An etag longer than the uint8 stringLengthBytes field can express.
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = UINT8_MAX + 1;
    EXPECT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // An etag whose last byte is not the mandatory NULL terminator.
    const std::array<uint8_t, 2> unterminated{'a', 'b'};
    resp.etag.string_data.ptr = unterminated.data();
    resp.etag.string_data.length = unterminated.size();
    EXPECT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // invalid stringFormat: MAX + 1
    resp.etag.string_format = PLDM_RDE_VARSTRING_MAX + 1;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);
    EXPECT_EQ(encode_pldm_rde_get_resource_etag_resp(0, &resp, &msg, &respLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(GetResourceETag, decodeResponseRejectsMalformedEtag)
{
    // completion_code, then a varstring whose single data byte is not the
    // mandatory NULL terminator.
    std::array<uint8_t, hdrSize + PLDM_RDE_GET_RESOURCE_ETAG_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = PLDM_RDE_VARSTRING_ASCII;
    msg->payload[2] = 1;   // etag string_length_bytes
    msg->payload[3] = 'x'; // not the mandatory NULL terminator

    struct pldm_rde_get_resource_etag_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_get_resource_etag_resp(
                  msg, PLDM_RDE_GET_RESOURCE_ETAG_RESP_MIN_BYTES, &decoded),
              -EPROTO);

    // invalid stringFormat: MAX + 1
    msg->payload[1] = PLDM_RDE_VARSTRING_MAX + 1;
    msg->payload[3] = '\0';
    EXPECT_EQ(decode_pldm_rde_get_resource_etag_resp(
                  msg, PLDM_RDE_GET_RESOURCE_ETAG_RESP_MIN_BYTES, &decoded),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, encodeDecodeRequestRoundTrip)
{
    const uint8_t locator[] = {0x01, 0x02, 0x03};
    const uint8_t payload[] = {0xaa, 0xbb, 0xcc, 0xdd};

    struct pldm_rde_operation_init_req req = {};
    req.resource_id = 0x11223344;
    req.operation_id = 0x8001;
    req.operation_type = PLDM_RDE_OPERATION_TYPE_UPDATE;
    // locator_valid | contains_request_payload
    req.operation_flags.byte = 0x03;
    req.send_data_transfer_handle = 0x55667788;
    req.operation_locator.ptr = locator;
    req.operation_locator.length = sizeof(locator);
    req.request_payload.ptr = payload;
    req.request_payload.length = sizeof(payload);

    const size_t payloadLen = PLDM_RDE_OPERATION_INIT_REQ_FIXED_BYTES +
                              sizeof(locator) + sizeof(payload);
    std::vector<uint8_t> reqMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_init_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, payloadLen);

    // DSP0218 Table 64, LE: ResourceID(4), OperationID(2), OperationType,
    // OperationFlags, SendDataTransferHandle(4), OperationLocatorLength,
    // RequestPayloadLength(4), OperationLocator, RequestPayload
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, payloadLen),
        testing::ElementsAreArray<uint8_t>(
            {0x44, 0x33, 0x22, 0x11, 0x01, 0x80, PLDM_RDE_OPERATION_TYPE_UPDATE,
             0x03, 0x88, 0x77, 0x66, 0x55, 0x03, 0x04,
             0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0xaa,
             0xbb, 0xcc, 0xdd}));

    struct pldm_rde_operation_init_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_init_req(msg, payloadLen, &decoded), 0);
    EXPECT_EQ(decoded.resource_id, req.resource_id);
    EXPECT_EQ(decoded.operation_id, req.operation_id);
    EXPECT_EQ(decoded.operation_type, req.operation_type);
    EXPECT_EQ(decoded.operation_flags.byte, req.operation_flags.byte);
    EXPECT_EQ(decoded.send_data_transfer_handle, req.send_data_transfer_handle);
    ASSERT_EQ(decoded.operation_locator.length, sizeof(locator));
    EXPECT_EQ(0,
              memcmp(decoded.operation_locator.ptr, locator, sizeof(locator)));
    ASSERT_EQ(decoded.request_payload.length, sizeof(payload));
    EXPECT_EQ(0, memcmp(decoded.request_payload.ptr, payload, sizeof(payload)));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, requestRejectsBadArgs)
{
    pldm_msg msg{};
    size_t reqLen = PLDM_RDE_OPERATION_INIT_REQ_FIXED_BYTES;

    // invalid operationType: MAX + 1
    struct pldm_rde_operation_init_req req = {};
    req.operation_type = PLDM_RDE_OPERATION_TYPE_MAX + 1;
    EXPECT_EQ(encode_pldm_rde_operation_init_req(0, &req, &msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(encode_pldm_rde_operation_init_req(0, nullptr, &msg, &reqLen),
              -EINVAL);

    // A non-empty locator with a null pointer is rejected.
    struct pldm_rde_operation_init_req bad = {};
    bad.operation_type = PLDM_RDE_OPERATION_TYPE_READ;
    bad.operation_locator.ptr = nullptr;
    bad.operation_locator.length = 4;
    EXPECT_EQ(encode_pldm_rde_operation_init_req(0, &bad, &msg, &reqLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, encodeDecodeResponseRoundTrip)
{
    // ETag length includes the NULL terminator per DSP0218 Table 2.
    const char etag[] = "\"v1\"";
    const uint8_t payload[] = {0x10, 0x20, 0x30};

    struct pldm_rde_operation_init_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_COMPLETED;
    resp.completion_percentage = 100;
    // Non-zero, so an encoder that skips a field fails on the zeroed buffer
    resp.completion_time_seconds = 0x01020304;
    resp.operation_execution_flags.byte = 0x04; // HaveResultPayload
    resp.result_transfer_handle = 0x0a0b0c0d;
    resp.permission_flags.byte = 0x01; // read access
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);
    resp.response_payload.ptr = payload;
    resp.response_payload.length = sizeof(payload);

    const size_t payloadLen = PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES +
                              PLDM_RDE_VARSTRING_HEADER_BYTES + sizeof(etag) +
                              sizeof(payload);
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, msg, &encLen), 0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 64, LE: CC, OperationStatus, CompletionPercentage,
    // CompletionTimeSeconds(4), OperationExecutionFlags,
    // ResultTransferHandle(4), PermissionFlags, ResponsePayloadLength(4),
    // ETag varstring {format, length incl. NULL, data}, ResponsePayload
    constexpr uint8_t utf8 = PLDM_RDE_VARSTRING_UTF_8;
    constexpr uint8_t completed = PLDM_RDE_OPERATION_STATUS_COMPLETED;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {PLDM_SUCCESS, completed, 100,  0x04, 0x03, 0x02, 0x01,
                     0x04,         0x0d,      0x0c, 0x0b, 0x0a, 0x01, 0x03,
                     0x00,         0x00,      0x00, utf8, 5,    '"',  'v',
                     '1',          '"',       '\0', 0x10, 0x20, 0x30}));

    struct pldm_rde_operation_init_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_init_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.operation_status, PLDM_RDE_OPERATION_STATUS_COMPLETED);
    EXPECT_EQ(decoded.completion_percentage, 100);
    EXPECT_EQ(decoded.completion_time_seconds, 0x01020304U);
    EXPECT_EQ(decoded.operation_execution_flags.byte, 0x04);
    EXPECT_EQ(decoded.result_transfer_handle, 0x0a0b0c0dU);
    EXPECT_EQ(decoded.permission_flags.byte, 0x01);
    EXPECT_EQ(decoded.etag.string_format, PLDM_RDE_VARSTRING_UTF_8);
    ASSERT_EQ(decoded.etag.string_data.length, sizeof(etag));
    EXPECT_EQ(0, memcmp(decoded.etag.string_data.ptr, etag, sizeof(etag)));
    ASSERT_EQ(decoded.response_payload.length, sizeof(payload));
    EXPECT_EQ(0,
              memcmp(decoded.response_payload.ptr, payload, sizeof(payload)));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, responseCarriesAllFieldsOnError)
{
    // DSP0218 12.1: even with a non-SUCCESS CompletionCode, all fields of the
    // Response Data shall be returned. A failed Operation returns a
    // NULL-only ETag and zeroed progress fields per DSP0218 Table 64.
    const char etag[] = "";

    struct pldm_rde_operation_init_resp resp = {};
    resp.completion_code = PLDM_RDE_CC_ERROR_NO_SUCH_RESOURCE;
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_FAILED;
    resp.completion_percentage = 0;
    resp.completion_time_seconds = UINT32_MAX;
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);

    // The error response is the full body, not just the completion code.
    const size_t payloadLen = PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES;
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, msg, &respLen), 0);
    EXPECT_EQ(respLen, payloadLen);
    EXPECT_EQ(msg->payload[0], PLDM_RDE_CC_ERROR_NO_SUCH_RESOURCE);

    struct pldm_rde_operation_init_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_init_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_RDE_CC_ERROR_NO_SUCH_RESOURCE);
    EXPECT_EQ(decoded.operation_status, PLDM_RDE_OPERATION_STATUS_FAILED);
    EXPECT_EQ(decoded.completion_percentage, 0);
    EXPECT_EQ(decoded.completion_time_seconds, UINT32_MAX);
    ASSERT_EQ(decoded.etag.string_data.length, sizeof(etag));
    EXPECT_EQ(decoded.etag.string_data.ptr[0], '\0');
    EXPECT_EQ(decoded.response_payload.length, 0U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, decodeResponseRejectsCompletionCodeOnlyFrame)
{
    // DSP0218 12.1 requires every Response Data field even on error, so a
    // one-byte error response is too short to decode.
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_RDE_CC_ERROR_NO_SUCH_RESOURCE;

    struct pldm_rde_operation_init_resp decoded = {};
    EXPECT_NE(decode_pldm_rde_operation_init_resp(msg, 1, &decoded), 0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, decodeResponseRejectsMissingEtag)
{
    // The response must carry the mandatory NULL-terminated ETag per
    // DSP0218 Table 64, so a payload of only the fixed prefix is too short.
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;

    struct pldm_rde_operation_init_resp decoded = {};
    EXPECT_NE(decode_pldm_rde_operation_init_resp(
                  msg, PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES, &decoded),
              0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, responseRejectsBadArgs)
{
    pldm_msg msg{};
    size_t respLen = 64;

    // An empty etag is rejected: the etag must include the NULL terminator.
    struct pldm_rde_operation_init_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    const char etag[] = "x";
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = 0;
    EXPECT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // A non-empty response payload with a null pointer is rejected.
    resp.etag.string_data.length = sizeof(etag);
    resp.response_payload.ptr = nullptr;
    resp.response_payload.length = 4;
    EXPECT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // An etag whose last byte is not the mandatory NULL terminator.
    const std::array<uint8_t, 2> unterminated{'a', 'b'};
    resp.response_payload.length = 0;
    resp.etag.string_data.ptr = unterminated.data();
    resp.etag.string_data.length = unterminated.size();
    EXPECT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, &msg, &respLen),
              -EINVAL);

    // invalid stringFormat: MAX + 1
    resp.etag.string_format = PLDM_RDE_VARSTRING_MAX + 1;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);
    EXPECT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, &msg, &respLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, decodeResponseRejectsMalformedEtag)
{
    // Fixed prefix, then an ETag varstring whose single data byte is not the
    // mandatory NULL terminator.
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    // The ETag varstring follows the fixed prefix.
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES] =
        PLDM_RDE_VARSTRING_ASCII;
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES + 1] = 1;
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES + 2] = 'x';

    struct pldm_rde_operation_init_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_operation_init_resp(
                  msg, PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES, &decoded),
              -EPROTO);

    // invalid stringFormat: MAX + 1
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES] =
        PLDM_RDE_VARSTRING_MAX + 1;
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES + 2] = '\0';
    EXPECT_EQ(decode_pldm_rde_operation_init_resp(
                  msg, PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES, &decoded),
              -EPROTO);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, responseRejectsUndefinedOperationStatus)
{
    // OperationStatus is an enum8 whose defined values are 0..7 per DSP0218
    // Table 64, so the encoder rejects a reserved status rather than putting
    // it on the wire.
    const char etag[] = "";

    struct pldm_rde_operation_init_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_MAX + 1; // 8, reserved
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);

    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES;
    EXPECT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, msg, &respLen),
              -EINVAL);

    // The last defined status still encodes, so the bound is not off by one.
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_ABANDONED; // 7
    respLen = PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES;
    EXPECT_EQ(encode_pldm_rde_operation_init_resp(0, &resp, msg, &respLen), 0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationInit, decodeResponseRejectsUndefinedOperationStatus)
{
    // A device reporting a reserved OperationStatus such as 0xFF is rejected
    // rather than handed to the caller, per the DSP0218 Table 64 enum8 range.
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 0xff; // OperationStatus, the second body byte
    // The mandatory NULL-only ETag varstring follows the fixed prefix.
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES] =
        PLDM_RDE_VARSTRING_UTF_8;
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES + 1] = 1;
    msg->payload[PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES + 2] = '\0';

    struct pldm_rde_operation_init_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_operation_init_resp(
                  msg, PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES, &decoded),
              -EPROTO);

    // The same frame carrying the last defined status decodes, so the bound
    // rejects only reserved values.
    msg->payload[1] = PLDM_RDE_OPERATION_STATUS_ABANDONED; // 7
    EXPECT_EQ(decode_pldm_rde_operation_init_resp(
                  msg, PLDM_RDE_OPERATION_INIT_RESP_MIN_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.operation_status, PLDM_RDE_OPERATION_STATUS_ABANDONED);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationComplete, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_operation_complete_req req = {};
    req.resource_id = 0x0a0b0c0d;
    req.operation_id = 0x8042;

    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES;
    ASSERT_EQ(encode_pldm_rde_operation_complete_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES);

    // DSP0218 Table 67: uint32 ResourceID (LE), rdeOpID OperationID (LE)
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>(
            {0x0d, 0x0c, 0x0b, 0x0a, 0x42, 0x80}));

    struct pldm_rde_operation_complete_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_complete_req(
                  msg, PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.resource_id, req.resource_id);
    EXPECT_EQ(decoded.operation_id, req.operation_id);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationComplete, encodeDecodeResponseRoundTrip)
{
    for (uint8_t cc :
         {uint8_t{PLDM_SUCCESS}, uint8_t{PLDM_RDE_CC_ERROR_NO_SUCH_RESOURCE}})
    {
        struct pldm_rde_operation_complete_resp resp = {};
        resp.completion_code = cc;

        std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES>
            respMsg{};
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

        size_t respLen = PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES;
        ASSERT_EQ(
            encode_pldm_rde_operation_complete_resp(0, &resp, msg, &respLen),
            0);
        EXPECT_EQ(respLen, PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES);
        EXPECT_EQ(msg->payload[0], cc);

        struct pldm_rde_operation_complete_resp decoded = {};
        ASSERT_EQ(decode_pldm_rde_operation_complete_resp(
                      msg, PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES, &decoded),
                  0);
        EXPECT_EQ(decoded.completion_code, cc);
    }
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationComplete, requestRejectsBadArgs)
{
    pldm_msg msg{};
    size_t reqLen = PLDM_RDE_OPERATION_COMPLETE_REQ_BYTES;
    EXPECT_EQ(encode_pldm_rde_operation_complete_req(0, nullptr, &msg, &reqLen),
              -EINVAL);

    struct pldm_rde_operation_complete_req req = {};
    EXPECT_EQ(encode_pldm_rde_operation_complete_req(0, &req, nullptr, &reqLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationComplete, responseRejectsBadArgs)
{
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    struct pldm_rde_operation_complete_resp resp = {};

    size_t respLen = PLDM_RDE_OPERATION_COMPLETE_RESP_BYTES;
    EXPECT_EQ(
        encode_pldm_rde_operation_complete_resp(0, nullptr, msg, &respLen),
        -EINVAL);
    EXPECT_EQ(encode_pldm_rde_operation_complete_resp(0, &resp, msg, nullptr),
              -EINVAL);

    // A zero-length buffer cannot hold the completion code.
    size_t shortLen = 0;
    EXPECT_EQ(encode_pldm_rde_operation_complete_resp(0, &resp, msg, &shortLen),
              -EOVERFLOW);

    struct pldm_rde_operation_complete_resp decoded = {};
    EXPECT_EQ(
        decode_pldm_rde_operation_complete_resp(nullptr, respLen, &decoded),
        -EINVAL);
    EXPECT_EQ(decode_pldm_rde_operation_complete_resp(msg, respLen, nullptr),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_operation_status_req req = {};
    req.resource_id = 0x0a0b0c0d;
    req.operation_id = 0x8042;

    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_STATUS_REQ_BYTES> reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_OPERATION_STATUS_REQ_BYTES;
    ASSERT_EQ(encode_pldm_rde_operation_status_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, PLDM_RDE_OPERATION_STATUS_REQ_BYTES);

    // DSP0218 Table 68: uint32 ResourceID (LE), rdeOpID OperationID (LE)
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, PLDM_RDE_OPERATION_STATUS_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>(
            {0x0d, 0x0c, 0x0b, 0x0a, 0x42, 0x80}));

    struct pldm_rde_operation_status_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_status_req(
                  msg, PLDM_RDE_OPERATION_STATUS_REQ_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.resource_id, req.resource_id);
    EXPECT_EQ(decoded.operation_id, req.operation_id);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, encodeDecodeResponseRoundTrip)
{
    const char etag[] = "\"v9\"";
    const uint8_t payload[] = {0x01, 0x02};

    struct pldm_rde_operation_status_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_RUNNING;
    resp.completion_percentage = 42;
    resp.completion_time_seconds = 0xffffffff;
    // Non-zero, so an encoder that skips the field fails on the zeroed buffer
    resp.operation_execution_flags.byte = 0x01; // TaskSpawned
    resp.result_transfer_handle = 0x11223344;
    resp.permission_flags.byte = 0x03;
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);
    resp.response_payload.ptr = payload;
    resp.response_payload.length = sizeof(payload);

    const size_t payloadLen = PLDM_RDE_OPERATION_STATUS_RESP_FIXED_BYTES +
                              PLDM_RDE_VARSTRING_HEADER_BYTES + sizeof(etag) +
                              sizeof(payload);
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_status_resp(0, &resp, msg, &encLen), 0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 68, same layout as Table 64: CC, OperationStatus,
    // CompletionPercentage, CompletionTimeSeconds(4), OperationExecutionFlags,
    // ResultTransferHandle(4), PermissionFlags, ResponsePayloadLength(4),
    // ETag varstring {format, length incl. NULL, data}, ResponsePayload
    constexpr uint8_t utf8 = PLDM_RDE_VARSTRING_UTF_8;
    constexpr uint8_t running = PLDM_RDE_OPERATION_STATUS_RUNNING;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {PLDM_SUCCESS, running, 42,   0xff, 0xff, 0xff, 0xff,
                     0x01,         0x44,    0x33, 0x22, 0x11, 0x03, 0x02,
                     0x00,         0x00,    0x00, utf8, 5,    '"',  'v',
                     '9',          '"',     '\0', 0x01, 0x02}));

    struct pldm_rde_operation_status_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_status_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.operation_status, PLDM_RDE_OPERATION_STATUS_RUNNING);
    EXPECT_EQ(decoded.completion_percentage, 42);
    EXPECT_EQ(decoded.completion_time_seconds, 0xffffffffU);
    EXPECT_EQ(decoded.operation_execution_flags.byte, 0x01);
    EXPECT_EQ(decoded.result_transfer_handle, 0x11223344U);
    EXPECT_EQ(decoded.permission_flags.byte, 0x03);
    ASSERT_EQ(decoded.etag.string_data.length, sizeof(etag));
    EXPECT_EQ(0, memcmp(decoded.etag.string_data.ptr, etag, sizeof(etag)));
    ASSERT_EQ(decoded.response_payload.length, sizeof(payload));
    EXPECT_EQ(0,
              memcmp(decoded.response_payload.ptr, payload, sizeof(payload)));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, responseCarriesAllFieldsOnError)
{
    // DSP0218 12.5: even with a non-SUCCESS CompletionCode, all fields of the
    // Response Data shall be returned. An Operation that has not been
    // triggered returns a NULL-only ETag per DSP0218 Table 64.
    const char etag[] = "";

    struct pldm_rde_operation_status_resp resp = {};
    resp.completion_code = PLDM_RDE_CC_ERROR_UNSUPPORTED;
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_INACTIVE;
    resp.completion_time_seconds = UINT32_MAX;
    resp.result_transfer_handle = UINT32_MAX;
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);

    // The error response is the full body, not just the completion code.
    const size_t payloadLen = PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES;
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_status_resp(0, &resp, msg, &respLen),
              0);
    EXPECT_EQ(respLen, payloadLen);
    EXPECT_EQ(msg->payload[0], PLDM_RDE_CC_ERROR_UNSUPPORTED);

    struct pldm_rde_operation_status_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_status_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_RDE_CC_ERROR_UNSUPPORTED);
    EXPECT_EQ(decoded.operation_status, PLDM_RDE_OPERATION_STATUS_INACTIVE);
    EXPECT_EQ(decoded.completion_time_seconds, UINT32_MAX);
    EXPECT_EQ(decoded.result_transfer_handle, UINT32_MAX);
    ASSERT_EQ(decoded.etag.string_data.length, sizeof(etag));
    EXPECT_EQ(decoded.etag.string_data.ptr[0], '\0');
    EXPECT_EQ(decoded.response_payload.length, 0U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, decodeResponseRejectsCompletionCodeOnlyFrame)
{
    // DSP0218 12.5 requires every Response Data field even on error, so a
    // one-byte error response is too short to decode.
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_RDE_CC_ERROR_UNSUPPORTED;

    struct pldm_rde_operation_status_resp decoded = {};
    EXPECT_NE(decode_pldm_rde_operation_status_resp(msg, 1, &decoded), 0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
// DSP0218 Table 68 defines the RDEOperationStatus response to be byte-identical
// to the RDEOperationInit response; the two encoders share a helper, so their
// payloads must match for equal field values.
TEST(RDEOperationStatus, responseBodyMatchesOperationInit)
{
    const char etag[] = "\"same\"";
    const uint8_t payload[] = {0xde, 0xad, 0xbe, 0xef};

    const size_t payloadLen = PLDM_RDE_OPERATION_INIT_RESP_FIXED_BYTES +
                              PLDM_RDE_VARSTRING_HEADER_BYTES + sizeof(etag) +
                              sizeof(payload);

    struct pldm_rde_operation_status_resp sResp = {};
    sResp.completion_code = PLDM_SUCCESS;
    sResp.operation_status = PLDM_RDE_OPERATION_STATUS_COMPLETED;
    sResp.completion_percentage = 100;
    sResp.completion_time_seconds = 7;
    sResp.operation_execution_flags.byte = 0x04;
    sResp.result_transfer_handle = 0x55667788;
    sResp.permission_flags.byte = 0x21;
    sResp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    sResp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    sResp.etag.string_data.length = sizeof(etag);
    sResp.response_payload.ptr = payload;
    sResp.response_payload.length = sizeof(payload);

    struct pldm_rde_operation_init_resp iResp = {};
    iResp.completion_code = sResp.completion_code;
    iResp.operation_status = sResp.operation_status;
    iResp.completion_percentage = sResp.completion_percentage;
    iResp.completion_time_seconds = sResp.completion_time_seconds;
    iResp.operation_execution_flags = sResp.operation_execution_flags;
    iResp.result_transfer_handle = sResp.result_transfer_handle;
    iResp.permission_flags = sResp.permission_flags;
    iResp.etag = sResp.etag;
    iResp.response_payload = sResp.response_payload;

    std::vector<uint8_t> sMsg(hdrSize + payloadLen, 0);
    std::vector<uint8_t> iMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* sm = reinterpret_cast<pldm_msg*>(sMsg.data());
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* im = reinterpret_cast<pldm_msg*>(iMsg.data());

    size_t sLen = payloadLen;
    size_t iLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_status_resp(0, &sResp, sm, &sLen), 0);
    ASSERT_EQ(encode_pldm_rde_operation_init_resp(0, &iResp, im, &iLen), 0);
    ASSERT_EQ(sLen, iLen);
    // The payloads (all bytes after the PLDM header) must be identical.
    EXPECT_EQ(0, memcmp(sm->payload, im->payload, sLen));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, requestRejectsBadArgs)
{
    struct pldm_rde_operation_status_req req = {};
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_STATUS_REQ_BYTES> reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_OPERATION_STATUS_REQ_BYTES;
    EXPECT_EQ(encode_pldm_rde_operation_status_req(0, nullptr, msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(encode_pldm_rde_operation_status_req(0, &req, msg, nullptr),
              -EINVAL);

    // A buffer smaller than the fixed request size is rejected.
    size_t shortLen = PLDM_RDE_OPERATION_STATUS_REQ_BYTES - 1;
    EXPECT_EQ(encode_pldm_rde_operation_status_req(0, &req, msg, &shortLen),
              -EOVERFLOW);

    struct pldm_rde_operation_status_req decoded = {};
    EXPECT_EQ(decode_pldm_rde_operation_status_req(nullptr, reqLen, &decoded),
              -EINVAL);
    EXPECT_EQ(decode_pldm_rde_operation_status_req(
                  msg, PLDM_RDE_OPERATION_STATUS_REQ_BYTES - 1, &decoded),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, responseRejectsBadArgs)
{
    std::array<uint8_t, hdrSize + 64> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    size_t respLen = 64;

    EXPECT_EQ(encode_pldm_rde_operation_status_resp(0, nullptr, msg, &respLen),
              -EINVAL);

    // A success response with an empty etag is rejected: the etag must
    // include the NULL terminator.
    struct pldm_rde_operation_status_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    const char etag[] = "x";
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = 0;
    EXPECT_EQ(encode_pldm_rde_operation_status_resp(0, &resp, msg, &respLen),
              -EINVAL);

    // A non-empty response payload with a null pointer is rejected.
    resp.etag.string_data.length = sizeof(etag);
    resp.response_payload.ptr = nullptr;
    resp.response_payload.length = 4;
    EXPECT_EQ(encode_pldm_rde_operation_status_resp(0, &resp, msg, &respLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, decodeResponseRejectsMissingEtag)
{
    // A success response must carry the mandatory NULL-terminated ETag, so a
    // payload shorter than PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES is
    // rejected before any field is parsed.
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_STATUS_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;

    struct pldm_rde_operation_status_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_operation_status_resp(
                  msg, PLDM_RDE_OPERATION_STATUS_RESP_FIXED_BYTES, &decoded),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, responseRejectsUndefinedOperationStatus)
{
    // The RDEOperationStatus response shares its body encoder with
    // RDEOperationInit per DSP0218 Table 68, so the Table 64 enum8 range
    // 0..7 is enforced here too.
    const char etag[] = "";

    struct pldm_rde_operation_status_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_MAX + 1; // 8, reserved
    resp.etag.string_format = PLDM_RDE_VARSTRING_UTF_8;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    resp.etag.string_data.ptr = reinterpret_cast<const uint8_t*>(etag);
    resp.etag.string_data.length = sizeof(etag);

    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES;
    EXPECT_EQ(encode_pldm_rde_operation_status_resp(0, &resp, msg, &respLen),
              -EINVAL);

    // The last defined status still encodes, so the bound is not off by one.
    resp.operation_status = PLDM_RDE_OPERATION_STATUS_ABANDONED; // 7
    respLen = PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES;
    EXPECT_EQ(encode_pldm_rde_operation_status_resp(0, &resp, msg, &respLen),
              0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationStatus, decodeResponseRejectsUndefinedOperationStatus)
{
    // A polled Operation reporting a reserved OperationStatus is rejected,
    // per the DSP0218 Table 64 enum8 range the shared body decoder enforces.
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 0xff; // OperationStatus, the second body byte
    // The mandatory NULL-only ETag varstring follows the fixed prefix.
    msg->payload[PLDM_RDE_OPERATION_STATUS_RESP_FIXED_BYTES] =
        PLDM_RDE_VARSTRING_UTF_8;
    msg->payload[PLDM_RDE_OPERATION_STATUS_RESP_FIXED_BYTES + 1] = 1;
    msg->payload[PLDM_RDE_OPERATION_STATUS_RESP_FIXED_BYTES + 2] = '\0';

    struct pldm_rde_operation_status_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_operation_status_resp(
                  msg, PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES, &decoded),
              -EPROTO);

    // The same frame carrying the last defined status decodes.
    msg->payload[1] = PLDM_RDE_OPERATION_STATUS_ABANDONED; // 7
    EXPECT_EQ(decode_pldm_rde_operation_status_resp(
                  msg, PLDM_RDE_OPERATION_STATUS_RESP_MIN_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.operation_status, PLDM_RDE_OPERATION_STATUS_ABANDONED);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, encodeDecodeRequestRoundTrip)
{
    std::array<uint8_t, hdrSize + 4> reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = 0;
    ASSERT_EQ(encode_pldm_rde_operation_enumerate_req(0, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, 0U);

    EXPECT_EQ(decode_pldm_rde_operation_enumerate_req(msg, 0), 0);
    // The request carries no parameters, so a non-empty payload is rejected.
    EXPECT_NE(decode_pldm_rde_operation_enumerate_req(msg, 4), 0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, encodeDecodeResponseRoundTripWalksEntries)
{
    std::array<struct pldm_rde_op_entry, 2> operations{};
    operations[0].resource_id = 0x00001111;
    operations[0].operation_id = 0x8001;
    operations[0].operation_type = PLDM_RDE_OPERATION_TYPE_READ;
    operations[1].resource_id = 0x00002222;
    operations[1].operation_id = 0x8002;
    operations[1].operation_type = PLDM_RDE_OPERATION_TYPE_UPDATE;

    const size_t payloadLen = PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES +
                              2 * PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES;
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    struct pldm_rde_operation_enumerate_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_count = 2;

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_operation_enumerate_resp(
                  0, &resp, operations.data(), msg, &encLen),
              0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 70, LE: CC, OperationCount(2), then per entry
    // ResourceID(4), OperationID(2), OperationType
    constexpr uint8_t read = PLDM_RDE_OPERATION_TYPE_READ;
    constexpr uint8_t update = PLDM_RDE_OPERATION_TYPE_UPDATE;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {PLDM_SUCCESS, 0x02, 0x00, 0x11, 0x11, 0x00, 0x00, 0x01,
                     0x80, read, 0x22, 0x22, 0x00, 0x00, 0x02, 0x80, update}));

    struct pldm_rde_operation_enumerate_resp decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_operation_enumerate_resp(msg, payloadLen, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.operation_count, 2);

    std::vector<struct pldm_rde_op_entry> got;
    struct pldm_rde_op_entry entry = {};
    int rc = 0;
    foreach_pldm_rde_op_entry(decoded, entry, rc)
    {
        got.push_back(entry);
    }
    ASSERT_EQ(rc, 0);
    ASSERT_EQ(got.size(), 2U);
    EXPECT_EQ(got[0].resource_id, operations[0].resource_id);
    EXPECT_EQ(got[0].operation_id, operations[0].operation_id);
    EXPECT_EQ(got[0].operation_type, operations[0].operation_type);
    EXPECT_EQ(got[1].resource_id, operations[1].resource_id);
    EXPECT_EQ(got[1].operation_id, operations[1].operation_id);
    EXPECT_EQ(got[1].operation_type, operations[1].operation_type);

    // The entries can be walked again: the macro re-inits from decoded.
    size_t secondPass = 0;
    foreach_pldm_rde_op_entry(decoded, entry, rc)
    {
        secondPass++;
    }
    ASSERT_EQ(rc, 0);
    EXPECT_EQ(secondPass, 2U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, responseEmptyWhenCountZero)
{
    std::array<uint8_t, hdrSize + PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    struct pldm_rde_operation_enumerate_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_count = 0;

    size_t encLen = PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES;
    ASSERT_EQ(encode_pldm_rde_operation_enumerate_resp(0, &resp, nullptr, msg,
                                                       &encLen),
              0);
    EXPECT_EQ(encLen, PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES);

    struct pldm_rde_operation_enumerate_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_enumerate_resp(msg, encLen, &decoded),
              0);
    EXPECT_EQ(decoded.operation_count, 0);

    size_t n = 0;
    struct pldm_rde_op_entry entry = {};
    int rc = 0;
    foreach_pldm_rde_op_entry(decoded, entry, rc)
    {
        n++;
    }
    EXPECT_EQ(rc, 0);
    EXPECT_EQ(n, 0U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, responseErrorIsCompletionCodeOnly)
{
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    struct pldm_rde_operation_enumerate_resp resp = {};
    resp.completion_code = PLDM_ERROR;
    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_operation_enumerate_resp(0, &resp, nullptr, msg,
                                                       &respLen),
              0);
    EXPECT_EQ(respLen, 1U);

    struct pldm_rde_operation_enumerate_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_operation_enumerate_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_ERROR);
    EXPECT_EQ(decoded.operation_count, 0);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, responseRejectsTruncatedEntries)
{
    // Encode two Operations, then decode claiming a payload that holds only
    // one: the fixed-size entries must exactly fill the trailing bytes.
    std::array<struct pldm_rde_op_entry, 2> operations{};
    operations[0].operation_type = PLDM_RDE_OPERATION_TYPE_READ;
    operations[1].operation_type = PLDM_RDE_OPERATION_TYPE_READ;

    const size_t fullLen = PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES +
                           2 * PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES;
    std::vector<uint8_t> respMsg(hdrSize + fullLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    struct pldm_rde_operation_enumerate_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.operation_count = 2;
    size_t encLen = fullLen;
    ASSERT_EQ(encode_pldm_rde_operation_enumerate_resp(
                  0, &resp, operations.data(), msg, &encLen),
              0);

    // operation_count is 2 in the buffer, but only one entry's worth of
    // trailing bytes is presented.
    const size_t shortLen = PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES +
                            PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES;
    struct pldm_rde_operation_enumerate_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_operation_enumerate_resp(msg, shortLen, &decoded),
              -EBADMSG);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, entryDecodeRejectsUndefinedOperationType)
{
    // OperationType must be one DSP0218 Table 64 defines, so an entry
    // carrying 7 is rejected while walking the response.
    const size_t payloadLen = PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES +
                              PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES;
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] = 1; // operation_count, little-endian uint16
    msg->payload[2] = 0;
    // The entry's resource_id and operation_id stay zero; operation_type is
    // the last byte of the 7-byte entry.
    msg->payload[PLDM_RDE_OPERATION_ENUMERATE_RESP_FIXED_BYTES +
                 PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES - 1] =
        PLDM_RDE_OPERATION_TYPE_MAX + 1; // 7, one past OPERATION_ACTION

    struct pldm_rde_operation_enumerate_resp decoded = {};
    ASSERT_EQ(
        decode_pldm_rde_operation_enumerate_resp(msg, payloadLen, &decoded), 0);
    ASSERT_EQ(decoded.operation_count, 1);

    struct pldm_rde_op_entry entry = {};
    int rc = 0;
    size_t walked = 0;
    foreach_pldm_rde_op_entry(decoded, entry, rc)
    {
        walked++;
    }
    EXPECT_EQ(rc, -EPROTO);
    EXPECT_EQ(walked, 0U); // the loop body never runs for a rejected entry
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEOperationEnumerate, entryDecodeFailureLeavesIteratorUnchanged)
{
    // A rejected entry must not advance the iterator, so a caller can
    // inspect or skip it from where the failed decode started.
    std::array<uint8_t, PLDM_RDE_OPERATION_ENUMERATE_ENTRY_BYTES> wire{};
    wire.back() = PLDM_RDE_OPERATION_TYPE_MAX + 1; // 7, an undefined type

    struct pldm_rde_operation_enumerate_iter iter = {};
    iter.field.ptr = wire.data();
    iter.field.length = wire.size();
    iter.count = 1;

    struct pldm_rde_op_entry entry = {};
    EXPECT_EQ(decode_pldm_rde_op_entry_from_iter(&iter, &entry), -EPROTO);
    EXPECT_EQ(iter.field.ptr, wire.data());
    EXPECT_EQ(iter.field.length, 7U); // one 7-byte entry, not consumed
    EXPECT_EQ(iter.count, 1U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, encodeDecodeRequestRoundTripFinalChunk)
{
    const uint8_t data[] = {0x11, 0x22, 0x33, 0x44, 0x55};
    struct pldm_rde_multipart_send_req req = {};
    req.data_transfer_handle = 0x01020304;
    req.operation_id = 0x8001;
    req.transfer_flag = PLDM_RDE_TRANSFER_FLAG_START_AND_END;
    req.next_data_transfer_handle = 0;
    req.data.ptr = data;
    req.data.length = sizeof(data);
    req.data_integrity_checksum = 0xdeadbeef;

    const size_t payloadLen = PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES +
                              sizeof(data) + sizeof(uint32_t);
    std::vector<uint8_t> reqMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_multipart_send_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, payloadLen);

    // DSP0218 Table 71, LE: DataTransferHandle(4), OperationID(2),
    // TransferFlag, NextDataTransferHandle(4), DataLengthBytes(4) counting
    // the data plus the checksum, Data, DataIntegrityChecksum(4)
    constexpr uint8_t startAndEnd = PLDM_RDE_TRANSFER_FLAG_START_AND_END;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {0x04, 0x03, 0x02, 0x01, 0x01, 0x80, startAndEnd, 0x00,
                     0x00, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00,        0x11,
                     0x22, 0x33, 0x44, 0x55, 0xef, 0xbe, 0xad,        0xde}));

    struct pldm_rde_multipart_send_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_send_req(msg, payloadLen, &decoded), 0);
    EXPECT_EQ(decoded.data_transfer_handle, req.data_transfer_handle);
    EXPECT_EQ(decoded.operation_id, req.operation_id);
    EXPECT_EQ(decoded.transfer_flag, req.transfer_flag);
    EXPECT_EQ(decoded.next_data_transfer_handle, req.next_data_transfer_handle);
    ASSERT_EQ(decoded.data.length, sizeof(data));
    EXPECT_EQ(0, memcmp(decoded.data.ptr, data, sizeof(data)));
    EXPECT_EQ(decoded.data_integrity_checksum, 0xdeadbeefU);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, encodeDecodeRequestRoundTripMiddleChunk)
{
    const uint8_t data[] = {0xaa, 0xbb};
    struct pldm_rde_multipart_send_req req = {};
    req.data_transfer_handle = 5;
    req.operation_id = 0x8002;
    req.transfer_flag = PLDM_RDE_TRANSFER_FLAG_MIDDLE;
    req.next_data_transfer_handle = 6;
    req.data.ptr = data;
    req.data.length = sizeof(data);
    // A checksum is not emitted for a non-final chunk, so this is ignored.
    req.data_integrity_checksum = 0x99999999;

    const size_t payloadLen =
        PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES + sizeof(data);
    std::vector<uint8_t> reqMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_multipart_send_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, payloadLen);

    // DSP0218 Table 71: no DataIntegrityChecksum on a non-final chunk, so
    // DataLengthBytes counts the data alone
    constexpr uint8_t middle = PLDM_RDE_TRANSFER_FLAG_MIDDLE;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {0x05, 0x00, 0x00, 0x00, 0x02, 0x80, middle, 0x06, 0x00,
                     0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0xaa, 0xbb}));

    struct pldm_rde_multipart_send_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_send_req(msg, payloadLen, &decoded), 0);
    EXPECT_EQ(decoded.transfer_flag, PLDM_RDE_TRANSFER_FLAG_MIDDLE);
    ASSERT_EQ(decoded.data.length, sizeof(data));
    EXPECT_EQ(0, memcmp(decoded.data.ptr, data, sizeof(data)));
    // No checksum is present on the wire for a non-final chunk.
    EXPECT_EQ(decoded.data_integrity_checksum, 0U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, encodeDecodeRequestRoundTripChecksumOnlyEndChunk)
{
    // DSP0218 Table 71: the Data bytes "shall be omitted if only the
    // DataIntegrityChecksum is present", which happens when appending the
    // checksum to the previous chunk would exceed the maximum chunk size.
    struct pldm_rde_multipart_send_req req = {};
    req.data_transfer_handle = 0x01020304;
    req.operation_id = 0x8001;
    req.transfer_flag = PLDM_RDE_TRANSFER_FLAG_END;
    req.next_data_transfer_handle = 0;
    req.data.ptr = nullptr;
    req.data.length = 0;
    req.data_integrity_checksum = 0xdeadbeef;

    const size_t payloadLen =
        PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES + sizeof(uint32_t);
    std::vector<uint8_t> reqMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_multipart_send_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, payloadLen);

    // DataLengthBytes counts the checksum alone, so it is 4 with no Data.
    constexpr uint8_t end = PLDM_RDE_TRANSFER_FLAG_END;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {0x04, 0x03, 0x02, 0x01, 0x01, 0x80, end, 0x00, 0x00, 0x00,
                     0x00, 0x04, 0x00, 0x00, 0x00, 0xef, 0xbe, 0xad, 0xde}));

    struct pldm_rde_multipart_send_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_send_req(msg, payloadLen, &decoded), 0);
    EXPECT_EQ(decoded.transfer_flag, req.transfer_flag);
    // The checksum is stripped from the span, leaving no data.
    EXPECT_EQ(decoded.data.length, 0U);
    EXPECT_EQ(decoded.data_integrity_checksum, 0xdeadbeefU);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, decodeRequestRejectsTruncatedChecksum)
{
    // DSP0218 Table 71: "The DataIntegrityChecksum shall not be split across
    // multiple chunks", so a final chunk whose DataLengthBytes cannot hold a
    // whole checksum is malformed.
    const size_t payloadLen =
        PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES + sizeof(uint32_t);
    std::vector<uint8_t> reqMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    msg->payload[6] = PLDM_RDE_TRANSFER_FLAG_END;
    // DataLengthBytes = 3, one byte short of the 4-byte checksum.
    msg->payload[11] = 0x03;

    struct pldm_rde_multipart_send_req decoded = {};
    EXPECT_EQ(decode_pldm_rde_multipart_send_req(msg, payloadLen, &decoded),
              -EBADMSG);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, requestRejectsBadArgs)
{
    pldm_msg msg{};
    size_t reqLen = PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES;

    struct pldm_rde_multipart_send_req req = {};
    req.transfer_flag =
        PLDM_RDE_TRANSFER_FLAG_MAX + 1; // invalid transferFlag: MAX + 1
    EXPECT_EQ(encode_pldm_rde_multipart_send_req(0, &req, &msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(encode_pldm_rde_multipart_send_req(0, nullptr, &msg, &reqLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, requestRejectsDataLengthOverflowingUint32)
{
    // DataLengthBytes is a uint32 counting the data plus the 4-byte checksum,
    // so data one byte past UINT32_MAX - 4 cannot be represented and must be
    // rejected before the header is written.
    const uint8_t data[] = {0xaa};
    struct pldm_rde_multipart_send_req req = {};
    req.transfer_flag = PLDM_RDE_TRANSFER_FLAG_END; // carries a checksum
    req.data.ptr = data;
    req.data.length = static_cast<size_t>(UINT32_MAX) - 3;

    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_MULTIPART_SEND_REQ_FIXED_BYTES;
    EXPECT_EQ(encode_pldm_rde_multipart_send_req(0, &req, msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(reqMsg, decltype(reqMsg){});

    // UINT32_MAX - 4 is the largest representable length, so it passes the
    // guard and fails only on the undersized buffer.
    req.data.length = static_cast<size_t>(UINT32_MAX) - 4;
    EXPECT_EQ(encode_pldm_rde_multipart_send_req(0, &req, msg, &reqLen),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, encodeDecodeResponseRoundTrip)
{
    struct pldm_rde_multipart_send_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.transfer_operation = PLDM_RDE_TRANSFER_OPERATION_NEXT_PART;

    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_SEND_RESP_BYTES> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_MULTIPART_SEND_RESP_BYTES;
    ASSERT_EQ(encode_pldm_rde_multipart_send_resp(0, &resp, msg, &respLen), 0);
    EXPECT_EQ(respLen, PLDM_RDE_MULTIPART_SEND_RESP_BYTES);

    // DSP0218 Table 71: enum8 CompletionCode, enum8 TransferOperation
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, PLDM_RDE_MULTIPART_SEND_RESP_BYTES),
        testing::ElementsAreArray<uint8_t>(
            {PLDM_SUCCESS, PLDM_RDE_TRANSFER_OPERATION_NEXT_PART}));

    struct pldm_rde_multipart_send_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_send_resp(msg, respLen, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.transfer_operation,
              PLDM_RDE_TRANSFER_OPERATION_NEXT_PART);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
// DSP0218 Table 71 keeps the TransferOperation field in a BAD_CHECKSUM
// response so the RDE Device can request a restart, unlike every other error.
TEST(RDEMultipartSend, responseBadChecksumCarriesTransferOperation)
{
    struct pldm_rde_multipart_send_resp resp = {};
    resp.completion_code = PLDM_RDE_CC_ERROR_BAD_CHECKSUM;
    resp.transfer_operation = PLDM_RDE_TRANSFER_OPERATION_FIRST_PART;

    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_SEND_RESP_BYTES> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_MULTIPART_SEND_RESP_BYTES;
    ASSERT_EQ(encode_pldm_rde_multipart_send_resp(0, &resp, msg, &respLen), 0);
    EXPECT_EQ(respLen, PLDM_RDE_MULTIPART_SEND_RESP_BYTES);

    struct pldm_rde_multipart_send_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_send_resp(msg, respLen, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_RDE_CC_ERROR_BAD_CHECKSUM);
    EXPECT_EQ(decoded.transfer_operation,
              PLDM_RDE_TRANSFER_OPERATION_FIRST_PART);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartSend, responseOtherErrorIsCompletionCodeOnly)
{
    struct pldm_rde_multipart_send_resp resp = {};
    resp.completion_code = PLDM_RDE_CC_ERROR_UNEXPECTED;
    resp.transfer_operation = PLDM_RDE_TRANSFER_OPERATION_NEXT_PART;

    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_multipart_send_resp(0, &resp, msg, &respLen), 0);
    EXPECT_EQ(respLen, 1U);

    struct pldm_rde_multipart_send_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_send_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_RDE_CC_ERROR_UNEXPECTED);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, encodeDecodeRequestRoundTrip)
{
    struct pldm_rde_multipart_receive_req req = {};
    req.data_transfer_handle = 0x0a0b0c0d;
    req.operation_id = 0x8001;
    // Non-zero, so an encoder that skips the field fails on the zeroed buffer
    req.transfer_operation = PLDM_RDE_TRANSFER_OPERATION_NEXT_PART;

    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    size_t reqLen = PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES;
    ASSERT_EQ(encode_pldm_rde_multipart_receive_req(0, &req, msg, &reqLen), 0);
    EXPECT_EQ(reqLen, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES);

    // DSP0218 Table 72, LE: DataTransferHandle(4), OperationID(2),
    // TransferOperation
    constexpr uint8_t nextPart = PLDM_RDE_TRANSFER_OPERATION_NEXT_PART;
    EXPECT_THAT(
        std::span<uint8_t>(msg->payload, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES),
        testing::ElementsAreArray<uint8_t>(
            {0x0d, 0x0c, 0x0b, 0x0a, 0x01, 0x80, nextPart}));

    struct pldm_rde_multipart_receive_req decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_receive_req(
                  msg, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES, &decoded),
              0);
    EXPECT_EQ(decoded.data_transfer_handle, req.data_transfer_handle);
    EXPECT_EQ(decoded.operation_id, req.operation_id);
    EXPECT_EQ(decoded.transfer_operation, req.transfer_operation);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, requestRejectsBadArgs)
{
    pldm_msg msg{};
    size_t reqLen = PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES;

    // COMPLETE is valid for RDEMultipartSend but not for a receive request.
    struct pldm_rde_multipart_receive_req req = {};
    req.transfer_operation = PLDM_RDE_TRANSFER_OPERATION_COMPLETE;
    EXPECT_EQ(encode_pldm_rde_multipart_receive_req(0, &req, &msg, &reqLen),
              -EINVAL);
    EXPECT_EQ(encode_pldm_rde_multipart_receive_req(0, nullptr, &msg, &reqLen),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, decodeRequestRejectsBadTransferOperation)
{
    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES>
        reqMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(reqMsg.data());

    // COMPLETE is valid for RDEMultipartSend but not for a receive request.
    msg->payload[6] = PLDM_RDE_TRANSFER_OPERATION_COMPLETE;
    struct pldm_rde_multipart_receive_req decoded = {};
    EXPECT_EQ(decode_pldm_rde_multipart_receive_req(
                  msg, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES, &decoded),
              -EPROTO);

    // A value outside the enum entirely.
    msg->payload[6] = 0xff;
    EXPECT_EQ(decode_pldm_rde_multipart_receive_req(
                  msg, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES, &decoded),
              -EPROTO);

    EXPECT_EQ(decode_pldm_rde_multipart_receive_req(
                  nullptr, PLDM_RDE_MULTIPART_RECEIVE_REQ_BYTES, &decoded),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, decodeResponseRejectsBadTransferFlag)
{
    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;
    msg->payload[1] =
        PLDM_RDE_TRANSFER_FLAG_MAX + 1; // invalid transferFlag: MAX + 1

    struct pldm_rde_multipart_receive_resp decoded = {};
    EXPECT_EQ(decode_pldm_rde_multipart_receive_resp(
                  msg, PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES, &decoded),
              -EPROTO);

    // A DataLengthBytes smaller than the checksum the flag promises.
    msg->payload[1] = PLDM_RDE_TRANSFER_FLAG_END;
    msg->payload[6] = 2; // DataLengthBytes, below the 4-byte checksum
    EXPECT_EQ(decode_pldm_rde_multipart_receive_resp(
                  msg, PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES, &decoded),
              -EBADMSG);

    EXPECT_EQ(
        decode_pldm_rde_multipart_receive_resp(
            nullptr, PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES, &decoded),
        -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, responseRejectsBadArgsLeavingMsgUntouched)
{
    const uint8_t data[] = {0xaa};

    struct pldm_rde_multipart_receive_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.transfer_flag = PLDM_RDE_TRANSFER_FLAG_MAX + 1; // invalid

    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES;
    EXPECT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &respLen),
              -EINVAL);
    // Validation runs before the header is written, so the failed encode
    // leaves the message untouched.
    EXPECT_EQ(respMsg, decltype(respMsg){});

    // A non-empty data span with a null pointer is rejected the same way.
    resp.transfer_flag = PLDM_RDE_TRANSFER_FLAG_START;
    resp.data.ptr = nullptr;
    resp.data.length = sizeof(data);
    EXPECT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &respLen),
              -EINVAL);
    EXPECT_EQ(respMsg, decltype(respMsg){});
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, responseRejectsDataLengthOverflowingUint32)
{
    // DataLengthBytes is a uint32 counting the data plus the 4-byte checksum,
    // so data one byte past UINT32_MAX - 4 cannot be represented and must be
    // rejected before the header is written.
    const uint8_t data[] = {0xaa};
    struct pldm_rde_multipart_receive_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.transfer_flag = PLDM_RDE_TRANSFER_FLAG_END; // carries a checksum
    resp.data.ptr = data;
    resp.data.length = static_cast<size_t>(UINT32_MAX) - 3;

    std::array<uint8_t, hdrSize + PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES>
        respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES;
    EXPECT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &respLen),
              -EINVAL);
    EXPECT_EQ(respMsg, decltype(respMsg){});

    // UINT32_MAX - 4 is the largest representable length, so it passes the
    // guard and fails only on the undersized buffer.
    resp.data.length = static_cast<size_t>(UINT32_MAX) - 4;
    EXPECT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &respLen),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, encodeDecodeResponseRoundTripFinalChunk)
{
    const uint8_t data[] = {0x11, 0x22, 0x33};
    struct pldm_rde_multipart_receive_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.transfer_flag = PLDM_RDE_TRANSFER_FLAG_END;
    resp.next_data_transfer_handle = 0;
    resp.data.ptr = data;
    resp.data.length = sizeof(data);
    resp.data_integrity_checksum = 0xcafebabe;

    const size_t payloadLen = PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES +
                              sizeof(data) + sizeof(uint32_t);
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &encLen),
              0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 72, LE: CC, TransferFlag, NextDataTransferHandle(4),
    // DataLengthBytes(4) counting the data plus the checksum, Data,
    // DataIntegrityChecksum(4)
    constexpr uint8_t end = PLDM_RDE_TRANSFER_FLAG_END;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {PLDM_SUCCESS, end, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00,
                     0x00, 0x00, 0x11, 0x22, 0x33, 0xbe, 0xba, 0xfe, 0xca}));

    struct pldm_rde_multipart_receive_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_receive_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(decoded.transfer_flag, PLDM_RDE_TRANSFER_FLAG_END);
    ASSERT_EQ(decoded.data.length, sizeof(data));
    EXPECT_EQ(0, memcmp(decoded.data.ptr, data, sizeof(data)));
    EXPECT_EQ(decoded.data_integrity_checksum, 0xcafebabeU);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, encodeDecodeResponseRoundTripMiddleChunk)
{
    const uint8_t data[] = {0x77, 0x88, 0x99, 0xaa};
    struct pldm_rde_multipart_receive_resp resp = {};
    resp.completion_code = PLDM_SUCCESS;
    resp.transfer_flag = PLDM_RDE_TRANSFER_FLAG_MIDDLE;
    resp.next_data_transfer_handle = 0x12345678;
    resp.data.ptr = data;
    resp.data.length = sizeof(data);
    // A checksum is not emitted for a non-final chunk, so this is ignored.
    resp.data_integrity_checksum = 0x55555555;

    const size_t payloadLen =
        PLDM_RDE_MULTIPART_RECEIVE_RESP_FIXED_BYTES + sizeof(data);
    std::vector<uint8_t> respMsg(hdrSize + payloadLen, 0);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t encLen = payloadLen;
    ASSERT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &encLen),
              0);
    EXPECT_EQ(encLen, payloadLen);

    // DSP0218 Table 72: no DataIntegrityChecksum on a non-final chunk, so
    // DataLengthBytes counts the data alone
    constexpr uint8_t middle = PLDM_RDE_TRANSFER_FLAG_MIDDLE;
    EXPECT_THAT(std::span<uint8_t>(msg->payload, payloadLen),
                testing::ElementsAreArray<uint8_t>(
                    {PLDM_SUCCESS, middle, 0x78, 0x56, 0x34, 0x12, 0x04, 0x00,
                     0x00, 0x00, 0x77, 0x88, 0x99, 0xaa}));

    struct pldm_rde_multipart_receive_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_receive_resp(msg, payloadLen, &decoded),
              0);
    EXPECT_EQ(decoded.transfer_flag, PLDM_RDE_TRANSFER_FLAG_MIDDLE);
    EXPECT_EQ(decoded.next_data_transfer_handle, 0x12345678U);
    ASSERT_EQ(decoded.data.length, sizeof(data));
    EXPECT_EQ(0, memcmp(decoded.data.ptr, data, sizeof(data)));
    // No checksum is present on the wire for a non-final chunk.
    EXPECT_EQ(decoded.data_integrity_checksum, 0U);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, responseErrorIsCompletionCodeOnly)
{
    struct pldm_rde_multipart_receive_resp resp = {};
    resp.completion_code = PLDM_RDE_CC_ERROR_UNEXPECTED;

    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_multipart_receive_resp(0, &resp, msg, &respLen),
              0);
    EXPECT_EQ(respLen, 1U);

    struct pldm_rde_multipart_receive_resp decoded = {};
    ASSERT_EQ(decode_pldm_rde_multipart_receive_resp(msg, 1, &decoded), 0);
    EXPECT_EQ(decoded.completion_code, PLDM_RDE_CC_ERROR_UNEXPECTED);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
// DSP0218 Table 72 acknowledges an aborted transfer with a SUCCESS completion
// code and no further fields; a dedicated encoder emits that one-byte payload
// and a dedicated decoder reads it, because nothing on the wire marks the
// response as the acknowledgment.
TEST(RDEMultipartReceive, encodeDecodeAbortAcknowledgement)
{
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());

    size_t respLen = 1;
    ASSERT_EQ(encode_pldm_rde_multipart_receive_abort_resp(0, msg, &respLen),
              0);
    EXPECT_EQ(respLen, 1U);
    EXPECT_EQ(msg->payload[0], PLDM_SUCCESS);

    uint8_t completionCode = 0xff;
    ASSERT_EQ(decode_pldm_rde_multipart_receive_abort_resp(msg, respLen,
                                                           &completionCode),
              0);
    EXPECT_EQ(completionCode, PLDM_SUCCESS);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, abortAcknowledgementRejectsBadArgs)
{
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    uint8_t completionCode = 0;

    EXPECT_EQ(decode_pldm_rde_multipart_receive_abort_resp(nullptr, 1,
                                                           &completionCode),
              -EINVAL);
    EXPECT_EQ(decode_pldm_rde_multipart_receive_abort_resp(msg, 1, nullptr),
              -EINVAL);

    // The acknowledgment is exactly one byte, so trailing bytes are a
    // malformed frame.
    EXPECT_EQ(
        decode_pldm_rde_multipart_receive_abort_resp(msg, 2, &completionCode),
        -EBADMSG);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(RDEMultipartReceive, decodeResponseRejectsCompletionCodeOnlyFrame)
{
    // A one-byte SUCCESS payload is the aborted-transfer acknowledgment or a
    // truncated response, indistinguishable on the wire. The response decoder
    // rejects it rather than guessing; the caller that sent
    // TransferOperation ABORT uses the dedicated abort decoder instead.
    std::array<uint8_t, hdrSize + 1> respMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto* msg = reinterpret_cast<pldm_msg*>(respMsg.data());
    msg->payload[0] = PLDM_SUCCESS;

    struct pldm_rde_multipart_receive_resp decoded = {};
    EXPECT_NE(decode_pldm_rde_multipart_receive_resp(msg, 1, &decoded), 0);
}
#endif
