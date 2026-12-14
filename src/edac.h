/* SPDX-License-Identifier: Apache-2.0 OR GPL-2.0-or-later */
#pragma once

#include <stdint.h>
#include <sys/types.h>

int pldm_edac_crc32_validate(uint32_t expected, const void *data, size_t size);
