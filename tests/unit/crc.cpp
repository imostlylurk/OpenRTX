/*
 * SPDX-FileCopyrightText: Copyright 2020-2026 OpenRTX Contributors
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <catch2/catch_test_macros.hpp>

#include <cstddef>

#include "core/crc.h"

/* The check string of the CRC catalogues. */
static constexpr char CHECK[] = "123456789";
static constexpr size_t CHECK_LEN = sizeof(CHECK) - 1;

TEST_CASE("CRC check values", "[crc]")
{
    // M17 CRC (spec 2.5.4), CRC-16/XMODEM
    REQUIRE(crc_m17(CHECK, CHECK_LEN) == 0x772B);
    REQUIRE(crc_ccitt(CHECK, CHECK_LEN) == 0x31C3);

    // From the MSB-first CRC-32, CRC-32/MPEG-2 and CRC-32/BZIP2
    REQUIRE(crc_32Msb(0xFFFFFFFF, CHECK, CHECK_LEN) == 0x0376E6E7);
    REQUIRE((crc_32Msb(0xFFFFFFFF, CHECK, CHECK_LEN) ^ 0xFFFFFFFF)
            == 0xFC891918);
}

TEST_CASE("CRC-32 MSB first runs block by block", "[crc]")
{
    uint32_t whole = crc_32Msb(0, CHECK, CHECK_LEN);
    uint32_t parts = crc_32Msb(0, CHECK, 4);
    parts = crc_32Msb(parts, &CHECK[4], CHECK_LEN - 4);
    REQUIRE(parts == whole);
    REQUIRE(crc_32Msb(whole, CHECK, 0) == whole);
}
