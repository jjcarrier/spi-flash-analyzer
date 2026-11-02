/*
 * MIT License
 *
 * Copyright(c) 2026 Jon Carrier
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files(the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and / or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions :
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef SPI_FLASH_CONSTANTS_H
#define SPI_FLASH_CONSTANTS_H

// Command bit size
constexpr int SPI_FLASH_CMD_BITS = 8;

// Data bit size
constexpr int SPI_FLASH_DATA_BITS = 8;

// Mode bit size
constexpr int SPI_FLASH_MODE_BITS = 8;

// Data offset bit size
constexpr int SPI_FLASH_DATA_OFFSET_BITS = 32;

// Address/bit sizes
constexpr unsigned SPI_FLASH_ADDR_BITS_0  = 0;
constexpr unsigned SPI_FLASH_ADDR_BITS_8  = 8;
constexpr unsigned SPI_FLASH_ADDR_BITS_16 = 16;
constexpr unsigned SPI_FLASH_ADDR_BITS_24 = 24;
constexpr unsigned SPI_FLASH_ADDR_BITS_32 = 32;

// Use to auto-adapt the address bit length based on user setting.
// NOTE: some flash devices have two instruction sets one for 24-bit addressing
// and another for 32-bit addressing. This will cause a complication with this
// feature and will need to be handled differently. The current expectation is
// to only set _ADAPT for the 24-bit instructions and the 32-bit instructions
// would be explicitly specified.
constexpr unsigned SPI_FLASH_ADDR_ADAPT   = 255;

constexpr unsigned SPI_FLASH_ADDR_8_MAX  = 0x100;
constexpr unsigned SPI_FLASH_ADDR_16_MAX = 0x10000;
constexpr unsigned SPI_FLASH_ADDR_24_MAX = 0x1000000;

constexpr unsigned SPI_FLASH_INVALID_CMD  = 0x100;
constexpr unsigned SPI_FLASH_CMD_NOT_SET  = 0xFF;

// Common command codes
// IMPORTANT NOTE: Their meaning can vary by device. This may need to be improved on in the future.
//                 A possible solution to name collisions here is simply to append the raw-hex-value
//                 to the end of the name when multiple command values exist for the same name.
constexpr unsigned SPI_FLASH_CMD_WRITE_STATUS_REG           = 0x01;
constexpr unsigned SPI_FLASH_CMD_PAGE_PROGRAM               = 0x02;
constexpr unsigned SPI_FLASH_CMD_READ_DATA                  = 0x03;
constexpr unsigned SPI_FLASH_CMD_FAST_READ                  = 0x0B;
constexpr unsigned SPI_FLASH_CMD_BURST_READ_WRAP            = 0x0C;
constexpr unsigned SPI_FLASH_CMD_DTR_FAST_READ              = 0x0D;
constexpr unsigned SPI_FLASH_CMD_DTR_BURST_READ_WRAP        = 0x0E;
constexpr unsigned SPI_FLASH_CMD_READ_STATUS_REG            = 0x05;
constexpr unsigned SPI_FLASH_CMD_WRITE_ENABLE               = 0x06;
constexpr unsigned SPI_FLASH_CMD_WRITE_STATUS_REG_3         = 0x11;
constexpr unsigned SPI_FLASH_CMD_READ_STATUS_REG_3          = 0x15;
constexpr unsigned SPI_FLASH_CMD_QUAD_INPUT_PAGE_PROGRAM    = 0x32;
constexpr unsigned SPI_FLASH_CMD_QUAD_IO_PAGE_PROGRAM_33    = 0x33;
constexpr unsigned SPI_FLASH_CMD_READ_STATUS_REG_2          = 0x35;
constexpr unsigned SPI_FLASH_CMD_QUAD_IO_PAGE_PROGRAM_38    = 0x38;
constexpr unsigned SPI_FLASH_CMD_ENTER_QPI                  = 0x38;
constexpr unsigned SPI_FLASH_CMD_READ_DUAL_OUT              = 0x3B;
constexpr unsigned SPI_FLASH_CMD_DTR_READ_DUAL_OUT          = 0x3D;
constexpr unsigned SPI_FLASH_CMD_PROGRAM_SECURITY_REG       = 0x42;
constexpr unsigned SPI_FLASH_CMD_ERASE_SECURITY_REG         = 0x44;
constexpr unsigned SPI_FLASH_CMD_READ_SECURITY_REG          = 0x48;
constexpr unsigned SPI_FLASH_CMD_READ_OTP_ARRAY             = 0x4B;
constexpr unsigned SPI_FLASH_CMD_READ_UNIQUE_ID             = 0x4B;
constexpr unsigned SPI_FLASH_CMD_WRITE_ENHANCED_VOLATILE_CR = 0x61;
constexpr unsigned SPI_FLASH_CMD_READ_ENHANCED_VOLATILE_CR  = 0x65;
constexpr unsigned SPI_FLASH_CMD_RESET_ENABLE               = 0x66;
constexpr unsigned SPI_FLASH_CMD_READ_QUAD_OUT              = 0x6B;
constexpr unsigned SPI_FLASH_CMD_DTR_READ_QUAD_OUT          = 0x6D;
constexpr unsigned SPI_FLASH_CMD_SET_BURST_WITH_WRAP        = 0x77;
constexpr unsigned SPI_FLASH_CMD_WRITE_VOLATILE_CR          = 0x81;
constexpr unsigned SPI_FLASH_CMD_READ_VOLATILE_CR           = 0x85;
constexpr unsigned SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID = 0x90;
constexpr unsigned SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL = 0x92;
constexpr unsigned SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_QUAD = 0x94;
constexpr unsigned SPI_FLASH_CMD_READ_GP_READ_REG           = 0x96;
constexpr unsigned SPI_FLASH_CMD_RESET                      = 0x99;
constexpr unsigned SPI_FLASH_CMD_READ_ID                    = 0x9E;
constexpr unsigned SPI_FLASH_CMD_READ_JEDEC_ID              = 0x9F;
constexpr unsigned SPI_FLASH_CMD_DUAL_INPUT_PAGE_PROGRAM    = 0xA2;
constexpr unsigned SPI_FLASH_CMD_READ_ELECTRONIC_ID         = 0xAB;
constexpr unsigned SPI_FLASH_CMD_READ_QPI_ID                = 0xAF;
constexpr unsigned SPI_FLASH_CMD_WRITE_NONVOLATILE_CR       = 0xB1;
constexpr unsigned SPI_FLASH_CMD_READ_NONVOLATILE_CR        = 0xB5;
constexpr unsigned SPI_FLASH_CMD_READ_DUAL_IO               = 0xBB;
constexpr unsigned SPI_FLASH_CMD_DTR_READ_DUAL_IO           = 0xBD;
constexpr unsigned SPI_FLASH_CMD_SET_READ_PARAMETERS        = 0xC0;
constexpr unsigned SPI_FLASH_CMD_SET_BURST_LENGTH           = 0xC0;
constexpr unsigned SPI_FLASH_CMD_DUAL_IO_PAGE_PROGRAM       = 0xD2;
constexpr unsigned SPI_FLASH_CMD_READ_WORD_QUAD_IO          = 0xE7;
constexpr unsigned SPI_FLASH_CMD_READ_QUAD_IO               = 0xEB;
constexpr unsigned SPI_FLASH_CMD_DTR_READ_QUAD_IO           = 0xED;
constexpr unsigned SPI_FLASH_CMD_PAGE_PROGRAM_F2            = 0xF2;

// Command-set selection IDs; taken from JEDEC Standard Manufacturer's Identification Code (JEP106AJ).
constexpr int SPI_FLASH_CMDSET_COMMON      = 0x00; // Used for a generic fall-back command-set.
constexpr int SPI_FLASH_CMDSET_SPANSION    = 0x01; // a.k.a AMD
constexpr int SPI_FLASH_CMDSET_FUJITSU     = 0x04;
constexpr int SPI_FLASH_CMDSET_RENESAS     = 0x1F; // a.k.a ATMEL
constexpr int SPI_FLASH_CMDSET_ST_MICRO    = 0x20;
constexpr int SPI_FLASH_CMDSET_MICROCHIP   = 0x29;
constexpr int SPI_FLASH_CMDSET_MICRON      = 0x2C;
constexpr int SPI_FLASH_CMDSET_CYPRESS     = 0x34;
constexpr int SPI_FLASH_CMDSET_ALLIANCE    = 0x52;
constexpr int SPI_FLASH_CMDSET_ISSI        = 0x9D;
constexpr int SPI_FLASH_CMDSET_INFINEON    = 0xC1;
constexpr int SPI_FLASH_CMDSET_MACRONIX    = 0xC2;
constexpr int SPI_FLASH_CMDSET_GIGADEVICE  = 0xC8;
constexpr int SPI_FLASH_CMDSET_WINBOND     = 0xDA;
constexpr int SPI_FLASH_CMDSET_NEXCOM      = 0xEF;
constexpr int SPI_FLASH_CMDSET_NUMONYX     = 0xFE;

// Buffer sizes
constexpr int SPI_FLASH_NUMSTR_BUF_SIZE    = 128;
constexpr int SPI_FLASH_OFFSETSTR_BUF_SIZE = 64;
constexpr int SPI_FLASH_EDGES_BUF_SIZE     = 10;
// ExtractBits accepts up to 255 bits and may prefetch two additional edges.
constexpr int SPI_FLASH_CACHED_CLOCKS      = (2 * 0xFF) + 2;

// Simulation/data generation
constexpr int SPI_FLASH_DELAY_MIN   = 3;
constexpr int SPI_FLASH_DELAY_RANGE = 10;
constexpr int SPI_FLASH_DATA_MIN    = 1;
constexpr int SPI_FLASH_DATA_MAX    = 50;

// SPI protocol
constexpr int SPI_FLASH_CS_INDEX_LIMIT      = 1000;
constexpr unsigned SPI_FLASH_MAX_CLOCK_FREQ = 104000000U;
constexpr int SPI_FLASH_SIM_CLOCK_ADVANCE   = 100;

// Bit masks for GenerateByte
constexpr unsigned SPI_FLASH_MASK_NONE = 0x00;
constexpr unsigned SPI_FLASH_MASK_1B   = 0x80;
constexpr unsigned SPI_FLASH_MASK_2B   = 0xC0;
constexpr unsigned SPI_FLASH_MASK_4B   = 0xF0;

// Misc
constexpr unsigned SPI_FLASH_HALF_CLOCK_DELAY = 128;

#endif // SPI_FLASH_CONSTANTS_H
