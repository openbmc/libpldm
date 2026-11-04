#include <endian.h>
#include <libpldm/base.h>
#include <libpldm/fru.h>

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <vector>

#include <gtest/gtest.h>

TEST(GetFruRecordTableMetadata, testGoodEncodeRequest)
{
    std::array<uint8_t, sizeof(pldm_msg)> requestMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto requestPtr = reinterpret_cast<pldm_msg*>(requestMsg.data());
    auto rc = encode_get_fru_record_table_metadata_req(
        0, requestPtr, PLDM_GET_FRU_RECORD_TABLE_METADATA_REQ_BYTES);
    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(requestPtr->hdr.request, PLDM_REQUEST);
    ASSERT_EQ(requestPtr->hdr.instance_id, 0u);
    ASSERT_EQ(requestPtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(requestPtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE_METADATA);
}

TEST(GetFruRecordTableMetadata, testBadEncodeRequest)
{
    auto rc = encode_get_fru_record_table_metadata_req(0, NULL, 0);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);
    std::array<uint8_t, sizeof(pldm_msg_hdr)> requestMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto requestPtr = reinterpret_cast<pldm_msg*>(requestMsg.data());
    rc = encode_get_fru_record_table_metadata_req(0, requestPtr, 1);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordTableMetadata, testGoodDecodeResponse)
{

    std::vector<uint8_t> responseMsg(
        sizeof(pldm_msg_hdr) + PLDM_GET_FRU_RECORD_TABLE_METADATA_RESP_BYTES);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());
    size_t payload_length = responseMsg.size() - sizeof(pldm_msg_hdr);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto response = reinterpret_cast<pldm_get_fru_record_table_metadata_resp*>(
        responsePtr->payload);

    responsePtr->hdr.request = PLDM_RESPONSE;
    responsePtr->hdr.instance_id = 0;
    responsePtr->hdr.type = PLDM_FRU;
    responsePtr->hdr.command = PLDM_GET_FRU_RECORD_TABLE_METADATA;
    response->completion_code = PLDM_SUCCESS;
    response->fru_data_major_version = 0x12;
    response->fru_data_minor_version = 0x21;
    response->fru_table_maximum_size = htole32(0x1234abcd);
    response->fru_table_length = htole32(0x56781234);
    response->total_record_set_identifiers = htole16(0x34ef);
    response->total_table_records = htole16(0xeeef);
    response->checksum = htole32(0x6543fa71);

    uint8_t completion_code = 0xff;
    uint8_t fru_data_major_version = 0x00;
    uint8_t fru_data_minor_version = 0x00;
    uint32_t fru_table_maximum_size = htole32(0x00000000);
    uint32_t fru_table_length = htole32(0x00000000);
    uint16_t total_record_set_identifiers = htole16(0x0000);
    uint16_t total_table_records = htole16(0x0000);
    uint32_t checksum = htole32(0x00000000);

    auto rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(completion_code, PLDM_SUCCESS);
    ASSERT_EQ(fru_data_major_version, 0x12u);
    ASSERT_EQ(fru_data_minor_version, 0x21u);
    ASSERT_EQ(fru_table_maximum_size, 0x1234abcdu);
    ASSERT_EQ(fru_table_length, 0x56781234u);
    ASSERT_EQ(total_record_set_identifiers, 0x34efu);
    ASSERT_EQ(total_table_records, 0xeeefu);
    ASSERT_EQ(checksum, 0x6543fa71u);

    response->fru_data_major_version = 0x00;
    response->fru_data_minor_version = 0x00;
    response->fru_table_maximum_size = htole32(0x00000000);
    response->fru_table_length = htole32(0x00000000);
    response->total_record_set_identifiers = htole16(0x0000);
    response->total_table_records = htole16(0x0000);
    response->checksum = htole32(0x00000000);
    fru_data_major_version = 0x00;
    fru_data_minor_version = 0x00;
    fru_table_maximum_size = htole32(0x00000000);
    fru_table_length = htole32(0x00000000);
    total_record_set_identifiers = htole16(0x0000);
    total_table_records = htole16(0x0000);
    checksum = htole32(0x00000000);
    response->completion_code = PLDM_ERROR_INVALID_LENGTH;
    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(responsePtr->hdr.request, PLDM_RESPONSE);
    ASSERT_EQ(responsePtr->hdr.instance_id, 0u);
    ASSERT_EQ(responsePtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(responsePtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE_METADATA);
    ASSERT_EQ(completion_code, PLDM_ERROR_INVALID_LENGTH);
    ASSERT_EQ(fru_data_major_version, 0x00u);
    ASSERT_EQ(fru_data_minor_version, 0x00u);
    ASSERT_EQ(fru_table_maximum_size, 0x00000000u);
    ASSERT_EQ(fru_table_length, 0x00000000u);
    ASSERT_EQ(total_record_set_identifiers, 0x0000u);
    ASSERT_EQ(total_table_records, 0x0000u);
    ASSERT_EQ(checksum, 0x00000000u);
}

TEST(GetFruRecordTableMetadata, testBadDecodeResponse)
{
    std::vector<uint8_t> responseMsg(
        sizeof(pldm_msg_hdr) + PLDM_GET_FRU_RECORD_TABLE_METADATA_RESP_BYTES);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());
    size_t payload_length = responseMsg.size() - sizeof(pldm_msg_hdr);
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto response = reinterpret_cast<pldm_get_fru_record_table_metadata_resp*>(
        responsePtr->payload);

    response->completion_code = PLDM_SUCCESS;
    response->fru_data_major_version = 0x12;
    response->fru_data_minor_version = 0x21;
    response->fru_table_maximum_size = htole32(0x1234abcd);
    response->fru_table_length = htole32(0x56781234);
    response->total_record_set_identifiers = htole16(0x34ef);
    response->total_table_records = htole16(0xeeef);
    response->checksum = htole32(0x6543fa71);

    uint8_t completion_code = 0xff;
    uint8_t fru_data_major_version = 0x00;
    uint8_t fru_data_minor_version = 0x00;
    uint32_t fru_table_maximum_size = htole32(0x00000000);
    uint32_t fru_table_length = htole32(0x00000000);
    uint16_t total_record_set_identifiers = htole16(0x0000);
    uint16_t total_table_records = htole16(0x0000);
    uint32_t checksum = htole32(0x00000000);

    auto rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, PLDM_GET_FRU_RECORD_TABLE_METADATA_RESP_BYTES + 2,
        &completion_code, &fru_data_major_version, &fru_data_minor_version,
        &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, NULL,
        &fru_data_minor_version, &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        NULL, &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, NULL, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, &fru_table_maximum_size, NULL,
        &total_record_set_identifiers, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, &fru_table_maximum_size, &fru_table_length,
        NULL, &total_table_records, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, NULL, &checksum);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_table_metadata_resp(
        responsePtr, payload_length, &completion_code, &fru_data_major_version,
        &fru_data_minor_version, &fru_table_maximum_size, &fru_table_length,
        &total_record_set_identifiers, &total_table_records, NULL);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);
}

TEST(GetFruRecordTableMetadata, testGoodEncodeResponse)
{

    std::array<uint8_t, sizeof(pldm_msg_hdr) +
                            PLDM_GET_FRU_RECORD_TABLE_METADATA_RESP_BYTES>
        responseMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());

    responsePtr->hdr.request = PLDM_RESPONSE;
    responsePtr->hdr.instance_id = 0;
    responsePtr->hdr.type = PLDM_FRU;
    responsePtr->hdr.command = PLDM_GET_FRU_RECORD_TABLE_METADATA;

    uint8_t completion_code = PLDM_SUCCESS;
    uint8_t fru_data_major_version = 0x12;
    uint8_t fru_data_minor_version = 0x21;
    uint32_t fru_table_maximum_size = htole32(0x1234abcd);
    uint32_t fru_table_length = htole32(0x56781234);
    uint16_t total_record_set_identifiers = htole16(0x34ef);
    uint16_t total_table_records = htole16(0xeeef);
    uint32_t checksum = htole32(0x6543fa71);

    auto rc = encode_get_fru_record_table_metadata_resp(
        0, completion_code, fru_data_major_version, fru_data_minor_version,
        fru_table_maximum_size, fru_table_length, total_record_set_identifiers,
        total_table_records, checksum, responsePtr);

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto response = reinterpret_cast<pldm_get_fru_record_table_metadata_resp*>(
        responsePtr->payload);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(responsePtr->hdr.request, PLDM_RESPONSE);
    ASSERT_EQ(responsePtr->hdr.instance_id, 0u);
    ASSERT_EQ(responsePtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(responsePtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE_METADATA);
    ASSERT_EQ(response->completion_code, PLDM_SUCCESS);
    ASSERT_EQ(response->fru_data_major_version, 0x12u);
    ASSERT_EQ(response->fru_data_minor_version, 0x21u);

    {
        uint32_t aligned = response->fru_table_maximum_size;
        ASSERT_EQ(aligned, 0x1234abcdu);
    }

    {
        uint32_t aligned = response->fru_table_length;
        ASSERT_EQ(aligned, 0x56781234u);
    }

    {
        uint16_t aligned = response->total_record_set_identifiers;
        ASSERT_EQ(aligned, 0x34efu);
    }

    {
        uint16_t aligned = response->total_table_records;
        ASSERT_EQ(aligned, 0xeeefu);
    }

    {
        uint32_t aligned = response->checksum;
        ASSERT_EQ(aligned, 0x6543fa71u);
    }

    response->fru_data_major_version = 0;
    response->fru_data_major_version = 0x00;
    response->fru_data_minor_version = 0x00;
    response->fru_table_maximum_size = htole32(0x00000000);
    response->fru_table_length = htole32(0x00000000);
    response->total_record_set_identifiers = htole16(0x0000);
    response->total_table_records = htole16(0x0000);
    response->checksum = htole32(0x00000000);
    completion_code = PLDM_ERROR_INVALID_DATA;
    rc = encode_get_fru_record_table_metadata_resp(
        0, completion_code, fru_data_major_version, fru_data_minor_version,
        fru_table_maximum_size, fru_table_length, total_record_set_identifiers,
        total_table_records, checksum, responsePtr);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(responsePtr->hdr.request, PLDM_RESPONSE);
    ASSERT_EQ(responsePtr->hdr.instance_id, 0u);
    ASSERT_EQ(responsePtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(responsePtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE_METADATA);
    ASSERT_EQ(completion_code, PLDM_ERROR_INVALID_DATA);
    ASSERT_EQ(response->fru_data_major_version, 0x00u);
    ASSERT_EQ(response->fru_data_minor_version, 0x00u);

    {
        uint32_t aligned = response->fru_table_maximum_size;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint32_t aligned = response->fru_table_length;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint16_t aligned = response->fru_table_length;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint16_t aligned = response->total_table_records;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint32_t aligned = response->checksum;
        ASSERT_EQ(aligned, 0);
    }
}

TEST(GetFruRecordTableMetadata, testBadEncodeResponse)
{
    std::array<uint8_t, sizeof(pldm_msg_hdr) +
                            PLDM_GET_FRU_RECORD_TABLE_METADATA_RESP_BYTES>
        responseMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());

    uint8_t completion_code = PLDM_SUCCESS;
    uint8_t fru_data_major_version = 0x12;
    uint8_t fru_data_minor_version = 0x21;
    uint32_t fru_table_maximum_size = htole32(0x1234abcd);
    uint32_t fru_table_length = htole32(0x56781234);
    uint16_t total_record_set_identifiers = htole16(0x34ef);
    uint16_t total_table_records = htole16(0xeeef);
    uint32_t checksum = htole32(0x6543fa71);

    auto rc = encode_get_fru_record_table_metadata_resp(
        0, completion_code, fru_data_major_version, fru_data_minor_version,
        fru_table_maximum_size, fru_table_length, total_record_set_identifiers,
        total_table_records, checksum, NULL);

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto response = reinterpret_cast<pldm_get_fru_record_table_metadata_resp*>(
        responsePtr->payload);

    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);
    ASSERT_EQ(completion_code, PLDM_SUCCESS);
    ASSERT_EQ(response->fru_data_major_version, 0x00u);
    ASSERT_EQ(response->fru_data_minor_version, 0x00u);

    {
        uint32_t aligned = response->fru_table_maximum_size;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint32_t aligned = response->fru_table_length;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint16_t aligned = response->fru_table_length;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint16_t aligned = response->total_table_records;
        ASSERT_EQ(aligned, 0);
    }

    {
        uint32_t aligned = response->checksum;
        ASSERT_EQ(aligned, 0);
    }
}

TEST(GetFruRecordTable, testGoodDecodeRequest)
{
    uint32_t data_transfer_handle = 31;
    uint8_t transfer_operation_flag = PLDM_GET_FIRSTPART;
    std::array<uint8_t,
               PLDM_GET_FRU_RECORD_TABLE_REQ_BYTES + sizeof(pldm_msg_hdr)>
        requestMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto requestPtr = reinterpret_cast<pldm_msg*>(requestMsg.data());
    size_t payload_length = requestMsg.size() - sizeof(pldm_msg_hdr);
    auto request =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<pldm_get_fru_record_table_req*>(requestPtr->payload);

    request->data_transfer_handle = htole32(data_transfer_handle);
    request->transfer_operation_flag = transfer_operation_flag;

    uint32_t ret_data_transfer_handle = 0;
    uint8_t ret_transfer_operation_flag = 0;

    // Invoke decode get FRU record table request api
    auto rc = decode_get_fru_record_table_req(requestPtr, payload_length,
                                              &ret_data_transfer_handle,
                                              &ret_transfer_operation_flag);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(data_transfer_handle, ret_data_transfer_handle);
    ASSERT_EQ(transfer_operation_flag, ret_transfer_operation_flag);
}

TEST(GetFruRecordTable, testBadDecodeRequest)
{
    uint32_t data_transfer_handle = 0x0;
    uint8_t transfer_operation_flag = PLDM_GET_FIRSTPART;

    std::array<uint8_t,
               sizeof(pldm_msg_hdr) + PLDM_GET_FRU_RECORD_TABLE_REQ_BYTES>
        requestMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto requestPtr = reinterpret_cast<pldm_msg*>(requestMsg.data());

    // Payload message is missing
    auto rc = decode_get_fru_record_table_req(NULL, 0, &data_transfer_handle,
                                              &transfer_operation_flag);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    // Payload length is invalid
    rc = decode_get_fru_record_table_req(requestPtr, 0, &data_transfer_handle,
                                         &transfer_operation_flag);
    ASSERT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordTable, testGoodEncodeResponse)
{
    uint8_t completion_code = 0;
    uint32_t next_data_transfer_handle = 32;
    uint8_t transfer_flag = PLDM_START_AND_END;

    std::vector<uint8_t> responseMsg(sizeof(pldm_msg) +
                                     PLDM_GET_FRU_RECORD_TABLE_MIN_RESP_BYTES);

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());
    auto response =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<pldm_get_fru_record_table_resp*>(responsePtr->payload);

    // Invoke encode get FRU record table response api
    auto rc = encode_get_fru_record_table_resp(0, completion_code,
                                               next_data_transfer_handle,
                                               transfer_flag, responsePtr);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(responsePtr->hdr.request, PLDM_RESPONSE);
    ASSERT_EQ(responsePtr->hdr.instance_id, 0u);
    ASSERT_EQ(responsePtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(responsePtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE);
    ASSERT_EQ(response->completion_code, PLDM_SUCCESS);
    ASSERT_EQ(le32toh(response->next_data_transfer_handle),
              next_data_transfer_handle);
    ASSERT_EQ(response->transfer_flag, transfer_flag);
}

TEST(GetFruRecordTable, testBadEncodeResponse)
{
    uint32_t next_data_transfer_handle = 32;
    uint8_t transfer_flag = PLDM_START_AND_END;

    std::vector<uint8_t> responseMsg(sizeof(pldm_msg_hdr) +
                                     PLDM_GET_FRU_RECORD_TABLE_MIN_RESP_BYTES);

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());
    auto rc = encode_get_fru_record_table_resp(
        0, PLDM_ERROR, next_data_transfer_handle, transfer_flag, responsePtr);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(responsePtr->hdr.request, PLDM_RESPONSE);
    ASSERT_EQ(responsePtr->hdr.instance_id, 0u);
    ASSERT_EQ(responsePtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(responsePtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE);
    ASSERT_EQ(responsePtr->payload[0], PLDM_ERROR);

    rc = encode_get_fru_record_table_resp(
        0, PLDM_SUCCESS, next_data_transfer_handle, transfer_flag, nullptr);

    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);
}

TEST(GetFruRecordTable, testGoodEncodeRequest)

{
    std::array<uint8_t,
               sizeof(pldm_msg_hdr) + PLDM_GET_FRU_RECORD_TABLE_REQ_BYTES>
        requestMsg{};

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto requestPtr = reinterpret_cast<pldm_msg*>(requestMsg.data());
    auto request =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<pldm_get_fru_record_table_req*>(requestPtr->payload);

    // Random value for data transfer handle and transfer operation flag
    uint32_t data_transfer_handle = 32;
    uint8_t transfer_operation_flag = PLDM_GET_FIRSTPART;

    // Invoke encode get FRU record table request api
    auto rc = encode_get_fru_record_table_req(
        0, data_transfer_handle, transfer_operation_flag, requestPtr,
        requestMsg.size() - sizeof(pldm_msg_hdr));

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(requestPtr->hdr.request, PLDM_REQUEST);
    ASSERT_EQ(requestPtr->hdr.instance_id, 0u);
    ASSERT_EQ(requestPtr->hdr.type, PLDM_FRU);
    ASSERT_EQ(requestPtr->hdr.command, PLDM_GET_FRU_RECORD_TABLE);

    {
        uint32_t reqDataTransferHandle = request->data_transfer_handle;
        ASSERT_EQ(le32toh(data_transfer_handle), reqDataTransferHandle);
    }

    ASSERT_EQ(transfer_operation_flag, request->transfer_operation_flag);
}

TEST(GetFruRecordTable, testBadEncodeRequest)

{
    uint32_t data_transfer_handle = 0x0;
    uint8_t transfer_operation_flag = PLDM_GET_FIRSTPART;

    std::array<uint8_t,
               sizeof(pldm_msg_hdr) + PLDM_GET_FRU_RECORD_TABLE_REQ_BYTES>
        requestMsg{};
    auto rc = encode_get_fru_record_table_req(
        0, data_transfer_handle, transfer_operation_flag, NULL,
        requestMsg.size() - sizeof(pldm_msg_hdr));

    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);
}

TEST(GetFruRecordTable, testGoodDecodeResponse)
{
    uint8_t completion_code = PLDM_SUCCESS;
    uint32_t next_data_transfer_handle = 0x16;
    uint8_t transfer_flag = PLDM_START_AND_END;
    std::vector<uint8_t> fru_record_table_data = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    std::vector<uint8_t> responseMsg(sizeof(pldm_msg_hdr) +
                                     PLDM_GET_FRU_RECORD_TABLE_MIN_RESP_BYTES +
                                     fru_record_table_data.size());

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());
    size_t payload_length = responseMsg.size() - sizeof(pldm_msg_hdr);
    auto response =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<pldm_get_fru_record_table_resp*>(responsePtr->payload);

    response->completion_code = completion_code;
    response->next_data_transfer_handle = htole32(next_data_transfer_handle);
    response->transfer_flag = transfer_flag;
    memcpy(response->fru_record_table_data, fru_record_table_data.data(),
           fru_record_table_data.size());

    uint8_t ret_completion_code = 0;
    uint32_t ret_next_data_transfer_handle = 0;
    uint8_t ret_transfer_flag = 0;
    std::vector<uint8_t> ret_fru_record_table_data(9, 0);
    size_t ret_fru_record_table_length = 0;

    // Invoke decode get FRU record table response api
    auto rc = decode_get_fru_record_table_resp(
        responsePtr, payload_length, &ret_completion_code,
        &ret_next_data_transfer_handle, &ret_transfer_flag,
        ret_fru_record_table_data.data(), &ret_fru_record_table_length);
    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(completion_code, ret_completion_code);
    ASSERT_EQ(next_data_transfer_handle, ret_next_data_transfer_handle);
    ASSERT_EQ(transfer_flag, ret_transfer_flag);
    ASSERT_EQ(0, memcmp(fru_record_table_data.data(),
                        ret_fru_record_table_data.data(),
                        ret_fru_record_table_length));
    ASSERT_EQ(fru_record_table_data.size(), ret_fru_record_table_length);
}

TEST(GetFruRecordTable, testBadDecodeResponse)
{
    uint8_t completion_code = 0;
    uint32_t next_data_transfer_handle = 0;
    uint8_t transfer_flag = PLDM_START_AND_END;
    std::vector<uint8_t> fru_record_table_data(9, 0);
    size_t fru_record_table_length = 0;

    std::vector<uint8_t> responseMsg(sizeof(pldm_msg_hdr) +
                                     PLDM_GET_FRU_RECORD_TABLE_MIN_RESP_BYTES +
                                     fru_record_table_data.size());

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto responsePtr = reinterpret_cast<pldm_msg*>(responseMsg.data());

    // Payload message is missing
    auto rc = decode_get_fru_record_table_resp(
        NULL, 0, &completion_code, &next_data_transfer_handle, &transfer_flag,
        fru_record_table_data.data(), &fru_record_table_length);

    ASSERT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    // Payload length is invalid
    rc = decode_get_fru_record_table_resp(
        responsePtr, 0, &completion_code, &next_data_transfer_handle,
        &transfer_flag, fru_record_table_data.data(), &fru_record_table_length);

    ASSERT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFRURecordByOption, testGoodEncodeRequest)
{
    uint8_t instanceId = 2;
    uint32_t dataTransferHandle = 3;
    uint16_t fruTableHandle = 4;
    uint16_t recordSetIdentifier = 5;
    uint8_t recordType = 6;
    uint8_t fieldType = 7;
    uint8_t transferOpFlag = 0;

    constexpr auto payLoadLength = sizeof(pldm_get_fru_record_by_option_req);

    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> request;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto reqMsg = reinterpret_cast<pldm_msg*>(request.data());

    auto rc = encode_get_fru_record_by_option_req(
        instanceId, dataTransferHandle, fruTableHandle, recordSetIdentifier,
        recordType, fieldType, transferOpFlag, reqMsg, payLoadLength);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(instanceId, reqMsg->hdr.instance_id);

    auto payLoadMsg =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<pldm_get_fru_record_by_option_req*>(reqMsg->payload);

    EXPECT_EQ(le32toh(payLoadMsg->data_transfer_handle), dataTransferHandle);
    EXPECT_EQ(le16toh(payLoadMsg->fru_table_handle), fruTableHandle);
    EXPECT_EQ(le16toh(payLoadMsg->record_set_identifier), recordSetIdentifier);
    EXPECT_EQ(payLoadMsg->record_type, recordType);
    EXPECT_EQ(payLoadMsg->field_type, fieldType);
    EXPECT_EQ(payLoadMsg->transfer_op_flag, transferOpFlag);
}

TEST(GetFRURecordByOption, testBadEncodeRequest)
{

    constexpr auto payLoadLength = sizeof(pldm_get_fru_record_by_option_req);

    auto rc = encode_get_fru_record_by_option_req(1, 2, 3, 4, 5, 6, 0, nullptr,
                                                  payLoadLength);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_DATA);
    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> request;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto reqMsg = reinterpret_cast<pldm_msg*>(request.data());

    rc = encode_get_fru_record_by_option_req(1, 2, 3, 4, 5, 6, 0, reqMsg,
                                             payLoadLength - 1);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFRURecordByOption, testGoodDecodeRequest)
{
    uint8_t instanceId = 2;
    uint32_t dataTransferHandle = 3;
    uint16_t fruTableHandle = 4;
    uint16_t recordSetIdentifier = 5;
    uint8_t recordType = 6;
    uint8_t fieldType = 7;
    uint8_t transferOpFlag = 0;

    constexpr auto payLoadLength = sizeof(pldm_get_fru_record_by_option_req);

    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> request;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto reqMsg = reinterpret_cast<pldm_msg*>(request.data());

    auto rc = encode_get_fru_record_by_option_req(
        instanceId, dataTransferHandle, fruTableHandle, recordSetIdentifier,
        recordType, fieldType, transferOpFlag, reqMsg, payLoadLength);

    EXPECT_EQ(rc, PLDM_SUCCESS);

    uint32_t retDataTransferHandle{};
    uint16_t retFruTableHandle{};
    uint16_t retRecordSetIdentifier{};
    uint8_t retRecordType{};
    uint8_t retFieldType{};
    uint8_t retTransferOpFlag{};

    rc = decode_get_fru_record_by_option_req(
        reqMsg, payLoadLength, &retDataTransferHandle, &retFruTableHandle,
        &retRecordSetIdentifier, &retRecordType, &retFieldType,
        &retTransferOpFlag);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(retDataTransferHandle, dataTransferHandle);
    EXPECT_EQ(retFruTableHandle, fruTableHandle);
    EXPECT_EQ(retRecordSetIdentifier, recordSetIdentifier);
    EXPECT_EQ(retRecordType, recordType);
    EXPECT_EQ(retFieldType, fieldType);
    EXPECT_EQ(retTransferOpFlag, transferOpFlag);
}

TEST(GetFRURecordByOption, testBadDecodeRequest)
{
    constexpr auto payLoadLength = sizeof(pldm_get_fru_record_by_option_req);
    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> request{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto reqMsg = reinterpret_cast<pldm_msg*>(request.data());

    uint32_t retDataTransferHandle{};
    uint16_t retFruTableHandle{};
    uint16_t retRecordSetIdentifier{};
    uint8_t retRecordType{};
    uint8_t retFieldType{};
    uint8_t retTransferOpFlag{};

    auto rc = decode_get_fru_record_by_option_req(
        reqMsg, payLoadLength - 1, &retDataTransferHandle, &retFruTableHandle,
        &retRecordSetIdentifier, &retRecordType, &retFieldType,
        &retTransferOpFlag);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);

    rc = decode_get_fru_record_by_option_req(
        reqMsg, payLoadLength - 1, nullptr, &retFruTableHandle,
        &retRecordSetIdentifier, &retRecordType, &retFieldType,
        &retTransferOpFlag);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_DATA);
}

TEST(GetFruRecordByOption, testGoodEncodeResponse)
{
    uint8_t completionCode = PLDM_SUCCESS;
    uint8_t instanceId = 2;
    uint32_t dataTransferHandle = 3;
    uint8_t transferFlag = 5;

    std::array<uint8_t, 5> fruData = {1, 2, 3, 4, 5};
    constexpr auto payLoadLength =
        sizeof(pldm_get_fru_record_by_option_resp) - 1 + fruData.size();

    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> response;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto respMsg = reinterpret_cast<pldm_msg*>(response.data());

    auto rc = encode_get_fru_record_by_option_resp(
        instanceId, completionCode, dataTransferHandle, transferFlag,
        fruData.data(), fruData.size(), respMsg, payLoadLength);

    auto payLoadMsg =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<pldm_get_fru_record_by_option_resp*>(respMsg->payload);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(payLoadMsg->completion_code, completionCode);
    EXPECT_EQ(payLoadMsg->next_data_transfer_handle,
              htole32(dataTransferHandle));
    EXPECT_EQ(payLoadMsg->transfer_flag, transferFlag);

    EXPECT_EQ(std::memcmp(payLoadMsg->fru_structure_data, fruData.data(),
                          fruData.size()),
              0);
}

TEST(GetFruRecordByOption, testBadEncodeResponse)
{
    uint8_t completionCode = PLDM_SUCCESS;
    uint8_t instanceId = 2;
    uint32_t dataTransferHandle = 3;
    uint8_t transferFlag = 5;

    std::array<uint8_t, 5> fruData = {1, 2, 3, 4, 5};
    constexpr auto payLoadLength =
        sizeof(pldm_get_fru_record_by_option_resp) - 1 + fruData.size();

    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> response;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto respMsg = reinterpret_cast<pldm_msg*>(response.data());

    auto rc = encode_get_fru_record_by_option_resp(
        instanceId, completionCode, dataTransferHandle, transferFlag, nullptr,
        fruData.size(), respMsg, payLoadLength);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = encode_get_fru_record_by_option_resp(
        instanceId, completionCode, dataTransferHandle, transferFlag,
        fruData.data(), fruData.size(), respMsg, payLoadLength - 1);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordByOption, testGoodDecodeResponse)
{
    uint8_t completionCode = PLDM_SUCCESS;
    uint8_t instanceId = 2;
    uint32_t dataTransferHandle = 3;
    uint8_t transferFlag = 5;

    std::array<uint8_t, 5> fruData = {1, 2, 3, 4, 5};
    constexpr auto payLoadLength =
        sizeof(pldm_get_fru_record_by_option_resp) - 1 + fruData.size();

    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> response;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto respMsg = reinterpret_cast<pldm_msg*>(response.data());

    auto rc = encode_get_fru_record_by_option_resp(
        instanceId, completionCode, dataTransferHandle, transferFlag,
        fruData.data(), fruData.size(), respMsg, payLoadLength);

    EXPECT_EQ(rc, PLDM_SUCCESS);

    uint8_t retCompletionCode;
    uint32_t retDataTransferHandle;
    uint8_t retTransferFlag;
    variable_field retFruData;

    rc = decode_get_fru_record_by_option_resp(
        respMsg, payLoadLength, &retCompletionCode, &retDataTransferHandle,
        &retTransferFlag, &retFruData);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(retCompletionCode, completionCode);
    EXPECT_EQ(retDataTransferHandle, dataTransferHandle);
    EXPECT_EQ(retTransferFlag, transferFlag);
    EXPECT_EQ(retFruData.length, fruData.size());
    EXPECT_EQ(std::memcmp(fruData.data(), retFruData.ptr, fruData.size()), 0);
}

TEST(GetFruRecordByOption, testBadDecodeResponse)
{

    uint8_t completionCode = PLDM_SUCCESS;
    uint8_t instanceId = 2;
    uint32_t dataTransferHandle = 3;
    uint8_t transferFlag = 5;

    std::array<uint8_t, 5> fruData = {1, 2, 3, 4, 5};
    constexpr auto payLoadLength =
        sizeof(pldm_get_fru_record_by_option_resp) - 1 + fruData.size();

    std::array<uint8_t, sizeof(pldm_msg_hdr) + payLoadLength> response;
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto respMsg = reinterpret_cast<pldm_msg*>(response.data());

    auto rc = encode_get_fru_record_by_option_resp(
        instanceId, completionCode, dataTransferHandle, transferFlag,
        fruData.data(), fruData.size(), respMsg, payLoadLength);

    EXPECT_EQ(rc, PLDM_SUCCESS);

    uint8_t retCompletionCode;
    uint32_t retDataTransferHandle;
    uint8_t retTransferFlag;
    variable_field retFruData;

    rc = decode_get_fru_record_by_option_resp(respMsg, payLoadLength, nullptr,
                                              &retDataTransferHandle,
                                              &retTransferFlag, &retFruData);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = decode_get_fru_record_by_option_resp(
        respMsg, PLDM_GET_FRU_RECORD_BY_OPTION_MIN_RESP_BYTES - 1,
        &retCompletionCode, &retDataTransferHandle, &retTransferFlag,
        &retFruData);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(SetFRURecordTable, testGoodEncodeResponse)
{
    uint8_t instanceId = 2;
    uint8_t completionCode = PLDM_SUCCESS;
    uint32_t nextDataTransferHandle = 32;

    std::array<uint8_t,
               sizeof(pldm_msg_hdr) + PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES>
        responseMsg{};
    struct pldm_msg* response =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<struct pldm_msg*>(responseMsg.data());
    auto rc = encode_set_fru_record_table_resp(
        instanceId, completionCode, nextDataTransferHandle,
        responseMsg.size() - sizeof(pldm_msg_hdr), response);
    EXPECT_EQ(rc, PLDM_SUCCESS);

    struct pldm_set_fru_record_table_resp* resp =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<struct pldm_set_fru_record_table_resp*>(
            response->payload);
    EXPECT_EQ(completionCode, resp->completion_code);
    EXPECT_EQ(htole32(nextDataTransferHandle), resp->next_data_transfer_handle);
}

TEST(SetFRURecordTable, testBadEncodeResponse)
{
    uint8_t instanceId = 0;
    uint8_t completionCode = PLDM_SUCCESS;
    uint32_t nextDataTransferHandle = 1;

    std::array<uint8_t,
               sizeof(pldm_msg_hdr) + PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES>
        responseMsg{};
    struct pldm_msg* response =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<struct pldm_msg*>(responseMsg.data());

    auto rc = encode_set_fru_record_table_resp(
        instanceId, completionCode, nextDataTransferHandle,
        responseMsg.size() - sizeof(pldm_msg_hdr), NULL);
    EXPECT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    rc = encode_set_fru_record_table_resp(
        instanceId, completionCode, nextDataTransferHandle,
        responseMsg.size() - sizeof(pldm_msg_hdr) - 1, response);
    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(SetFRURecordTable, testGoodDecodeRequest)
{
    uint32_t transferHandle = 1;
    uint8_t transferFlag = PLDM_GET_FIRSTPART;
    uint32_t tableData = 44;

    std::array<uint8_t, sizeof(pldm_msg_hdr) +
                            PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES +
                            sizeof(tableData)>
        requestMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto request = reinterpret_cast<struct pldm_msg*>(requestMsg.data());
    struct pldm_set_fru_record_table_req* req =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<struct pldm_set_fru_record_table_req*>(
            request->payload);
    req->data_transfer_handle = htole32(transferHandle);
    req->transfer_flag = transferFlag;
    memcpy(req->fru_record_table_data, &tableData, sizeof(tableData));

    uint32_t retTransferHandle;
    uint8_t retTransferFlag;
    struct variable_field table;

    auto rc = decode_set_fru_record_table_req(
        request, requestMsg.size() - sizeof(pldm_msg_hdr), &retTransferHandle,
        &retTransferFlag, &table);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(retTransferHandle, transferHandle);
    EXPECT_EQ(retTransferFlag, transferFlag);
    EXPECT_EQ(table.length, sizeof(tableData));
    EXPECT_EQ(0, memcmp(table.ptr, &tableData, sizeof(tableData)));
}

TEST(SetFRURecordTable, testBadDecodeRequest)
{
    uint32_t transferHandle = 1;
    uint8_t transferFlag = PLDM_GET_FIRSTPART;
    uint32_t tableData = 44;

    std::array<uint8_t, sizeof(pldm_msg_hdr) +
                            PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES +
                            sizeof(tableData)>
        requestMsg{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    auto request = reinterpret_cast<struct pldm_msg*>(requestMsg.data());
    struct pldm_set_fru_record_table_req* req =
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
        reinterpret_cast<struct pldm_set_fru_record_table_req*>(
            request->payload);
    req->data_transfer_handle = htole32(transferHandle);
    req->transfer_flag = transferFlag;
    memcpy(req->fru_record_table_data, &tableData, sizeof(tableData));

    uint32_t retTransferHandle;
    uint8_t retTransferFlag;

    auto rc = decode_set_fru_record_table_req(
        request, requestMsg.size() - sizeof(pldm_msg_hdr), &retTransferHandle,
        &retTransferFlag, NULL);
    EXPECT_EQ(rc, PLDM_ERROR_INVALID_DATA);

    struct variable_field table;
    rc = decode_set_fru_record_table_req(
        request,
        requestMsg.size() - sizeof(pldm_msg_hdr) - sizeof(tableData) - 1,
        &retTransferHandle, &retTransferFlag, &table);
    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableReq, GoodTest)
{
    constexpr uint8_t instanceId = 2;
    constexpr uint32_t dataTransferHandle = 0x11223344;
    std::array<uint8_t, 9> fruTableData = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    constexpr size_t requestMsgLength =
        PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES + fruTableData.size();
    const std::array<uint8_t, requestMsgLength> expected = {
        0x44, 0x33, 0x22, 0x11, PLDM_START_AND_END, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    struct pldm_fru_set_fru_record_table_req req = {
        dataTransferHandle,
        PLDM_START_AND_END,
        {fruTableData.data(), fruTableData.size()},
    };
    size_t payloadLength = requestMsgLength;
    PLDM_MSG_DEFINE_P(request, requestMsgLength);

    auto rc = encode_pldm_fru_set_fru_record_table_req(instanceId, &req,
                                                       request, &payloadLength);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(payloadLength, requestMsgLength);
    EXPECT_EQ(request->hdr.request, PLDM_REQUEST);
    EXPECT_EQ(request->hdr.instance_id, instanceId);
    EXPECT_EQ(request->hdr.type, PLDM_FRU);
    EXPECT_EQ(request->hdr.command, PLDM_SET_FRU_RECORD_TABLE);
    EXPECT_EQ(0, memcmp(request->payload, expected.data(), expected.size()));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableReq, InvalidArgs)
{
    std::array<uint8_t, 4> fruTableData = {1, 2, 3, 4};
    constexpr size_t requestMsgLength =
        PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES + fruTableData.size();
    struct pldm_fru_set_fru_record_table_req req = {
        0,
        PLDM_START_AND_END,
        {fruTableData.data(), fruTableData.size()},
    };
    size_t payloadLength = requestMsgLength;
    PLDM_MSG_DEFINE_P(request, requestMsgLength);

    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_req(0, nullptr, request,
                                                       &payloadLength),
              -EINVAL);
    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_req(0, &req, nullptr,
                                                       &payloadLength),
              -EINVAL);
    EXPECT_EQ(
        encode_pldm_fru_set_fru_record_table_req(0, &req, request, nullptr),
        -EINVAL);

    req.fru_record_table_data.ptr = nullptr;
    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_req(0, &req, request,
                                                       &payloadLength),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableReq, EmptyFruRecordTableData)
{
    std::array<uint8_t, 1> fruTableData = {1};
    struct pldm_fru_set_fru_record_table_req req = {
        0,
        PLDM_START_AND_END,
        {fruTableData.data(), 0},
    };
    size_t payloadLength = PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES;
    PLDM_MSG_DEFINE_P(request, PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES);

    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_req(0, &req, request,
                                                       &payloadLength),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableReq, PayloadTooSmall)
{
    std::array<uint8_t, 4> fruTableData = {1, 2, 3, 4};
    constexpr size_t requestMsgLength =
        PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES + fruTableData.size();
    struct pldm_fru_set_fru_record_table_req req = {
        0,
        PLDM_START_AND_END,
        {fruTableData.data(), fruTableData.size()},
    };
    PLDM_MSG_DEFINE_P(request, requestMsgLength);

    size_t payloadLength = requestMsgLength - 1;
    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_req(0, &req, request,
                                                       &payloadLength),
              -EOVERFLOW);

    payloadLength = PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES - 1;
    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_req(0, &req, request,
                                                       &payloadLength),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableReq, GoodTest)
{
    constexpr uint32_t dataTransferHandle = 0x11223344;
    std::array<uint8_t, 9> fruTableData = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    constexpr size_t requestMsgLength =
        PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES + fruTableData.size();
    const std::array<uint8_t, requestMsgLength> payload = {
        0x44, 0x33, 0x22, 0x11, PLDM_START_AND_END, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    struct pldm_fru_set_fru_record_table_req req = {};
    PLDM_MSG_DEFINE_P(request, requestMsgLength);
    memcpy(request->payload, payload.data(), payload.size());

    auto rc =
        decode_pldm_fru_set_fru_record_table_req(request, payload.size(), &req);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(req.data_transfer_handle, dataTransferHandle);
    EXPECT_EQ(req.transfer_flag, PLDM_START_AND_END);
    ASSERT_EQ(req.fru_record_table_data.length, fruTableData.size());
    EXPECT_EQ(0, memcmp(req.fru_record_table_data.ptr, fruTableData.data(),
                        fruTableData.size()));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableReq, InvalidArgs)
{
    constexpr size_t requestMsgLength =
        PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES + 1;
    struct pldm_fru_set_fru_record_table_req req = {};
    PLDM_MSG_DEFINE_P(request, requestMsgLength);

    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_req(nullptr,
                                                       requestMsgLength, &req),
              -EINVAL);
    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_req(
                  request, requestMsgLength, nullptr),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableReq, EmptyFruRecordTableData)
{
    struct pldm_fru_set_fru_record_table_req req = {};
    PLDM_MSG_DEFINE_P(request, PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES);

    memset(request, 0, PLDM_MSG_SIZE(PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES));

    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_req(
                  request, PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES, &req),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableReq, PayloadTooShort)
{
    struct pldm_fru_set_fru_record_table_req req = {};
    PLDM_MSG_DEFINE_P(request, PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES);

    memset(request, 0, PLDM_MSG_SIZE(PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES));

    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_req(request, 0, &req),
              -EOVERFLOW);
    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_req(
                  request, PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES - 1, &req),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableReq, TransferFlagIsNotValidated)
{
    constexpr uint8_t reservedTransferFlag = 0x03;
    constexpr size_t requestMsgLength =
        PLDM_SET_FRU_RECORD_TABLE_MIN_REQ_BYTES + 1;
    const std::array<uint8_t, requestMsgLength> payload = {
        0, 0, 0, 0, reservedTransferFlag, 1};
    struct pldm_fru_set_fru_record_table_req req = {};
    PLDM_MSG_DEFINE_P(request, requestMsgLength);
    memcpy(request->payload, payload.data(), payload.size());

    auto rc =
        decode_pldm_fru_set_fru_record_table_req(request, payload.size(), &req);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(req.transfer_flag, reservedTransferFlag);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableResp, GoodTest)
{
    constexpr uint8_t instanceId = 2;
    constexpr uint32_t nextDataTransferHandle = 0x11223344;
    const std::array<uint8_t, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES> expected = {
        PLDM_SUCCESS, 0x44, 0x33, 0x22, 0x11};
    const struct pldm_fru_set_fru_record_table_resp resp = {
        PLDM_SUCCESS,
        nextDataTransferHandle,
    };
    size_t payloadLength = PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES;
    PLDM_MSG_DEFINE_P(response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES);

    auto rc = encode_pldm_fru_set_fru_record_table_resp(
        instanceId, &resp, response, &payloadLength);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(payloadLength, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES);
    EXPECT_EQ(response->hdr.request, PLDM_RESPONSE);
    EXPECT_EQ(response->hdr.instance_id, instanceId);
    EXPECT_EQ(response->hdr.type, PLDM_FRU);
    EXPECT_EQ(response->hdr.command, PLDM_SET_FRU_RECORD_TABLE);
    EXPECT_EQ(0, memcmp(response->payload, expected.data(), expected.size()));
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableResp, ErrorResponse)
{
    constexpr size_t errorResponseLength = 1;
    const struct pldm_fru_set_fru_record_table_resp resp = {
        PLDM_FRU_INVALID_TRANSFER_FLAG,
        0x11223344,
    };
    size_t payloadLength = errorResponseLength;
    PLDM_MSG_DEFINE_P(response, errorResponseLength);

    auto rc = encode_pldm_fru_set_fru_record_table_resp(0, &resp, response,
                                                        &payloadLength);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(payloadLength, errorResponseLength);
    EXPECT_EQ(response->payload[0], PLDM_FRU_INVALID_TRANSFER_FLAG);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableResp, InvalidArgs)
{
    const struct pldm_fru_set_fru_record_table_resp resp = {PLDM_SUCCESS, 0};
    size_t payloadLength = PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES;
    PLDM_MSG_DEFINE_P(response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES);

    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_resp(0, nullptr, response,
                                                        &payloadLength),
              -EINVAL);
    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_resp(0, &resp, nullptr,
                                                        &payloadLength),
              -EINVAL);
    EXPECT_EQ(
        encode_pldm_fru_set_fru_record_table_resp(0, &resp, response, nullptr),
        -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableResp, PayloadTooSmall)
{
    const struct pldm_fru_set_fru_record_table_resp resp = {PLDM_SUCCESS, 0};
    size_t payloadLength = PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES - 1;
    PLDM_MSG_DEFINE_P(response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES);

    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_resp(0, &resp, response,
                                                        &payloadLength),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(EncodePldmFruSetFruRecordTableResp, ErrorResponsePayloadTooSmall)
{
    const struct pldm_fru_set_fru_record_table_resp resp = {
        PLDM_FRU_INVALID_TRANSFER_FLAG, 0};
    size_t payloadLength = 0;
    PLDM_MSG_DEFINE_P(response, 1);

    EXPECT_EQ(encode_pldm_fru_set_fru_record_table_resp(0, &resp, response,
                                                        &payloadLength),
              -EOVERFLOW);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableResp, GoodTest)
{
    constexpr uint32_t nextDataTransferHandle = 0x11223344;
    const std::array<uint8_t, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES> payload = {
        PLDM_SUCCESS, 0x44, 0x33, 0x22, 0x11};
    struct pldm_fru_set_fru_record_table_resp resp = {};
    PLDM_MSG_DEFINE_P(response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES);
    memcpy(response->payload, payload.data(), payload.size());

    auto rc = decode_pldm_fru_set_fru_record_table_resp(response,
                                                        payload.size(), &resp);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(resp.completion_code, PLDM_SUCCESS);
    EXPECT_EQ(resp.next_data_transfer_handle, nextDataTransferHandle);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableResp, ErrorResponse)
{
    struct pldm_fru_set_fru_record_table_resp resp = {};
    PLDM_MSG_DEFINE_P(response, 1);

    response->payload[0] = PLDM_FRU_INVALID_TRANSFER_FLAG;
    auto rc = decode_pldm_fru_set_fru_record_table_resp(response, 1, &resp);

    ASSERT_EQ(rc, 0);
    EXPECT_EQ(resp.completion_code, PLDM_FRU_INVALID_TRANSFER_FLAG);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableResp, InvalidArgs)
{
    struct pldm_fru_set_fru_record_table_resp resp = {};
    PLDM_MSG_DEFINE_P(response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES);

    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_resp(
                  nullptr, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES, &resp),
              -EINVAL);
    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_resp(
                  response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES, nullptr),
              -EINVAL);
}
#endif

#if HAVE_LIBPLDM_API_TESTING
TEST(DecodePldmFruSetFruRecordTableResp, InvalidLength)
{
    struct pldm_fru_set_fru_record_table_resp resp = {};
    PLDM_MSG_DEFINE_P(response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES + 1);

    memset(response, 0,
           PLDM_MSG_SIZE(PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES + 1));

    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_resp(response, 0, &resp),
              -EOVERFLOW);
    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_resp(
                  response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES - 1, &resp),
              -EOVERFLOW);
    EXPECT_EQ(decode_pldm_fru_set_fru_record_table_resp(
                  response, PLDM_SET_FRU_RECORD_TABLE_RESP_BYTES + 1, &resp),
              -EBADMSG);
}
#endif

TEST(GetFruRecordByOption, badArgs)
{
    // Bad input table pointer
    {
        uint8_t record_table{};
        size_t record_size{};

        EXPECT_NE(PLDM_SUCCESS,
                  get_fru_record_by_option(NULL, 0, &record_table, &record_size,
                                           0, 0, 0));
    }

    // Unreasonably small input table length
    {
        uint8_t record_table{};
        size_t record_size{};
        uint8_t table{};

        EXPECT_EQ(PLDM_ERROR_INVALID_LENGTH,
                  get_fru_record_by_option(&table, sizeof(table), &record_table,
                                           &record_size, 0, 0, 0));
    }

    // Unreasonably large input table length
    {
        uint8_t record_table{};
        size_t record_size{};
        uint8_t table{};

        EXPECT_EQ(PLDM_ERROR_INVALID_LENGTH,
                  get_fru_record_by_option(&table, SIZE_MAX, &record_table,
                                           &record_size, 0, 0, 0));
    }

    // Reasonable input table length, unreasonably small record size
    {
        struct pldm_fru_record_data_format table{};
        uint8_t record_table{};
        size_t record_size{};

        EXPECT_EQ(PLDM_ERROR_INVALID_LENGTH,
                  get_fru_record_by_option((uint8_t*)&table, sizeof(table),
                                           &record_table, &record_size, 0, 0,
                                           0));
    }

    // Bad record table pointer
    {
        struct pldm_fru_record_data_format table{};
        size_t record_size{};

        EXPECT_EQ(PLDM_ERROR,
                  get_fru_record_by_option((uint8_t*)&table, sizeof(table),
                                           NULL, &record_size, 0, 0, 0));
    }

    // Bad record size pointer
    {
        struct pldm_fru_record_data_format table{};
        uint8_t record_table{};

        EXPECT_EQ(PLDM_ERROR,
                  get_fru_record_by_option((uint8_t*)&table, sizeof(table),
                                           &record_table, NULL, 0, 0, 0));
    }

    // Unreasonably large record size
    {
        struct pldm_fru_record_data_format table{};
        uint8_t record_table{};
        size_t record_size = SIZE_MAX;

        EXPECT_EQ(PLDM_ERROR_INVALID_LENGTH,
                  get_fru_record_by_option((uint8_t*)&table, sizeof(table),
                                           &record_table, &record_size, 0, 0,
                                           0));
    }
}

TEST(GetFruRecordByOption, matchBadTlvLength)
{
    std::vector<uint8_t> malformed_table = {
        // Header
        0x01, 0x00, 0x01, 0x01, 0x01,

        // TLV: Type 5, Length 200 (0xc8), but only 1 byte follows
        0x05, 0xc8, 0xff};

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc =
        get_fru_record_by_option(malformed_table.data(), malformed_table.size(),
                                 output, &output_size, 1, 1, 0);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordByOption, mismatch)
{
    std::vector<uint8_t> table = {0x02, 0x00, 0x01, 0x01,
                                  0x01, 0x05, 0x01, 0xff};

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 1, 1, 0);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(output_size, 0);
}

TEST(GetFruRecordByOption, match)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x01, 0x01, 0x05, 0x01, 0xff,
    };

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 1, 1, 0);

    EXPECT_EQ(rc, PLDM_SUCCESS);
    EXPECT_EQ(output_size, 8);
}

TEST(GetFruRecordByOption, matchFirst)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0xff,
        0x02, 0x00, 0x02, 0x01, 0x01, 0x02, 0x01, 0xfe,
    };

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 1, 1, 0);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(output_size, 8);
    /* Spot-check */
    EXPECT_EQ(output[0], 0x01);
    EXPECT_EQ(output[7], 0xff);
}

TEST(GetFruRecordByOption, rsiMatchSecond)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0xff,
        0x02, 0x00, 0x02, 0x01, 0x01, 0x02, 0x01, 0xfe,
    };

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 2, 2, 0);

    ASSERT_EQ(rc, PLDM_SUCCESS);
    ASSERT_EQ(output_size, 8);
    /* Spot-check */
    EXPECT_EQ(output[0], 0x02);
    EXPECT_EQ(output[7], 0xfe);
}

TEST(GetFruRecordByOption, mismatchFruFieldAndLengthOverrun)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x02, 0x01, 0x01, 0x02, 0xff,
    };

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 2, 2, 0);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordByOption, mismatchFruFieldLengthExcessive)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x02, 0x01, 0x01, 0x09, 0xff,
    };

    uint8_t output[512];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 2, 2, 0);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordByOption, matchSmallOutputBufferStatic)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x01, 0x01, 0x05, 0x01, 0xff,
    };

    uint8_t output;
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), &output,
                                      &output_size, 1, 1, 0);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}

TEST(GetFruRecordByOption, matchSmallOutputBufferDynamic)
{
    std::vector<uint8_t> table = {
        0x01, 0x00, 0x01, 0x01, 0x01, 0x05, 0x02, 0xff, 0xfe,
    };

    uint8_t output[8];
    size_t output_size = sizeof(output);

    int rc = get_fru_record_by_option(table.data(), table.size(), output,
                                      &output_size, 1, 1, 0);

    EXPECT_EQ(rc, PLDM_ERROR_INVALID_LENGTH);
}
