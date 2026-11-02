/*
 * MIT License
 *
 * Copyright(c) 2026 Jon Carrier
 * Copyright(c) 2017 Jerzy Kasenberg (original author)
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

#include "SpiFlash.h"
#include "SpiFlashConstants.h"
#include <algorithm>
#include <cstddef>

namespace
{
// The table below provides common names for all command sets, including those
// without defined manufacturer abbreviations. Using common names can be helpful if a design uses
// multiple alternate parts and avoids requiring a user to remember the different
// abbreviations.
//
// Abbreviations are to follow the following conventions:
// - [OP]|[IO]|[DTR]
// - [OP] - The base operation abbreviation
// - [IO] - For instructions using dual/quad lanes, this shall be set to on of the following DO, DI, DIO, QI, QO, QIO.
//          'D' - Dual-lane data
//          'Q' - Quad-lane data
//          'O' - Device outputs/transmits multi-lane data
//          'I' - Device inputs/receives multi-lane data
// - [DTR] - Double Transfer Rate (a.k.a DDR/Double Data Rate)
// - Other specifiers are allowed to help break down the basic instruction from extended functionality.
//
// The following are general abbreviations applied in the more descriptive bubble-text:
// SR - Status Rgister
// CR - Configuration Register
// DTR - Double Transfer Rate (a.k.a. DDR, Double Data Rate)
// IO - Input/Output
// DPI - Dual Peripheral Interface Mode
// QPI - Quad Peripheral Interface Mode
// SFDP - Serial Flash Discoverable Parameter
// Ext. - Extended
//
// Instructions involving "Fast Read" are shortened to "Read" when multi-IO is involved.
constexpr auto common_names = []() constexpr {
    struct
    {
        CommandNames NOP          = { { "NOP", "No Operation" } };
        CommandNames RD           = { { "RD", "Read Data" } };
        CommandNames RD_FAST      = { { "RD|FAST", "Fast Read" } };
        CommandNames RD_DO        = { { "RD|DO", "Read Dual-Output" } };
        CommandNames RD_QO        = { { "RD|QO", "Read Quad-Output" } };
        CommandNames RD_DO_DTR    = { { "RD|DO|DTR", "Read Dual-Output DTR" } };
        CommandNames RD_QO_DTR    = { { "RD|QO|DTR", "Read Quad-Output DTR" } };
        CommandNames RD_DIO       = { { "RD|DIO", "Read Dual-IO" } };
        CommandNames RD_QIO       = { { "RD|QIO", "Read Quad-IO" } };
        CommandNames RD_DTR       = { { "RD|DTR", "Read DTR" } };
        CommandNames RD_DIO_DTR   = { { "RD|DIO|DTR", "Read Dual-IO DTR" } };
        CommandNames RD_QIO_DTR   = { { "RD|QIO|DTR", "Read Quad-IO DTR" } };
        CommandNames RD_QIO_WORD  = { { "RD|QIO|WORD", "Read Word Quad-IO" } };
        CommandNames RD_WRAP      = { { "RD|WRAP", "Read with Wrap" } };
        CommandNames RD_WRAP_DTR  = { { "RD|WRAP|DTR", "Read with Wrap DTR" } };
        CommandNames PP           = { { "PP", "Page Program" } };
        CommandNames PP_DI        = { { "PP|DI", "Page Program Dual-Input" } };
        CommandNames PP_QI        = { { "PP|QI", "Page Program Quad-Input" } };
        CommandNames PP_QIO       = { { "PP|QIO", "Page Program Quad-IO" } };
        CommandNames PP_DI_DTR    = { { "PP|DI|DTR", "Page Program Dual-Input DTR" } };
        CommandNames PP_DI_EXT    = { { "PP|DI|EXT", "Ext. Page Program Dual-Input" } };
        CommandNames PP_QI_EXT    = { { "PP|QI|EXT", "Ext. Page Program Quad-Input" } };
        CommandNames WRITE        = { { "WR", "Write" } };
        CommandNames WREN         = { { "WREN", "Write Enable" } };
        CommandNames WRDI         = { { "WRDI", "Write Disable" } };
        CommandNames WRENVSR      = { { "WRENVSR", "Write Enable for Volatile SR" } };
        CommandNames RDSR         = { { "RDSR", "Read SR" } };
        CommandNames RDSR1        = { { "RDSR1", "Read SR1" } };
        CommandNames RDSR2        = { { "RDSR2", "Read SR2" } };
        CommandNames RDSR3        = { { "RDSR3", "Read SR3" } };
        CommandNames WRSR         = { { "WRSR", "Write SR" } };
        CommandNames WRSR1        = { { "WRSR1", "Write SR1" } };
        CommandNames WRSR2        = { { "WRSR2", "Write SR2" } };
        CommandNames WRSR3        = { { "WRSR3", "Write SR3" } };
        CommandNames WRSR12       = { { "WRSR1|SR2", "Write SR1 and SR2" } };
        CommandNames WRSR_CR      = { { "WRSR|CR", "Write SR and CR" } };
        CommandNames CLSR         = { { "CLSR", "Clear SR" } };
        CommandNames RDCR         = { { "RDCR", "Read CR" } };
        CommandNames RDNVCR       = { { "RDNVCR", "Read Non-Volatile CR" } };
        CommandNames WRNVCR       = { { "WRNVCR", "Write Non-Volatile CR" } };
        CommandNames RDVCR        = { { "RDVCR", "Read Volatile CR" } };
        CommandNames WRVCR        = { { "WRVCR", "Write Volatile CR" } };
        CommandNames RDEVCR       = { { "RDEVCR", "Read Enhanced Volatile CR" } };
        CommandNames WREVCR       = { { "WREVCR", "Write Enhanced Volatile CR" } };
        CommandNames RDFSR        = { { "RDFSR", "Read Flag SR" } };
        CommandNames WRFSR        = { { "WRFSR", "Write Flag SR" } };
        CommandNames CLFSR        = { { "CLFSR", "Clear Flag SR" } };
        CommandNames RDFR         = { { "RDFR", "Read Function Register" } };
        CommandNames WRFR         = { { "WRFR", "Write Function Register" } };
        CommandNames RDLR         = { { "RDLR", "Read Lock Register" } };
        CommandNames WRLR         = { { "WRLR", "Write Lock Register" } };
        CommandNames RDECCSR      = { { "RDECCSR", "Read ECC SR" } };
        CommandNames RDGPR        = { { "RDGPR", "Read General Purpose Register" } };
        CommandNames RDDLP        = { { "RDDLP", "Read Data Learning Pattern" } };
        CommandNames PRNVDLR      = { { "PRNVDLR", "Program Non-Volatile Data Learning Register" } };
        CommandNames WRVDLR       = { { "WRVDLR", "Write Volatile Data Learning Register" } };
        CommandNames SE           = { { "SE", "Sector Erase" } };
        CommandNames SE4          = { { "SE|4K", "4kB Sector Erase" } };
        CommandNames PSE4         = { { "PSE|4K", "4kB Parameter Sector Erase" } };
        CommandNames SSE          = { { "SSE", "Subsector Erase" } };
        CommandNames BE32         = { { "BE|32K", "32kB Block Erase" } };
        CommandNames BE64         = { { "BE|64K", "64kB Block Erase" } };
        CommandNames SE64_256     = { { "SE|64K/256K", "64kB or 256kB Sector Erase" } };
        CommandNames CE           = { { "CE", "Chip Erase" } };
        CommandNames PES          = { { "PES", "Program/Erase Suspend" } };
        CommandNames PER          = { { "PER", "Program/Erase Resume" } };
        CommandNames RDSCUR       = { { "RDSCUR", "Read Security Register" } };
        CommandNames WRSCUR       = { { "WRSCUR", "Write Security Register" } };
        CommandNames RDSECR       = { { "RDSECR", "Read Security Registers" } };
        CommandNames PRSECR       = { { "PRSECR", "Program Security Registers" } };
        CommandNames ERSECR       = { { "ERSECR", "Erase Security Registers" } };
        CommandNames RDOTP        = { { "RDOTP", "Read OTP Array" } };
        CommandNames PROTP        = { { "PROTP", "Program OTP Array" } };
        CommandNames ENSO         = { { "ENSO", "Enter Secured OTP" } };
        CommandNames EXSO         = { { "EXSO", "Exit Secured OTP" } };
        CommandNames IBL          = { { "IBL", "Individual Block/Sector Lock" } };
        CommandNames IBUL         = { { "IBUL", "Individual Block/Sector Unlock" } };
        CommandNames RDBL         = { { "RDBL", "Read Block/Sector Lock" } };
        CommandNames GBLK         = { { "GBLK", "Global Block Lock" } };
        CommandNames GBULK        = { { "GBULK", "Global Block Unlock" } };
        CommandNames WPSEL        = { { "WPSEL", "Write Protection Selection" } };
        CommandNames RDID         = { { "RDID", "Read Device ID" } };
        CommandNames RDID_MFR     = { { "RDID|MFR", "Read Manufacturer/Device ID" } };
        CommandNames RDID_MFR_DIO = { { "RDID|MFR|DIO", "Read Manufacturer/Device ID Dual-IO" } };
        CommandNames RDID_MFR_QIO = { { "RDID|MFR|QIO", "Read Manufacturer/Device ID Quad-IO" } };
        CommandNames RDID_JEDEC   = { { "JID", "RDID|JEDEC", "Read JEDEC ID" } };
        CommandNames RDID_CFI     = { { "RDID|CFI", "Read ID-CFI" } };
        CommandNames RDID_QPI     = { { "RDID|QPI", "Read ID in QPI Mode" } };
        CommandNames RDID_MIO     = { { "RDID|MIO", "Read ID in Multi-IO Mode" } };
        CommandNames RDUID        = { { "RDUID", "Read Unique ID" } };
        CommandNames RDES         = { { "RDES", "Read Electronic Signature" } };
        CommandNames SFDP         = { { "SFDP", "Read SFDP Register" } };
        CommandNames DP           = { { "DP", "Deep Power-Down" } };
        CommandNames RDP          = { { "RDP", "Release Deep Power-Down" } };
        CommandNames RDP_ID       = { { "RDP|ID", "Release Deep Power-Down / Read Device ID" } };
        CommandNames RSTEN        = { { "RSTEN", "Reset Enable" } };
        CommandNames RST          = { { "RST", "Reset" } };
        CommandNames QPIEN        = { { "QPIEN", "QPI Mode Enable" } };
        CommandNames QPIDI        = { { "QPIDI", "QPI Mode Disable" } };
        CommandNames MBR          = { { "MBR", "Mode Bit Reset" } };
        CommandNames BRAC         = { { "BRAC", "Bank Register Access" } };
        CommandNames SRP          = { { "SRP", "Set Read Parameters" } };
        CommandNames SBL          = { { "SBL", "Set Burst Length" } };
        CommandNames SBW          = { { "SBW", "Set Burst with Wrap" } };
        CommandNames EQIO         = { { "EQIO", "Enable Quad-IO Protocol" } };
        CommandNames RSTQIO       = { { "RSTQIO", "Reset Quad-IO Protocol" } };
    } names{};
    return names;
}();
} // namespace

///////////////////////////////////////////////////////////////////////////////
// Private function prototypes
///////////////////////////////////////////////////////////////////////////////

static uint8_t GetDummyCount_Micron(const SpiCmdData& cmd, BusMode currentMode, BusMode defaultMode, const DummyPhaseState& state);
static uint8_t GetDummyCount_Microchip(const SpiCmdData& cmd, BusMode currentMode, BusMode defaultMode, const DummyPhaseState& state);
static uint8_t GetDummyCount_GigaDevice(const SpiCmdData& cmd, BusMode currentMode, BusMode defaultMode, const DummyPhaseState& state);

static void WatchDummyRegister_Micron(const SpiCmdData& cmd, uint64_t offset, uint8_t value, DummyPhaseState& state);
static void WatchDummyRegister_Microchip(const SpiCmdData& cmd, uint64_t offset, uint8_t value, DummyPhaseState& state);
static void WatchDummyRegister_GigaDevice(const SpiCmdData& cmd, uint64_t offset, uint8_t value, DummyPhaseState& state);

static void ResetDummyState_Micron(DummyPhaseState& state);
static void ResetDummyState_Microchip(DummyPhaseState& state);

// ---------------------------------------------------------------------------
// Static read-only tables.
//
// Data is organized manufacturer by manufacturer:
//   1. BitField arrays for each register
//   2. RegisterData objects referencing those arrays
//   3. SpiCmdData arrays for the command set
//   4. The kCmdSets master table
//
// SpiCmdData aggregate-init column order:
//   { code, mode, cmdKind, cmdOp, addrBits, addrMode, dataMode, newMode,
//     dummyCount, dummyMode, contRead,
//     {name0, name1, name2, name3} or Inherit(common_names.<name>, ...),
//     {reg0, reg1, reg2, reg3},
//     contReadModeMask, contReadModeValue }
//
//   addrBits: 0=none, 0xFF=use configured address width, otherwise explicit width.
//   addrMode: address/mode-byte phase I/O width (0=keep, 1=single, 2=dual, 4=quad).
//   dataMode: data phase I/O width (0=keep, 1=single, 2=dual, 4=quad).
//   newMode: switch bus mode after command (0=keep, 1=single, 2=dual, 4=quad).
// ---------------------------------------------------------------------------

static constexpr bool kSIOO = true;  // Send Instruction Only Once
static constexpr bool kSI   = false; // Send Instruction Always

// ===========================================================================
// COMMON (id = 0)
// The common command set is meant to provide limited support for most SPI flash
// parts. It attempts to support commands that are supported across multiple
// vendors and it avoids supporting commands that have multiple meanings between
// multiple vendors. Commands that support SPI-only on one part, but support
// DPI and/or QPI on another will support all (logical-OR).
// ===========================================================================

static const BitField kBits_SR1_Common[] = {
    { "WEL",  1, 1 },
    { "BUSY", 0, 0 }
};
static const RegisterData kSR1_Common = { "SR1", 8, kBits_SR1_Common, 2 };
// SR2 bit assignments vary by manufacturer, so the common set exposes no fields.
static const RegisterData kSR2_Common = { "SR2", 8, nullptr, 0 };

static constexpr SpiCmdData kCmds_Common[] = {
    /* mCode, mMode, mCmdKind,   mCmdOp,  mAddressBits,         mAddrMode, mDataMode,  mNewMode, mDummyCount, mDummyMode, mContinuousRead, nNames[], mRegList[] */
    //{ 0x00 }, // Macronix-only NOP; no cross-manufacturer command definition.
    { 0x01, CM_124, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.WRSR),         { &kSR1_Common, &kSR2_Common, nullptr, nullptr } },
    { 0x02, CM_124, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.PP),           { nullptr, nullptr, nullptr, nullptr }           },
    { 0x03, CM_1,   KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.RD),           { nullptr, nullptr, nullptr, nullptr }           },
    { 0x04, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.WRDI),         { nullptr, nullptr, nullptr, nullptr }           },
    { 0x05, CM_124, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.RDSR1),        { &kSR1_Common, nullptr, nullptr, nullptr }      },
    { 0x06, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.WREN),         { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x07 }, // Infineon maps this to RDSR2; other vendors use different opcodes or do not define it.
    { 0x0B, CM_124, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RD_FAST),      { nullptr, nullptr, nullptr, nullptr }           },
    { 0x0C, CM_4,   KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSIOO, Inherit(common_names.RD_WRAP),      { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x0D }, // DTR fast-read dummy-cycle counts differ between ISSI/Micron and Microchip.
    //{ 0x0E }, // Microchip-only QPI DTR burst-read-with-wrap command.
    //{ 0x11 }, // WRSR3 is shared, but SR3 payload layouts differ by manufacturer.
    //{ 0x15 }, // RDSR3 conflicts with Macronix/Infineon RDCR at this opcode.
    //{ 0x18 }, // Infineon-only ECC status-register read.
    { 0x20, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.SE4),          { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x2B }, // Security-register read is limited to Alliance/Macronix with different register metadata.
    //{ 0x2F }, // WRSCUR is a control opcode on Alliance and a register write on Macronix.
    //{ 0x30 }, // Resume on Macronix conflicts with Clear SR on Infineon.
    { 0x31, CM_14,  KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.WRSR2),        { &kSR2_Common, nullptr, nullptr, nullptr }      },
    { 0x32, CM_14,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_QUAD,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.PP_QI),        { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x33 }, // Alliance-only Quad-I/O Page Program variant.
    //{ 0x35 }, // SR2/CR reads conflict with QPI-enable commands across manufacturers.
    { 0x36, CM_14,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.IBL),          { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x38 }, // QPI enable conflicts with Quad-I/O Page Program.
    { 0x39, CM_14,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.IBUL),         { nullptr, nullptr, nullptr, nullptr }           },
    { 0x3B, CM_12,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_DUAL,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RD_DO),        { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x3D }, // Micron uses this for DTR Dual-Output Read, not the common lock-register read.
    //{ 0x41 }, // Infineon-only Data Learning Pattern Read.
    //{ 0x42 }, // Security/OTP programming conflicts with ISSI Function Register write.
    //{ 0x43 }, // Infineon-only Program Non-Volatile Data Learning Register.
    { 0x44, CM_1,   KIND_OTHER, OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.ERSECR),       { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x48 }, // Security-register read conflicts with ISSI Function Register read.
    //{ 0x4A }, // Infineon-only Write Volatile Data Learning Register.
    //{ 0x4B }, // Unique-ID framing differs, and Micron uses this opcode for OTP-array read.
    //{ 0x50 }, // Volatile-status-write-enable conflicts with Micron Clear Flag SR.
    { 0x52, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.BE32),         { nullptr, nullptr, nullptr, nullptr }           },
    { 0x5A, CM_124, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.SFDP),         { nullptr, nullptr, nullptr, nullptr }           },
    { 0x60, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.CE),           { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x61 }, // Micron-only Write Enhanced Volatile Configuration Register.
    //{ 0x65 }, // Micron-only Read Enhanced Volatile Configuration Register.
    { 0x66, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.RSTEN),        { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x68 }, // Macronix-only Write Protection Selection.
    { 0x6B, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_QUAD,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RD_QO),        { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x6D }, // Micron-only DTR Quad-Output Read.
    //{ 0x70 }, // Micron-only Flag Status Register read.
    { 0x75, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.PES),          { nullptr, nullptr, nullptr, nullptr }           },
    { 0x77, CM_1,   KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_QUAD,   NM_KEEP,   3, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.SBW),          { nullptr, nullptr, nullptr, nullptr }           },
    { 0x7A, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.PER),          { nullptr, nullptr, nullptr, nullptr }           },
    { 0x7E, CM_14,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.GBLK),         { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x81 }, // Micron-only Write Volatile Configuration Register.
    //{ 0x85 }, // Micron-only Read Volatile Configuration Register.
    { 0x90, CM_14,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.RDID_MFR),     { nullptr, nullptr, nullptr, nullptr }           },
    { 0x92, CM_1,   KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL,   DM_KEEP,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RDID_MFR_DIO), { nullptr, nullptr, nullptr, nullptr }           },
    { 0x94, CM_1,   KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD,   DM_KEEP,   NM_KEEP,   3, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RDID_MFR_QIO), { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0x96 }, // Micron-only Read General Purpose Read Register.
    //{ 0x9E }, // Micron-specific Device ID opcode; other sets use 0x9F.
    { 0x98, CM_14,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.GBULK),        { nullptr, nullptr, nullptr, nullptr }           },
    { 0x99, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.RST),          { nullptr, nullptr, nullptr, nullptr }           },
    { 0x9F, CM_14,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.RDID_JEDEC),   { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xA2 }, // Micron-only Dual-Input Page Program.
    // NOTE: Alliance states the read-ID function is not available in QPI mode; however, it still functions as a RDP command.
    { 0xAB, CM_14,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   3, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RDP_ID),       { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xAF }, // QPI ID (Macronix) conflicts with Micron's Multi-I/O ID.
    { 0xB0, CM_14,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.PES),          { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xB1 }, // Enter Secured OTP conflicts with Micron Write NVCR.
    //{ 0xB5 }, // Micron-only Read Non-Volatile Configuration Register.
    //{ 0xB9 }, // Deep Power-Down conflicts with Infineon Bank Register Access.
    { 0xBB, CM_12,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSIOO, Inherit(common_names.RD_DIO),       { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xBD }, // DTR Dual-I/O timing and protocol mode vary across ISSI/Micron/Microchip.
    //{ 0xC0 }, // Set Read Parameters conflicts with Macronix Set Burst Length.
    { 0xC1, CM_14,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.EXSO),         { nullptr, nullptr, nullptr, nullptr }           },
    { 0xC7, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.CE),           { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xD2 }, // Micron-only Dual-Input Extended Page Program.
    //{ 0xD8 }, // 64kB/block erase on most vendors conflicts with Micron's sector erase.
    //{ 0xE5 }, // Micron-only Write Lock Register.
    //{ 0xE8 }, // Micron-only Read Lock Register.
    //{ 0xED }, // DTR Quad-I/O dummy timing and QPI/SPI framing differ across vendors.
    { 0xE7, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD,   DM_KEEP,   NM_KEEP,   1, DUMMY_MODE_BYTES, kSIOO, Inherit(common_names.RD_QIO_WORD),  { nullptr, nullptr, nullptr, nullptr }           },
    { 0xEB, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD,   DM_KEEP,   NM_KEEP,   2, DUMMY_MODE_BYTES, kSIOO, Inherit(common_names.RD_QIO),       { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xF0 }, // Infineon-only Software Reset; other sets use 0x99 or 0x66.
    { 0xF2, CM_1,   KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP,   DM_KEEP,   NM_KEEP,   0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.PP),           { nullptr, nullptr, nullptr, nullptr }           },
    //{ 0xF5 }, // QPI reset is only defined by Macronix/Micron, with different mode masks.
    { 0xFF, CM_4,   KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP,   DM_KEEP,   NM_SINGLE, 0, DUMMY_MODE_NONE,  kSI,   Inherit(common_names.QPIDI),        { nullptr, nullptr, nullptr, nullptr }           },
};

// ===========================================================================
// ALLIANCE MEMORY (id = 0x52)
// ===========================================================================

static const BitField kBits_RegisterValue_Alliance[] = { { "Value", 7, 0 } };
static const BitField kBits_ReadParameters_Alliance[] = { { "P7-P0", 7, 0 } };
static const RegisterData kSR1_Alliance = { "SR1", 8, kBits_RegisterValue_Alliance, 1 };
static const RegisterData kSR2_Alliance = { "SR2", 8, kBits_RegisterValue_Alliance, 1 };
static const RegisterData kReadParameters_Alliance = { "Read Parameters", 8, kBits_ReadParameters_Alliance, 1 };

// NOTE: The currently supported part does not define abbreviations.
static constexpr SpiCmdData kCmds_Alliance[] = {
    { 0x01, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR12),         { &kSR1_Alliance, &kSR2_Alliance, nullptr, nullptr } },
    { 0x02, CM_14, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP),             { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RD),             { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRDI),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR1),          { &kSR1_Alliance, nullptr, nullptr, nullptr } },
    { 0x06, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WREN),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_FAST),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_FAST, "Fast Read QPI"), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0C, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_WRAP, "Burst Read with Wrap"), { nullptr, nullptr, nullptr, nullptr } },
    { 0x20, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.SE4),            { nullptr, nullptr, nullptr, nullptr } },
    { 0x2B, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSCUR),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x2F, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSCUR),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x31, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR2),          { &kSR2_Alliance, nullptr, nullptr, nullptr } },
    { 0x33, CM_14, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP_QIO),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR2),          { &kSR2_Alliance, nullptr, nullptr, nullptr } },
    { 0x38, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_QUAD,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.QPIEN),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_DO),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRENVSR),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE32),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.SFDP),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE),             { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RSTEN),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_QO),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x75, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PES),            { nullptr, nullptr, nullptr, nullptr } },
    { 0x77, CM_1,  KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_QUAD, NM_KEEP,   3, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.SBW),            { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PER),            { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_MFR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x92, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDID_MFR_DIO),   { nullptr, nullptr, nullptr, nullptr } },
    // 0x94 is omitted until its mode and dummy phase count are resolved.
    { 0x9F, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_JEDEC),     { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   3, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDP_ID),         { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_4,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDP, "Release Deep Power-Down (QPI)"), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB1, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.ENSO),           { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.DP),             { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   0, DUMMY_MODE_NONE,   kSIOO, Inherit(common_names.RD_DIO),         { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xA0 },
    { 0xC0, CM_4,  KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.SRP),            { &kReadParameters_Alliance, nullptr, nullptr, nullptr } },
    { 0xC1, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.EXSO),           { nullptr, nullptr, nullptr, nullptr } },
    { 0xC7, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE),             { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE64),           { nullptr, nullptr, nullptr, nullptr } },
    { 0xE7, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   2, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_QIO_WORD),    { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xA0 },
    { 0xEB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   2, DUMMY_MODE_BYTES,  kSIOO, Inherit(common_names.RD_QIO),         { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xA0 },
    { 0xEB, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_QIO, "Read Quad-IO (QPI)"), { nullptr, nullptr, nullptr, nullptr } },
    { 0xFF, CM_4,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_SINGLE, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.QPIDI),          { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// RENESAS (id = 0x1F)
// ===========================================================================

static const BitField kBits_SR1_Renesas[] = {
    { "SRP0", 7, 7 },
    { "BPB",  6, 2 },
    { "WEL",  1, 1 },
    { "BUSY", 0, 0 }
};
static const BitField kBits_SR2_Renesas[] = {
    { "SUS1", 7, 7 },
    { "CMP",  6, 6 },
    { "LB",   5, 3 },
    { "SUS2", 2, 2 },
    { "QE",   1, 1 },
    { "SRP1", 0, 0 }
};
static const BitField kBits_SR3_Renesas[] = {
    { "RES2", 7, 7 },
    { "DRV",  6, 5 },
    { "RES1", 4, 0 }
};
static const RegisterData kSR1_Renesas = { "SR1", 8, kBits_SR1_Renesas, 4 };
static const RegisterData kSR2_Renesas = { "SR2", 8, kBits_SR2_Renesas, 6 };
static const RegisterData kSR3_Renesas = { "SR3", 8, kBits_SR3_Renesas, 3 };

// NOTE: The currently supported part does not define abbreviations.
static constexpr SpiCmdData kCmds_Renesas[] = {
    /* mCode, mMode, mCmdKind, mCmdOp,   mAddressBits,         mAddrMode, mDataMode, mNewMode, mDummyCount, mDummyMode, mContinuousRead, nNames[], mRegList[] */
    { 0x01, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR1),        { &kSR1_Renesas, nullptr, nullptr, nullptr } },
    { 0x02, CM_1,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RD),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRDI),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_1,  KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR1),        { &kSR1_Renesas, nullptr, nullptr, nullptr } },
    { 0x06, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WREN),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_FAST),      { nullptr, nullptr, nullptr, nullptr } },
    { 0x11, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR3),        { &kSR3_Renesas, nullptr, nullptr, nullptr } },
    { 0x15, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR3),        { &kSR3_Renesas, nullptr, nullptr, nullptr } },
    { 0x20, CM_1,  KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.SE4),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x31, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR2),        { &kSR2_Renesas, nullptr, nullptr, nullptr } },
    { 0x32, CM_1,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP_QI),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_1,  KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR2),        { &kSR2_Renesas, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_DO),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x42, CM_1,  KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PRSECR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x44, CM_1,  KIND_OTHER, OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.ERSECR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x48, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDSECR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x4B, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 4, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDUID),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRENVSR),      { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_1,  KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE32),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.SFDP),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_1,  KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RSTEN),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_QO),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x75, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PES),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x77, CM_1,  KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_QUAD, DM_QUAD, NM_KEEP, 6, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.SBW),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PER),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_MFR),     { nullptr, nullptr, nullptr, nullptr } },
    { 0x92, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP, 4, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RDID_MFR_DIO), { nullptr, nullptr, nullptr, nullptr } },
    { 0x94, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP, 4, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RDID_MFR_QIO), { nullptr, nullptr, nullptr, nullptr }, 0, 0, true },
    { 0x99, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RST),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_JEDEC),   { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 3, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDP_ID),       { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.DP),           { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP, 0, DUMMY_MODE_NONE,   kSIOO, Inherit(common_names.RD_DIO),       { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xC7, CM_1,  KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE),           { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_1,  KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE64),         { nullptr, nullptr, nullptr, nullptr } },
    { 0xE7, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP, 2, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_QIO_WORD),  { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xEB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP, 4, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_QIO),       { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xF2, CM_1,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP),           { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// WINBOND (id = 0xEF, Nexcom)
// ===========================================================================

static const BitField kBits_SR1_Winbond[] = {
    { "SRP0", 7, 7 },
    { "TPB",  6, 6 },
    { "TP",   5, 5 },
    { "BPB",  4, 2 },
    { "WEL",  1, 1 },
    { "BUSY", 0, 0 }
};
static const BitField kBits_SR2_Winbond[] = {
    { "SUS",  7, 7 },
    { "CMP",  6, 6 },
    { "LB",   5, 3 },
    { "QE",   1, 1 },
    { "SRP1", 0, 0 }
};
static const BitField kBits_SR3_Winbond[] = {
    { "HOLD/RESET", 7, 7 },
    { "DRV",        6, 5 },
    { "WPS",        2, 2 }
};
static const RegisterData kSR1_Winbond = { "SR1", 8, kBits_SR1_Winbond, 6 };
static const RegisterData kSR2_Winbond = { "SR2", 8, kBits_SR2_Winbond, 5 };
static const RegisterData kSR3_Winbond = { "SR3", 8, kBits_SR3_Winbond, 3 };

static const SpiCmdData kCmds_Winbond[] = {
    { 0x01, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR1),        { &kSR1_Winbond, nullptr, nullptr, nullptr } },
    { 0x02, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RD),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRDI),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR1),        { &kSR1_Winbond, nullptr, nullptr, nullptr } },
    { 0x06, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WREN),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_FAST),      { nullptr, nullptr, nullptr, nullptr } },
    { 0x11, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR3),        { &kSR3_Winbond, nullptr, nullptr, nullptr } },
    { 0x15, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR3),        { &kSR3_Winbond, nullptr, nullptr, nullptr } },
    { 0x20, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.SE4),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x31, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR2),        { &kSR2_Winbond, nullptr, nullptr, nullptr } },
    { 0x32, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP_QI),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR2),        { &kSR2_Winbond, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_DO),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x42, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PRSECR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x44, CM_1, KIND_OTHER, OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.ERSECR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x48, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDSECR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x4B, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 4, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDUID),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRENVSR),      { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE32),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.SFDP),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE),           { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RSTEN),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_QO),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x77, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_QUAD, NM_KEEP, 3, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.SBW),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_MFR),     { nullptr, nullptr, nullptr, nullptr } },
    { 0x92, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP, 0, DUMMY_MODE_NONE,   kSIOO, Inherit(common_names.RDID_MFR_DIO), { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xF0 },
    { 0x94, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP, 4, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RDID_MFR_QIO), { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xF0 },
    { 0x9F, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_JEDEC),   { nullptr, nullptr, nullptr, nullptr } },
    { 0x99, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RST),          { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP, 0, DUMMY_MODE_NONE,   kSIOO, Inherit(common_names.RD_DIO),       { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xF0 },
    { 0xC7, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE),           { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE64),         { nullptr, nullptr, nullptr, nullptr } },
    { 0xEB, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP, 4, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_QIO),       { nullptr, nullptr, nullptr, nullptr }, 0xF0, 0xF0 },
};

// ===========================================================================
// MACRONIX (id = 0xC2, STMicroelectronics)
// ===========================================================================

static const BitField kBits_SR1_Macronix[] = {
    { "SRWD", 7, 7 },
    { "QE",   6, 6 },
    { "BPB",  5, 2 },
    { "WEL",  1, 1 },
    { "WIP",  0, 0 }
};
static const BitField kBits_CR1_Macronix[] = {
    { "DC",  7, 6 },
    { "TB",  3, 3 },
    { "ODS", 2, 0 }
};
static const BitField kBits_SecReg_Macronix[] = {
    { "WPSEL",  7, 7 },
    { "E_FAIL", 6, 6 },
    { "P_FAIL", 5, 5 },
    { "ESB",    3, 3 },
    { "PSB",    2, 2 },
    { "LDSO",   1, 1 },
    { "SOTP",   0, 0 }
};
static const BitField kBits_Burst_Macronix[] = { { "Wrap Code", 7, 0 } };
static const RegisterData kSR1_Macronix    = { "SR1", 8, kBits_SR1_Macronix, 5 };
static const RegisterData kCR1_Macronix    = { "CR", 8, kBits_CR1_Macronix, 3 };
static const RegisterData kSecReg_Macronix = { "Security Register", 8, kBits_SecReg_Macronix, 7 };
static const RegisterData kBurst_Macronix  = { "Burst Length", 8, kBits_Burst_Macronix, 1 };

static const SpiCmdData kCmds_Macronix[] = {
    { 0x00, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.NOP, CommandNames{{ "NOP", "No Operation", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x01, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRSR_CR, CommandNames{{ "WRSR", "Write Status and Configuration Registers", nullptr, nullptr }}), { &kSR1_Macronix, &kCR1_Macronix, nullptr, nullptr } },
    { 0x02, CM_14, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PP, CommandNames{{ "PP", "Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RD, CommandNames{{ "READ", "Read Data", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRDI, CommandNames{{ "WRDI", "Write Disable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDSR, CommandNames{{ "RDSR", "Read Status Register", nullptr, nullptr }}), { &kSR1_Macronix, nullptr, nullptr, nullptr } },
    { 0x06, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WREN, CommandNames{{ "WREN", "Write Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_FAST, CommandNames{{ "FAST_READ", "Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x15, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDCR, CommandNames{{ "RDCR", "Read Configuration Register", nullptr, nullptr }}), { &kCR1_Macronix, nullptr, nullptr, nullptr } },
    { 0x20, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.SE4, CommandNames{{ "SE", "Sector Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x2B, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDSCUR, CommandNames{{ "RDSCUR", "Read Security Register", nullptr, nullptr }}), { &kSecReg_Macronix, nullptr, nullptr, nullptr } },
    { 0x2F, CM_1,  KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRSCUR, CommandNames{{ "WRSCUR", "Write Security Register", nullptr, nullptr }}), { &kSecReg_Macronix, nullptr, nullptr, nullptr } },
    { 0x30, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PER, CommandNames{{ "RESUME", "Program/Erase Resume", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    // NOTE: Most MX25-series datasheets do not advertize 0x32. This is documented in an app-note that one of the parts supports this instruction.
    // It may be necessary to define multiple commandsets around macronix parts to avoid incompatibility with is instruction if it has multiple definitions.
    { 0x32, CM_1,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PP_QI, CommandNames{{ "QPP", "Quad-Input Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_QUAD,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.QPIEN, CommandNames{{ "EQIO", "Enable QPI", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x38, CM_1,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PP_QIO, CommandNames{{ "4PP", "Quad I/O Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   8, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_DO, CommandNames{{ "DREAD", "Dual Output Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.BE32, CommandNames{{ "BE32K", "32kB Block Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RSTEN, CommandNames{{ "RSTEN", "Reset Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x68, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WPSEL, CommandNames{{ "WPSEL", "Write Protection Selection", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   8, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_QO, CommandNames{{ "QREAD", "Quad Output Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x75, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PES, CommandNames{{ "SUSPEND", "Program/Erase Suspend", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PER, CommandNames{{ "RESUME", "Program/Erase Resume", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x7E, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.GBLK, CommandNames{{ "GBLK", "Gang Block Lock", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x98, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.GBULK, CommandNames{{ "GBULK", "Gang Block Unlock", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x99, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RST, CommandNames{{ "RST", "Software Reset", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDID_JEDEC, CommandNames{{ "RDID", "Read Identification", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xAF, CM_4,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDID_QPI, CommandNames{{ "QPIID", "QPI ID Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB0, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PES, CommandNames{{ "SUSPEND", "Program/Erase Suspend", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB1, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.ENSO, CommandNames{{ "ENSO", "Enter Secured OTP", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.DP, CommandNames{{ "DP", "Deep Power-Down", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   4, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_DIO, CommandNames{{ "2READ", "Dual I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xC0, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.SBL, CommandNames{{ "SBL", "Set Burst Length", nullptr, nullptr }}), { &kBurst_Macronix, nullptr, nullptr, nullptr } },
    { 0xC1, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.EXSO, CommandNames{{ "EXSO", "Exit Secured OTP", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xC7, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    // NOTE: Some parts reportedly support 0x52 as a 64kB bloeck erase instead of 32kB.
    { 0xD8, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.BE64, CommandNames{{ "BE", "64kB Block Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xEB, CM_14, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   6, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_QIO, CommandNames{{ "4READ", "Quad I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xF5, CM_4,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_SINGLE, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.QPIDI, CommandNames{{ "RSTQIO", "Reset QPI", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// GIGADEVICE (id = 0xC8)
// ===========================================================================

static constexpr DummyPhaseHandlers kDummyPhaseHandlers_GigaDevice = {
    GetDummyCount_GigaDevice, WatchDummyRegister_GigaDevice, nullptr
};

static const BitField kBits_SR1_GigaDevice[] = {
    { "SRP0", 7, 7 }, { "BP", 6, 2 }, { "WEL", 1, 1 }, { "WIP", 0, 0 }
};
static const BitField kBits_SR2_GigaDevice[] = {
    { "SUS1", 7, 7 }, { "CMP", 6, 6 }, { "LB", 5, 3 },
    { "SUS2", 2, 2 }, { "QE", 1, 1 }, { "SRP1", 0, 0 }
};
static const BitField kBits_SR3_GigaDevice[] = {
    { "DRV", 6, 5 }, { "DC", 0, 0 }
};
static const RegisterData kSR1_GigaDevice = { "SR1", 8, kBits_SR1_GigaDevice, 4 };
static const RegisterData kSR2_GigaDevice = { "SR2", 8, kBits_SR2_GigaDevice, 6 };
static const RegisterData kSR3_GigaDevice = { "SR3", 8, kBits_SR3_GigaDevice, 2 };

// 0xBB and 0xEB include a mode byte in their documented DC=0 latency.
static const SpiCmdData kCmds_GigaDevice[] = {
    { 0x01, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRSR1, CommandNames{{ "WRSR1", "Write SR1", nullptr, nullptr }}), { &kSR1_GigaDevice, nullptr, nullptr, nullptr } },
    { 0x02, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PP, CommandNames{{ "PP", "Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RD, CommandNames{{ "READ", "Read Data", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRDI, CommandNames{{ "WRDI", "Write Disable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDSR1, CommandNames{{ "RDSR1", "Read SR1", nullptr, nullptr }}), { &kSR1_GigaDevice, nullptr, nullptr, nullptr } },
    { 0x06, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WREN, CommandNames{{ "WREN", "Write Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.RD_FAST, CommandNames{{ "FAST_READ", "Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x11, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRSR3, CommandNames{{ "WRSR3", "Write SR3", nullptr, nullptr }}), { &kSR3_GigaDevice, nullptr, nullptr, nullptr } },
    { 0x15, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDSR3, CommandNames{{ "RDSR3", "Read SR3", nullptr, nullptr }}), { &kSR3_GigaDevice, nullptr, nullptr, nullptr } },
    { 0x20, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.SE4, CommandNames{{ "SE", "4kB Sector Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x31, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRSR2, CommandNames{{ "WRSR2", "Write SR2", nullptr, nullptr }}), { &kSR2_GigaDevice, nullptr, nullptr, nullptr } },
    { 0x32, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PP_QI, CommandNames{{ "QPP", "Quad Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDSR2, CommandNames{{ "RDSR2", "Read SR2", nullptr, nullptr }}), { &kSR2_GigaDevice, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.RD_DO, CommandNames{{ "DOUT", "Dual Output Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x42, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PRSECR, CommandNames{{ "PRSECR", "Program Security Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x44, CM_1, KIND_OTHER, OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.ERSECR, CommandNames{{ "ERSECR", "Erase Security Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x48, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.RDSECR, CommandNames{{ "RDSECR", "Read Security Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x4B, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.RDUID, CommandNames{{ "UID", "Read Unique ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.WRENVSR, CommandNames{{ "WRENVSR", "Write Enable for Volatile SR", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.BE32, CommandNames{{ "BE32", "32kB Block Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.SFDP, CommandNames{{ "SFDP", "Read SFDP", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RSTEN, CommandNames{{ "RSTEN", "Enable Reset", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 1, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.RD_QO, CommandNames{{ "QOUT", "Quad Output Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x75, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PES, CommandNames{{ "PES", "Program/Erase Suspend", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x77, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_QUAD, DM_QUAD, NM_KEEP, 6, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.SBW, CommandNames{{ "SBW", "Set Burst with Wrap", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.PER, CommandNames{{ "PER", "Program/Erase Resume", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDID_MFR, CommandNames{{ "REMS", "Read Manufacturer/Device ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x99, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RST, CommandNames{{ "RST", "Reset", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.RDID_JEDEC, CommandNames{{ "RDID", "Read Identification", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 3, DUMMY_MODE_BYTES,  kSI, Inherit(common_names.RDP_ID, CommandNames{{ "RDP", "Release Power-Down / Read ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.DP, CommandNames{{ "DP", "Deep Power-Down", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP, 0, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_DIO, CommandNames{{ "DIOR", "Dual I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, true },
    { 0xC7, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,   kSI, Inherit(common_names.BE64, CommandNames{{ "BE64", "64kB Block Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xEB, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP, 4, DUMMY_MODE_CYCLES, kSI, Inherit(common_names.RD_QIO, CommandNames{{ "QIOR", "Quad I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, true },
};

// ===========================================================================
// INFINEON (id = 0x01, Spansion)
// ===========================================================================

static const BitField kBits_SR1_Infineon[] = {
    { "SRWD",  7, 7 },
    { "P_ERR", 6, 6 },
    { "E_ERR", 5, 5 },
    { "BP",    4, 2 },
    { "WEL",   1, 1 },
    { "WIP",   0, 0 }
};
static const BitField kBits_CR1_Infineon[] = {
    { "LC",     7, 6 },
    { "TBPROT", 5, 5 },
    { "DNU",    4, 4 },
    { "BPNV",   3, 3 },
    { "TBPARM", 2, 2 },
    { "QUAD",   1, 1 },
    { "FREEZE", 0, 0 }
};
static const BitField kBits_SR2_Infineon[] = {
    { "RFU", 7, 2 },
    { "ES",  1, 1 },
    { "PS",  0, 0 }
};
static const RegisterData kSR1_Infineon = { "SR1", 8, kBits_SR1_Infineon, 6 };
static const RegisterData kCR1_Infineon = { "CR1", 8, kBits_CR1_Infineon, 7 };
static const RegisterData kSR2_Infineon = { "SR2", 8, kBits_SR2_Infineon, 3 };

static const SpiCmdData kCmds_Infineon[] = {
    { 0x01, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.WRSR_CR, CommandNames{{ "WRSR", "Write SRs", nullptr, nullptr }}),                    { &kSR1_Infineon, &kCR1_Infineon, nullptr, nullptr } },
    { 0x02, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.PP, CommandNames{{ "PP", "Page Program", nullptr, nullptr }}),                        { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RD, CommandNames{{ "READ", "Read", nullptr, nullptr }}),                              { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.WRDI, CommandNames{{ "WRDI", "Write Disable", nullptr, nullptr }}),                   { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RDSR1, CommandNames{{ "RDSR", "Read SR1", nullptr, nullptr }}),                       { &kSR1_Infineon, nullptr, nullptr, nullptr } },
    { 0x06, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.WREN, CommandNames{{ "WREN", "Write Enable", nullptr, nullptr }}),                    { nullptr, nullptr, nullptr, nullptr } },
    { 0x07, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RDSR2, CommandNames{{ "RDSR2", "Read SR2", nullptr, nullptr }}),                      { &kSR2_Infineon, nullptr, nullptr, nullptr } },
    //{ 0x14, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "ABRD", "Auto Boot Register Read", nullptr, nullptr },         { nullptr, nullptr, nullptr, nullptr } }, // TODO add reg structures
    //{ 0x15, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "ABWR", "Auto Boot Register Write", nullptr, nullptr },        { nullptr, nullptr, nullptr, nullptr } }, // TODO add reg structures
    //{ 0x16, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "BRRD", "Bank Register Read", nullptr, nullptr },              { nullptr, nullptr, nullptr, nullptr } }, // TODO add reg structures
    //{ 0x17, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "BRWR", "Bank Register Write", nullptr, nullptr },             { nullptr, nullptr, nullptr, nullptr } }, // TODO add reg structures
    { 0x18, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES, kSI, Inherit(common_names.RDECCSR, CommandNames{{ "ECCRD", "ECC SR Read", nullptr, nullptr }}),                 { nullptr, nullptr, nullptr, nullptr } },
    { 0x20, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.PSE4, CommandNames{{ "P4E", "4-KB Parameter Sector Erase", nullptr, nullptr }}),      { nullptr, nullptr, nullptr, nullptr } },
    { 0x30, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.CLSR, CommandNames{{ "CLSR", "Clear SR", nullptr, nullptr }}),                        { nullptr, nullptr, nullptr, nullptr } },
    { 0x32, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.PP_QI, CommandNames{{ "QPP", "Quad Page Program", nullptr, nullptr }}),               { nullptr, nullptr, nullptr, nullptr } },
    //{ 0x33, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "RDSR3", "Read SR3", nullptr, nullptr },                       { &kSR3_Infineon, nullptr, nullptr, nullptr } },
    { 0x35, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RDCR, CommandNames{{ "RDCR", "Read CR", nullptr, nullptr }}),                         { &kCR1_Infineon, nullptr, nullptr, nullptr } },
    //{ 0x39, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "SBP", "Set Block/Pointer Protection", nullptr, nullptr },     { nullptr, nullptr, nullptr, nullptr } },
    { 0x41, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RDDLP, CommandNames{{ "DLPRD", "Data Learning Pattern Read", nullptr, nullptr }}),    { nullptr, nullptr, nullptr, nullptr } },
    { 0x42, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.PRSECR, CommandNames{{ "PRSECR", "Program Security Registers", nullptr, nullptr }}),  { nullptr, nullptr, nullptr, nullptr } },
    { 0x43, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.PRNVDLR, CommandNames{{ "PNVDLR", "Program NVDLR", nullptr, nullptr }}),              { nullptr, nullptr, nullptr, nullptr } },
    //{ 0x44, CM_1, KIND_OTHER, OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "ERSECR", "Erase Security Registers", nullptr, nullptr },      { nullptr, nullptr, nullptr, nullptr } },
    //{ 0x48, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES, kSI, { "RDSECR", "Read Security Registers", nullptr, nullptr },       { nullptr, nullptr, nullptr, nullptr } },
    { 0x4A, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.WRVDLR, CommandNames{{ "WVDLR", "Write VDLR", nullptr, nullptr }}),                   { nullptr, nullptr, nullptr, nullptr } },
    //{ 0x50, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, { "WRENVSR", "Write Enable for Volatile SR", nullptr, nullptr }, { nullptr, nullptr, nullptr, nullptr } },
    //{ 0x77, CM_1, KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_QUAD, DM_KEEP, NM_KEEP, 3, DUMMY_MODE_BYTES, kSI, { "SBW", "Set Burst with Wrap", nullptr, nullptr },              { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RDID_MFR, CommandNames{{ "READ_ID", "Read Electronic Manufacturer/Device ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RDID_CFI, CommandNames{{ "RDID", "Read ID-CFI", nullptr, nullptr }}),                 { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 3, DUMMY_MODE_BYTES, kSI, Inherit(common_names.RDES, CommandNames{{ "RES", "Read Electronic Signature", nullptr, nullptr }}),        { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.BRAC, CommandNames{{ "BRAC", "Bank Register Access", nullptr, nullptr }}),            { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_1, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.SE64_256, CommandNames{{ "SE", "64-KB or 256-KB Erase", nullptr, nullptr }}),         { nullptr, nullptr, nullptr, nullptr } },
    { 0xF0, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.RST, CommandNames{{ "RESET", "Software Reset", nullptr, nullptr }}),                  { nullptr, nullptr, nullptr, nullptr } },
    { 0xFF, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE,  kSI, Inherit(common_names.MBR, CommandNames{{ "MBR", "Mode Bit Reset", nullptr, nullptr }}),                    { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// ISSI (id = 0x9D)
// ===========================================================================

static const BitField kBits_FuncReg_Issi[] = {
    { "IRL3", 7, 7 },
    { "IRL2", 6, 6 },
    { "IRL1", 5, 5 },
    { "IRL0", 4, 2 },
    { "ESUS", 3, 3 },
    { "PSUS", 2, 2 }
};
static const RegisterData kFuncReg_Issi = { "Function Register", 8, kBits_FuncReg_Issi, 6 };

static const SpiCmdData kCmds_Issi[] = {
    { 0x01, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR, CommandNames{{ "WRSR", "Write Status Registers", nullptr, nullptr }}), { &kSR1_Common, &kSR2_Common, nullptr, nullptr } },
    { 0x02, CM_14, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP, CommandNames{{ "PP", "Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RD, CommandNames{{ "RD", "Normal Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRDI, CommandNames{{ "WRDI", "Write Disable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR1, CommandNames{{ "RDSR1", "Read Status Register-1", nullptr, nullptr }}), { &kSR1_Common, nullptr, nullptr, nullptr } },
    { 0x06, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WREN, CommandNames{{ "WREN", "Write Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_FAST, CommandNames{{ "FRD", "Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   6, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_FAST, CommandNames{{ "FRD", "Fast Read (QPI)", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0C, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   6, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_WRAP, CommandNames{{ "BRWW", "Burst Read with Wrap", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0D, CM_14, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   6, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_DTR, CommandNames{{ "FRDTR", "Fast Read DTR", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x11, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR3, CommandNames{{ "WRSR3", "Write Status Register-3", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x15, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR3, CommandNames{{ "RDSR3", "Read Status Register-3", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x20, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.SE4, CommandNames{{ "SE", "4kB Sector Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x31, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRSR2, CommandNames{{ "WRSR2", "Write Status Register-2", nullptr, nullptr }}), { &kSR2_Common, nullptr, nullptr, nullptr } },
    { 0x32, CM_14, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PP_QI, CommandNames{{ "PPQ", "Page Program Quad-Input", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDSR2, CommandNames{{ "RDSR2", "Read Status Register-2", nullptr, nullptr }}), { &kSR2_Common, nullptr, nullptr, nullptr } },
    { 0x38, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_QUAD,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.QPIEN, CommandNames{{ "QPIEN", "Enter QPI Mode", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_DO, CommandNames{{ "FRDO", "Fast Read Dual-Output", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x42, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRFR, CommandNames{{ "WRFR", "Write Function Register", nullptr, nullptr }}), { &kFuncReg_Issi, nullptr, nullptr, nullptr } },
    { 0x48, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDFR, CommandNames{{ "RDFR", "Read Function Register", nullptr, nullptr }}), { &kFuncReg_Issi, nullptr, nullptr, nullptr } },
    { 0x4B, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RDUID, CommandNames{{ "UID", "Read Unique ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x4B, CM_4,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RDUID, CommandNames{{ "UID", "Read Unique ID (QPI)", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.WRENVSR, CommandNames{{ "WRENVSR", "Write Enable for Volatile Status Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE32, CommandNames{{ "BE", "BE32", "32kB Block Erase", nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.SFDP, CommandNames{{ "SFDP", "Read SFDP Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RSTEN, CommandNames{{ "RSTEN", "Software Reset Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   1, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.RD_QO, CommandNames{{ "FRQO", "Fast Read Quad-Output", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x75, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PES, CommandNames{{ "PES", "Program/Erase Suspend", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x77, CM_1,  KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_QUAD, DM_KEEP, NM_KEEP,   3, DUMMY_MODE_BYTES,  kSI,   Inherit(common_names.SBW, CommandNames{{ "SBWW", "Set Burst with Wrap", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.PER, CommandNames{{ "PER", "Program/Erase Resume", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_MFR, CommandNames{{ "MFID", "Read Manufacturer and Device ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x99, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RST, CommandNames{{ "RST", "Software Reset", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDID_JEDEC, CommandNames{{ "JID", "Read JEDEC ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.RDP_ID, CommandNames{{ "RDPD", "Release Deep Power-Down / Read Electronic ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.DP, CommandNames{{ "DP", "Deep Power-Down", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   4, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_DIO, CommandNames{{ "FRDIO", "Fast Read Dual-I/O", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xBD, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   4, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_DIO_DTR, CommandNames{{ "FRDDTR", "Fast Read Dual-I/O DTR", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xBD, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   5, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_DIO_DTR, CommandNames{{ "FRDDTR", "Fast Read Dual-I/O DTR (QPI)", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xC0, CM_4,  KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.SRP, CommandNames{{ "SRP", "Set Read Parameters", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xC7, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.BE64, CommandNames{{ "BE", "BE64", "64kB Block Erase", nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xEB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   6, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_QIO, CommandNames{{ "FRQIO", "Fast Read Quad-I/O", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xEB, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   6, DUMMY_MODE_CYCLES, kSI,   Inherit(common_names.RD_QIO, CommandNames{{ "FRQIO", "Fast Read Quad-I/O (QPI)", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xED, CM_14, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   5, DUMMY_MODE_CYCLES, kSIOO, Inherit(common_names.RD_QIO_DTR, CommandNames{{ "FRQDTR", "Fast Read Quad-I/O DTR", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xFF, CM_4,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_SINGLE, 0, DUMMY_MODE_NONE,   kSI,   Inherit(common_names.QPIDI, CommandNames{{ "QPIDI", "Exit QPI Mode", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// MICRON (id = 0x20, STMicroelectronics)
// ===========================================================================

static constexpr DummyPhaseHandlers kDummyPhaseHandlers_Micron = {
    GetDummyCount_Micron, WatchDummyRegister_Micron, ResetDummyState_Micron
};

static const BitField kBits_NVCR_Micron[] = {
    { "DCC",        15, 12 },
    { "XIPMODE",    11, 9  },
    { "ODS",        8,  6  },
    { "DTR",        5,  5  },
    { "Reset/Hold", 4,  4  },
    { "QUAD",       3,  3  },
    { "DUAL",       2,  2  }
};
static const BitField kBits_VCR_Micron[] = {
    { "DCC",  7, 4 },
    { "XIP",  3, 3 },
    { "Wrap", 1, 0 }
};
static const BitField kBits_EVCR_Micron[] = {
    { "QUAD",       7, 7 },
    { "DUAL",       6, 6 },
    { "DTR",        5, 5 },
    { "Reset/Hold", 4, 4 },
    { "Reserved",   3, 3 },
    { "ODS",        2, 0 }
};
static const BitField kBits_SR_Micron[] = {
    { "SR WRDI",         7, 7 },
    { "BP3",             6, 6 },
    { "Top/Bottom",      5, 5 },
    { "BP[2:0]",         4, 2 },
    { "WEL",             1, 1 },
    { "WIP",             0, 0 },
};
static const BitField kBits_FlagSR_Micron[] = {
    { "RDY",             7, 7 },
    { "Erase suspend",   6, 6 },
    { "Erase fail",      5, 5 },
    { "Program fail",    4, 4 },
    { "VPP fail",        3, 3 },
    { "Program suspend", 2, 2 },
    { "Protection fail", 1, 1 }
};
static const RegisterData kNVCR_Micron    = { "Non-Volatile CR", 16, kBits_NVCR_Micron, 7 };
static const RegisterData kVCR_Micron     = { "Volatile CR", 8, kBits_VCR_Micron, 3 };
static const RegisterData kEVCR_Micron    = { "Enhanced Volatile CR", 8, kBits_EVCR_Micron, 6 };
static const RegisterData kSR_Micron      = { "SR", 8, kBits_SR_Micron, 6 };
static const RegisterData kFlagSR_Micron  = { "Flag SR", 8, kBits_FlagSR_Micron, 7 };

// NOTE: The currently supported part does not define abbreviations.
static constexpr SpiCmdData kCmds_Micron[] = {
    { 0x01, CM_124, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRSR),        { &kSR_Micron, nullptr, nullptr, nullptr } },
    { 0x02, CM_124, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PP),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1,   KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RD),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRDI),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_124, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDSR),        { &kSR_Micron, nullptr, nullptr, nullptr } },
    { 0x06, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WREN),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_124, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_FAST),     { nullptr, nullptr, nullptr, nullptr } },
    { 0x0D, CM_124, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   6, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_DTR, CommandNames{{ "DTRFR", "DTR Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x20, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.SSE),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x32, CM_14,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PP_QI),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x35, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_QUAD,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.QPIEN, CommandNames{{ "EQIO", "Enable Quad I/O Protocol", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x38, CM_14,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PP_QI_EXT),   { nullptr, nullptr, nullptr, nullptr } },
    { 0x3B, CM_12,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_DO),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x3D, CM_12,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   6, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_DO_DTR, CommandNames{{ "DTRDOR", "DTR Dual Output Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x42, CM_124, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PROTP),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x4B, CM_124, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RDOTP),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.CLFSR),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.BE32),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_124, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.SFDP),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.CE),          { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RSTEN),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_QO),       { nullptr, nullptr, nullptr, nullptr } },
    { 0x6D, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   6, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_QO_DTR, CommandNames{{ "DTRQOR", "DTR Quad Output Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x70, CM_124, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDFSR),       { &kFlagSR_Micron, nullptr, nullptr, nullptr } },
    { 0x75, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PES),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PER),         { nullptr, nullptr, nullptr, nullptr } },
    { 0x81, CM_124, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRVCR),       { &kVCR_Micron, nullptr, nullptr, nullptr } },
    { 0x85, CM_124, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDVCR),       { &kVCR_Micron, nullptr, nullptr, nullptr } },
    { 0x61, CM_124, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WREVCR),      { &kEVCR_Micron, nullptr, nullptr, nullptr } },
    { 0x65, CM_124, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDEVCR),      { &kEVCR_Micron, nullptr, nullptr, nullptr } },
    { 0xA2, CM_12,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PP_DI),       { nullptr, nullptr, nullptr, nullptr } },
    { 0xAF, CM_124, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDID_MIO),    { nullptr, nullptr, nullptr, nullptr } },
    { 0xB1, CM_124, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRNVCR),      { &kNVCR_Micron, nullptr, nullptr, nullptr } },
    { 0xB5, CM_124, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDNVCR),      { &kNVCR_Micron, nullptr, nullptr, nullptr } },
    { 0xBB, CM_12,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_DIO),      { nullptr, nullptr, nullptr, nullptr } },
    { 0xBD, CM_12,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_KEEP, NM_KEEP,   6, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_DIO_DTR, CommandNames{{ "DTRDIO", "DTR Dual Input/Output Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xC7, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.CE),          { nullptr, nullptr, nullptr, nullptr } },
    { 0xD2, CM_12,  KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PP_DI_EXT),   { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_124, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.SE),          { nullptr, nullptr, nullptr, nullptr } },
    { 0xE5, CM_124, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_BITS_24, AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRLR),        { nullptr, nullptr, nullptr, nullptr } },
    { 0xE7, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_QIO_WORD), { nullptr, nullptr, nullptr, nullptr } },
    { 0xE8, CM_124, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_BITS_24, AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDLR),        { nullptr, nullptr, nullptr, nullptr } },
    { 0xEB, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_KEEP, NM_KEEP,  10, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_QIO),      { nullptr, nullptr, nullptr, nullptr } },
    { 0xED, CM_14,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_QIO_DTR, CommandNames{{ "DTRQIO", "DTR Quad Input/Output Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x96, CM_124, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RDGPR, CommandNames{{ "RDPGR", "Read General Purpose Read Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9E, CM_1,   KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDID),        { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_1,   KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDID_JEDEC),  { nullptr, nullptr, nullptr, nullptr } },
    { 0x99, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RST),         { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDP),         { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.DP),          { nullptr, nullptr, nullptr, nullptr } },
    { 0xF5, CM_124, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_SINGLE, 0, DUMMY_MODE_NONE, kSI,  Inherit(common_names.QPIDI, CommandNames{{ "RSTQIO", "Reset Quad I/O Protocol", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// MICROCHIP (id = 0x20, STMicroelectronics)
// ===========================================================================

static constexpr DummyPhaseHandlers kDummyPhaseHandlers_Microchip = {
    GetDummyCount_Microchip, WatchDummyRegister_Microchip, ResetDummyState_Microchip
};

static const BitField kBits_SR1_Microchip[] = {
    { "SRP0", 7, 7 }, { "SEC", 6, 6 }, { "TB", 5, 5 }, { "BP", 4, 2 },
    { "WEL", 1, 1 }, { "BUSY", 0, 0 }
};
static const BitField kBits_SR2_Microchip[] = {
    { "SUS", 7, 7 }, { "CMP", 6, 6 }, { "LB", 5, 3 },
    { "IOC", 1, 1 }, { "SRP1", 0, 0 }
};
static const BitField kBits_SR3_Microchip[] = {
    { "HLDRST", 7, 7 }, { "DRV", 6, 5 }, { "DC", 1, 0 }
};
static const BitField kBits_ReadParameters_Microchip[] = {
    { "Dummy", 5, 4 }, { "Wrap", 1, 0 }
};
static const RegisterData kSR1_Microchip = { "SR1", 8, kBits_SR1_Microchip, 6 };
static const RegisterData kSR2_Microchip = { "SR2", 8, kBits_SR2_Microchip, 5 };
static const RegisterData kSR3_Microchip = { "SR3", 8, kBits_SR3_Microchip, 3 };
static const RegisterData kReadParameters_Microchip = { "Read Parameters", 8, kBits_ReadParameters_Microchip, 2 };

static const SpiCmdData kCmds_Microchip[] = {
    { 0x01, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRSR1, CommandNames{{ "WRSR1", "Write Status Register 1", nullptr, nullptr }}), { &kSR1_Microchip, nullptr, nullptr, nullptr } },
    { 0x02, CM_14, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PP, CommandNames{{ "PP", "Page Program", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RD, CommandNames{{ "READ", "Read Memory", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRDI, CommandNames{{ "WRDI", "Write Disable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDSR1, CommandNames{{ "RDSR1", "Read Status Register 1", nullptr, nullptr }}), { &kSR1_Microchip, nullptr, nullptr, nullptr } },
    { 0x06, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WREN, CommandNames{{ "WREN", "Write Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RD_FAST, CommandNames{{ "FRD", "High-Speed Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_FAST, CommandNames{{ "FRD", "High-Speed Read QPI", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0C, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_WRAP, CommandNames{{ "RBQPI", "Read Burst with Wrap", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0D, CM_14, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_DTR, CommandNames{{ "DTRFR", "DTR Fast Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x0E, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_WRAP_DTR, CommandNames{{ "DTRRBQPI", "DTR Read Burst with Wrap", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0x11, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRSR3, CommandNames{{ "WRSR3", "Write Status Register 3", nullptr, nullptr }}), { &kSR3_Microchip, nullptr, nullptr, nullptr } },
    { 0x15, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDSR3, CommandNames{{ "RDSR3", "Read Status Register 3", nullptr, nullptr }}), { &kSR3_Microchip, nullptr, nullptr, nullptr } },
    { 0x20, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.SE4, CommandNames{{ "SE", "4kB Sector Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x31, CM_14, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRSR2, CommandNames{{ "WRSR2", "Write Status Register 2", nullptr, nullptr }}), { &kSR2_Microchip, nullptr, nullptr, nullptr } },
    { 0x35, CM_14, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDSR2, CommandNames{{ "RDSR2", "Read Status Register 2", nullptr, nullptr }}), { &kSR2_Microchip, nullptr, nullptr, nullptr } },
    { 0x38, CM_1,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_QUAD,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.QPIEN, CommandNames{{ "EQIO", "Enable QPI", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x3B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_DUAL, NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RD_DO, CommandNames{{ "SDOR", "Dual Output Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x42, CM_1,  KIND_OTHER, OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PRSECR, CommandNames{{ "PSR", "Program Security Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x44, CM_1,  KIND_OTHER, OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.ERSECR, CommandNames{{ "ESR", "Erase Security Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x48, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RDSECR, CommandNames{{ "RSR", "Read Security Register", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x4B, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RDUID, CommandNames{{ "RUID", "Read Unique ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x50, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.WRENVSR, CommandNames{{ "VSWREN", "Volatile Status Write Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x52, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.BE32, CommandNames{{ "BE32", "32kB Block Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x5A, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.SFDP, CommandNames{{ "SFDP", "Read SFDP", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x60, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x66, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RSTEN, CommandNames{{ "RSTEN", "Reset Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x6B, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_QUAD, NM_KEEP,   1, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RD_QO, CommandNames{{ "SQOR", "Quad Output Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x75, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PES, CommandNames{{ "SUS", "Program Erase Suspend", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x7A, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.PER, CommandNames{{ "RES", "Program Erase Resume", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x90, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDID_MFR, CommandNames{{ "RMDID", "Read Manufacturer Device ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x92, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RDID_MFR_DIO, CommandNames{{ "RMDSDIO", "Read ID Dual I/O", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x94, CM_1,  KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   6, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RDID_MFR_QIO, CommandNames{{ "RMDQPIO", "Read ID Quad I/O", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x99, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RST, CommandNames{{ "RST", "Reset", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.RDID_JEDEC, CommandNames{{ "JEDEC", "Read JEDEC ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xAB, CM_14, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   3, DUMMY_MODE_BYTES, kSI,   Inherit(common_names.RDP_ID, CommandNames{{ "RPD", "Release Power-Down / Read ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_14, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.DP, CommandNames{{ "PD", "Enter Power-Down", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xBB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   0, DUMMY_MODE_CYCLES,  kSIOO, Inherit(common_names.RD_DIO, CommandNames{{ "SDIOR", "Dual I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xBD, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_DUAL, DM_DUAL, NM_KEEP,   6, DUMMY_MODE_CYCLES,  kSIOO, Inherit(common_names.RD_DIO_DTR, CommandNames{{ "DTRDIOR", "DTR Dual I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xC0, CM_4,  KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.SRP, CommandNames{{ "SRP", "Set Read Parameters", nullptr, nullptr }}), { &kReadParameters_Microchip, nullptr, nullptr, nullptr } },
    { 0xC7, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.CE, CommandNames{{ "CE", "Chip Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xD8, CM_14, KIND_DATA,  OP_ERASE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.BE64, CommandNames{{ "BE64", "64kB Block Erase", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xE7, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   2, DUMMY_MODE_CYCLES,  kSIOO, Inherit(common_names.RD_QIO_WORD, CommandNames{{ "WQIOR", "Word Quad I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xEB, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSIOO, Inherit(common_names.RD_QIO, CommandNames{{ "FQIOR", "Fast Quad I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20 },
    { 0xED, CM_1,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_QUAD, DM_QUAD, NM_KEEP,   8, DUMMY_MODE_CYCLES,  kSIOO, Inherit(common_names.RD_QIO_DTR, CommandNames{{ "DTRQIOR", "DTR Quad I/O Read", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0x30, 0x20, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xED, CM_4,  KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP,   4, DUMMY_MODE_CYCLES,  kSI,   Inherit(common_names.RD_QIO_DTR, CommandNames{{ "DTRQIOR", "DTR Quad I/O Read (QPI)", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr }, 0, 0, false, DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA },
    { 0xFF, CM_4,  KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_SINGLE, 0, DUMMY_MODE_NONE, kSI,   Inherit(common_names.QPIDI, CommandNames{{ "RSTQIO", "Exit QPI", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// FUJITSU FRAM (id = 0x04)
// Note depending on FRAM the address size may be 16-bit or 24-bit. Users should
// manually specify the address size in the settings.
// ===========================================================================

static const BitField kBits_SR_Fujitsu[] = {
    { "WPEN",  7, 7 },
    { "SPARE", 6, 4 },
    { "BP",    3, 2 },
    { "WEL",   1, 1 }
};
static const RegisterData kSR_Fujitsu = { "SR", 8, kBits_SR_Fujitsu, 4 };

static const SpiCmdData kCmds_Fujitsu[] = {
    { 0x01, CM_1, KIND_REG,   OP_WRITE, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.WRSR, CommandNames{{ "WRSR", "Write SR", nullptr, nullptr }}), { &kSR_Fujitsu, nullptr, nullptr, nullptr } },
    { 0x02, CM_1, KIND_DATA,  OP_WRITE, SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.WRITE, CommandNames{{ "WRITE", "Write Memory", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x03, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.RD, CommandNames{{ "READ", "Read Memory", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x04, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.WRDI, CommandNames{{ "WRDI", "Write Disable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x05, CM_1, KIND_REG,   OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.RDSR, CommandNames{{ "RDSR", "Read SR",  nullptr, nullptr }}), { &kSR_Fujitsu, nullptr, nullptr, nullptr } },
    { 0x06, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.WREN, CommandNames{{ "WREN", "Write Enable", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x0B, CM_1, KIND_DATA,  OP_READ,  SPI_FLASH_ADDR_ADAPT,   AM_KEEP, DM_KEEP, NM_KEEP, 1, DUMMY_MODE_BYTES, kSI, Inherit(common_names.RD_FAST, CommandNames{{ "FSTRD", "Fast Read Memory", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0x9F, CM_1, KIND_OTHER, OP_READ,  SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.RDID_JEDEC, CommandNames{{ "RDID", "Read Device ID", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
    { 0xB9, CM_1, KIND_CTRL,  OP_OTHER, SPI_FLASH_ADDR_BITS_0,  AM_KEEP, DM_KEEP, NM_KEEP, 0, DUMMY_MODE_NONE, kSI, Inherit(common_names.DP, CommandNames{{ "SLEEP", "Deep Power-Down", nullptr, nullptr }}), { nullptr, nullptr, nullptr, nullptr } },
};

// ===========================================================================
// Master command-set table
// Generally targets NOR-flash (and FRAM).
// Generally targets 25-series (SPI interface) memories.
// Generally targets 128Mb/16MB chips, where available.
// Generally targets QPI/DTR compatible chips, where available.
// - Alliance Memory (Ex: AS25F1128MQ)          JEDEC[ID: 0x52, DEV: 0x42]
// - GigaDevice      (Ex: GD25R128E)            JEDEC[ID: 0xC8, DEV: 0x40]
// - Fujitsu         (Ex: MB85RS64V/MB85RS4MT)  JEDEC[ID: 0x04]
// - Infineon        (Ex: S25FL128S)            JEDEC[ID: 0x01, DEV: 0x20]
// - ISSI            (Ex: IS25WJ128F)           JEDEC[ID: 0x9D, DEV: 0x71]
// - Macronix        (Ex: MX25L12833F)          JEDEC[ID: 0xC2, DEV: 0x20]
// - Microchip       (Ex: MC25VF128)            JEDEC[ID: 0x20, DEV: 0x40]
// - Micron          (Ex: MT25QL128ABB)         JEDEC[ID: 0x20, DEV: 0xBA]
// - Renesas         (Ex: AT25SF128A)           JEDEC[ID: 0x1F, DEV: 0x89]
// - Winbond         (Ex: W25Q128JV)            JEDEC[ID: 0xEF, DEV: 0x40]
// ===========================================================================

static const CmdSet kCmdSets[] = {
    // { id,                       sub-id,                      name,                       cmds,               cmdCount,                                           dummy handlers }
    { SPI_FLASH_CMDSET_COMMON,     SPI_FLASH_CMDSET_COMMON,     "Unspecified",              kCmds_Common,       static_cast<uint16_t>(std::size(kCmds_Common)) },
    { SPI_FLASH_CMDSET_ALLIANCE,   SPI_FLASH_CMDSET_ALLIANCE,   "AS25 (Alliance Memory)",   kCmds_Alliance,     static_cast<uint16_t>(std::size(kCmds_Alliance)) },
    { SPI_FLASH_CMDSET_FUJITSU,    SPI_FLASH_CMDSET_FUJITSU,    "MB85 (Fujitsu)",           kCmds_Fujitsu,      static_cast<uint16_t>(std::size(kCmds_Fujitsu)) },
    { SPI_FLASH_CMDSET_GIGADEVICE, SPI_FLASH_CMDSET_GIGADEVICE, "GD25 (GigaDevice)",        kCmds_GigaDevice,   static_cast<uint16_t>(std::size(kCmds_GigaDevice)), &kDummyPhaseHandlers_GigaDevice },
    { SPI_FLASH_CMDSET_INFINEON,   SPI_FLASH_CMDSET_SPANSION,   "S25 (Infineon/Spansion)",  kCmds_Infineon,     static_cast<uint16_t>(std::size(kCmds_Infineon)) },
    { SPI_FLASH_CMDSET_ISSI,       SPI_FLASH_CMDSET_ISSI,       "IS25 (ISSI)",              kCmds_Issi,         static_cast<uint16_t>(std::size(kCmds_Issi)) },
    { SPI_FLASH_CMDSET_MACRONIX,   SPI_FLASH_CMDSET_MACRONIX,   "MX25 (Macronix)",          kCmds_Macronix,     static_cast<uint16_t>(std::size(kCmds_Macronix)) },
    { SPI_FLASH_CMDSET_MICROCHIP,  SPI_FLASH_CMDSET_ST_MICRO,   "MC25 (Microchip/STMicro)", kCmds_Microchip,    static_cast<uint16_t>(std::size(kCmds_Microchip)),  &kDummyPhaseHandlers_Microchip },
    { SPI_FLASH_CMDSET_MICRON,     SPI_FLASH_CMDSET_ST_MICRO,   "MT25 (Micron/STMicro)",    kCmds_Micron,       static_cast<uint16_t>(std::size(kCmds_Micron)),     &kDummyPhaseHandlers_Micron },
    { SPI_FLASH_CMDSET_RENESAS,    SPI_FLASH_CMDSET_RENESAS,    "AT25 (Renesas/Atmel)",     kCmds_Renesas,      static_cast<uint16_t>(std::size(kCmds_Renesas)) },
    { SPI_FLASH_CMDSET_WINBOND,    SPI_FLASH_CMDSET_NEXCOM,     "W25 (Winbond/Nexcom)",     kCmds_Winbond,      static_cast<uint16_t>(std::size(kCmds_Winbond)) },
};
static constexpr size_t kCmdSetCount = std::size(kCmdSets);

const char* GetJedecManufacturerName(uint8_t manufacturer_id)
{
    struct Manufacturer
    {
        int id;
        const char* name;
    };
    // Display labels are keyed by the ID byte, independently of the selected
    // command set. Some include flash-vendor aliases alongside JEP106AJ names.
    static constexpr Manufacturer manufacturers[] = {
        { SPI_FLASH_CMDSET_SPANSION,   "Spansion (AMD)" },
        { SPI_FLASH_CMDSET_FUJITSU,    "Fujitsu" },
        { SPI_FLASH_CMDSET_RENESAS,    "Renesas (Atmel)" },
        { SPI_FLASH_CMDSET_ST_MICRO,   "ST Micro" },
        { SPI_FLASH_CMDSET_MICROCHIP,  "Microchip" },
        { SPI_FLASH_CMDSET_MICRON,     "Micron" },
        { SPI_FLASH_CMDSET_CYPRESS,    "Cypress" },
        { SPI_FLASH_CMDSET_ALLIANCE,   "Alliance" },
        { SPI_FLASH_CMDSET_ISSI,       "ISSI (Lucent)" },
        { SPI_FLASH_CMDSET_INFINEON,   "Infineon (Siemens)" },
        { SPI_FLASH_CMDSET_MACRONIX,   "Macronix" },
        { SPI_FLASH_CMDSET_GIGADEVICE, "GigaDevice (Apple)" },
        { SPI_FLASH_CMDSET_WINBOND,    "Winbond" },
        { SPI_FLASH_CMDSET_NEXCOM,     "NEXCOM" },
        { SPI_FLASH_CMDSET_NUMONYX,    "Numonyx" },
    };

    for (const Manufacturer& manufacturer : manufacturers)
    {
        if (manufacturer.id == manufacturer_id)
        {
            return manufacturer.name;
        }
    }
    return nullptr;
}

/**
 * @brief Look up a CmdSet entry by ID (returns first match).
 * 
 * @param id The ID of the command set to fetch. Usually this ID is
 *           related to the JEDEC ID of the manufacturer.
 * @return const CmdSet* - The command set.
 */
static const CmdSet* FindCmdSetById(int id)
{
    if (id < 0)
    {
        return nullptr;
    }
    for (size_t i = 0; i < kCmdSetCount; ++i)
    {
        if (kCmdSets[i].mId == id)
        {
            return &kCmdSets[i];
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// CmdSet method implementations
// ---------------------------------------------------------------------------

const SpiCmdData* CmdSet::GetCommand(BusMode mode, uint8_t code) const
{
    for (uint16_t i = 0; i < mCmdCount; ++i)
    {
        if (mCmds[i].mCode == code && mCmds[i].IsValidForMode(mode))
        {
            return &mCmds[i];
        }
    }

    return nullptr;
}

/**
 * @brief Resolves Micron dummy timing from the protocol and observed configuration.
 *
 * Cycle-based fast reads may use a configured count; otherwise selected commands
 * use protocol-specific defaults. Other commands retain their metadata count.
 *
 * @param cmd Command being decoded.
 * @param currentMode Bus mode during the dummy phase.
 * @param defaultMode Protocol mode; unused by this handler.
 * @param state Observed dummy timing configuration.
 * @return uint8_t - Dummy count in the units specified by the command metadata.
 */
static uint8_t GetDummyCount_Micron(const SpiCmdData& cmd,
                                    BusMode currentMode,
                                    BusMode defaultMode,
                                    const DummyPhaseState& state)
{
    uint8_t count = cmd.mDummyCount;
    if (cmd.mDummyMode == DUMMY_MODE_CYCLES)
    {
        switch (cmd.mCode)
        {
        case SPI_FLASH_CMD_FAST_READ:
        case SPI_FLASH_CMD_READ_OTP_ARRAY:
        case SPI_FLASH_CMD_READ_QUAD_OUT:
            count = (currentMode == QUAD) ? 10 : 8;
            break;
        case SPI_FLASH_CMD_DTR_FAST_READ:
            count = (currentMode == QUAD) ? 8 : 6;
            break;
        case SPI_FLASH_CMD_DTR_READ_DUAL_OUT:
        case SPI_FLASH_CMD_DTR_READ_DUAL_IO:
            count = 6;
            break;
        case SPI_FLASH_CMD_DTR_READ_QUAD_OUT:
            count = (currentMode == QUAD) ? 8 : 6;
            break;
        case SPI_FLASH_CMD_DTR_READ_QUAD_IO:
            count = 8;
            break;
        default:
            break;
        }

        const bool configurableRead = (cmd.mCode == SPI_FLASH_CMD_FAST_READ) ||
                                      (cmd.mCode == SPI_FLASH_CMD_READ_DUAL_OUT) ||
                                      (cmd.mCode == SPI_FLASH_CMD_READ_DUAL_IO) ||
                                      (cmd.mCode == SPI_FLASH_CMD_READ_QUAD_OUT) ||
                                      (cmd.mCode == SPI_FLASH_CMD_READ_QUAD_IO) ||
                                      (cmd.mCode == SPI_FLASH_CMD_DTR_FAST_READ) ||
                                      (cmd.mCode == SPI_FLASH_CMD_DTR_READ_DUAL_OUT) ||
                                      (cmd.mCode == SPI_FLASH_CMD_DTR_READ_DUAL_IO) ||
                                      (cmd.mCode == SPI_FLASH_CMD_DTR_READ_QUAD_OUT) ||
                                      (cmd.mCode == SPI_FLASH_CMD_DTR_READ_QUAD_IO);
        if (configurableRead && (state.mDummyCount != DummyPhaseState::kDefaultDummyCount))
        {
            count = state.mDummyCount;
        }
    }
    return count;
}

/**
 * @brief Resolves Microchip cycle-based dummy timing from observed settings.
 *
 * @param cmd Command being decoded.
 * @param currentMode Bus mode during the dummy phase; unused by this handler.
 * @param defaultMode Protocol mode used to select QPI read timing.
 * @param state Observed dummy control and read parameters.
 * @return uint8_t - Dummy count in the units specified by the command metadata.
 */
static uint8_t GetDummyCount_Microchip(const SpiCmdData& cmd,
                                       BusMode currentMode,
                                       BusMode defaultMode,
                                       const DummyPhaseState& state)
{
    uint8_t count = cmd.mDummyCount;
    if (cmd.mDummyMode == DUMMY_MODE_CYCLES)
    {
        const uint8_t dc = state.mDummyControl & 0x03;
        if ((defaultMode == QUAD) &&
            ((cmd.mCode == SPI_FLASH_CMD_FAST_READ) || (cmd.mCode == SPI_FLASH_CMD_BURST_READ_WRAP) ||
             (cmd.mCode == SPI_FLASH_CMD_DTR_FAST_READ) ||
             (cmd.mCode == SPI_FLASH_CMD_DTR_BURST_READ_WRAP)))
        {
            count = uint8_t(4 + 2 * ((state.mReadParameters >> 4) & 0x03));
        }
        else if ((cmd.mCode == SPI_FLASH_CMD_DTR_FAST_READ) ||
                 (cmd.mCode == SPI_FLASH_CMD_DTR_READ_DUAL_IO))
        {
            constexpr uint8_t dtrCycles[] = { 6, 4, 8, 10 };
            count = dtrCycles[dc];
        }
        else if (cmd.mCode == SPI_FLASH_CMD_DTR_READ_QUAD_IO)
        {
            constexpr uint8_t dtrCycles[] = { 8, 4, 6, 10 };
            count = dtrCycles[dc];
        }
        else if (cmd.mCode == SPI_FLASH_CMD_READ_DUAL_IO)
        {
            count = (dc & 1) ? 4 : 0;
        }
        else if (cmd.mCode == SPI_FLASH_CMD_READ_WORD_QUAD_IO)
        {
            count = (dc & 1) ? 6 : 2;
        }
        else if (cmd.mCode == SPI_FLASH_CMD_READ_QUAD_IO)
        {
            constexpr uint8_t remaining[] = { 4, 2, 6, 8 };
            count = remaining[dc];
        }

        const uint8_t modeCycles = (cmd.mCode == SPI_FLASH_CMD_DTR_READ_DUAL_IO) ? 2 :
                                   ((cmd.mCode == SPI_FLASH_CMD_DTR_READ_QUAD_IO) ? 1 : 0);
        if (cmd.mContinuousRead && count >= modeCycles)
        {
            count -= modeCycles;
        }
    }
    return count;
}

/**
 * @brief Applies GigaDevice dummy control to dual- and quad-I/O reads.
 *
 * @param cmd Command being decoded.
 * @param currentMode Bus mode during the dummy phase; unused by this handler.
 * @param defaultMode Protocol mode; unused by this handler.
 * @param state Observed dummy control setting.
 * @return uint8_t - Dummy count in the units specified by the command metadata.
 */
static uint8_t GetDummyCount_GigaDevice(const SpiCmdData& cmd,
                                        BusMode currentMode,
                                        BusMode defaultMode,
                                        const DummyPhaseState& state)
{
    if ((cmd.mCode == SPI_FLASH_CMD_READ_DUAL_IO) || (cmd.mCode == SPI_FLASH_CMD_READ_QUAD_IO))
    {
        return uint8_t(cmd.mDummyCount + 4 * (state.mDummyControl & 1));
    }
    else
    {
        return cmd.mDummyCount;
    }
}

/**
 * @brief Tracks Micron volatile and nonvolatile dummy-count settings.
 *
 * The volatile setting is taken from byte 0 and the nonvolatile setting from
 * byte 1. A count nibble of 0 or 0xF selects the protocol default.
 *
 * @param cmd Register read or write command.
 * @param offset Zero-based byte offset within the command payload.
 * @param value Decoded register byte.
 * @param state Per-capture dummy state to update.
 */
static void WatchDummyRegister_Micron(const SpiCmdData& cmd,
                                      uint64_t offset,
                                      uint8_t value,
                                      DummyPhaseState& state)
{
    const bool enhancedConfig = ((cmd.mCmdOp == OP_WRITE) && (cmd.mCode == SPI_FLASH_CMD_WRITE_ENHANCED_VOLATILE_CR)) ||
                                ((cmd.mCmdOp == OP_READ) && (cmd.mCode == SPI_FLASH_CMD_READ_ENHANCED_VOLATILE_CR));
    const bool volatileConfig = ((cmd.mCmdOp == OP_WRITE) && (cmd.mCode == SPI_FLASH_CMD_WRITE_VOLATILE_CR)) ||
                                ((cmd.mCmdOp == OP_READ) && (cmd.mCode == SPI_FLASH_CMD_READ_VOLATILE_CR));
    const bool nonvolatileConfig = ((cmd.mCmdOp == OP_WRITE) && (cmd.mCode == SPI_FLASH_CMD_WRITE_NONVOLATILE_CR)) ||
                                   ((cmd.mCmdOp == OP_READ) && (cmd.mCode == SPI_FLASH_CMD_READ_NONVOLATILE_CR));
    if ((volatileConfig && offset == 0) || (nonvolatileConfig && offset == 1))
    {
        const uint8_t count = (value >> 4) & 0x0F;
        const uint8_t decoded = (count == 0 || count == 0x0F) ? DummyPhaseState::kDefaultDummyCount : count;
        if (volatileConfig)
        {
            state.mDummyCount = decoded;
        }
        else
        {
            state.mNvcrDummyCount = decoded;
        }
    }
    if (enhancedConfig && offset == 0)
    {
        state.mDtrEnabled = (value & 0x20) == 0;
    }
    if (nonvolatileConfig && offset == 0)
    {
        state.mNvcrDtrEnabled = (value & 0x20) == 0;
    }
}

/**
 * @brief Tracks Microchip dummy control and read-parameter settings.
 *
 * Only the first byte of a relevant register operation updates the state.
 *
 * @param cmd Register read or write command.
 * @param offset Zero-based byte offset within the command payload.
 * @param value Decoded register byte.
 * @param state Per-capture dummy state to update.
 */
static void WatchDummyRegister_Microchip(const SpiCmdData& cmd,
                                         uint64_t offset,
                                         uint8_t value,
                                         DummyPhaseState& state)
{
    if (offset == 0)
    {
        if (((cmd.mCmdOp == OP_WRITE) && (cmd.mCode == SPI_FLASH_CMD_WRITE_STATUS_REG_3)) ||
            ((cmd.mCmdOp == OP_READ) && (cmd.mCode == SPI_FLASH_CMD_READ_STATUS_REG_3)))
        {
            state.mDummyControl = value & 3;
        }
        else if ((cmd.mCmdOp == OP_WRITE) && (cmd.mCode == SPI_FLASH_CMD_SET_READ_PARAMETERS))
        {
            state.mReadParameters = value;
        }
    }
}

/**
 * @brief Tracks the GigaDevice dummy-control bit from status register 3.
 *
 * Only the first byte of a relevant register read or write updates the state.
 *
 * @param cmd Register read or write command.
 * @param offset Zero-based byte offset within the command payload.
 * @param value Decoded register byte.
 * @param state Per-capture dummy state to update.
 */
static void WatchDummyRegister_GigaDevice(const SpiCmdData& cmd,
                                          uint64_t offset,
                                          uint8_t value,
                                          DummyPhaseState& state)
{
    if ((offset == 0) &&
        (((cmd.mCmdOp == OP_WRITE) && (cmd.mCode == SPI_FLASH_CMD_WRITE_STATUS_REG_3)) ||
         ((cmd.mCmdOp == OP_READ) && (cmd.mCode == SPI_FLASH_CMD_READ_STATUS_REG_3))))
    {
        state.mDummyControl = value & 1;
    }
}

/**
 * @brief Restores the tracked Micron dummy count from the nonvolatile setting.
 *
 * @param state Per-capture dummy state to update after a valid reset.
 */
static void ResetDummyState_Micron(DummyPhaseState& state)
{
    state.mDummyCount = state.mNvcrDummyCount;
    state.mDtrEnabled = state.mNvcrDtrEnabled;
}

/**
 * @brief Clears the tracked Microchip read parameters without changing dummy control.
 *
 * @param state Per-capture dummy state to update after a valid reset.
 */
static void ResetDummyState_Microchip(DummyPhaseState& state)
{
    state.mReadParameters = 0;
}

uint8_t CmdSet::GetDummyCount(const SpiCmdData& cmd,
                              BusMode currentMode,
                              BusMode defaultMode,
                              const DummyPhaseState& state) const
{
    if (mDummyPhaseHandlers && mDummyPhaseHandlers->mGetCount)
    {
        return mDummyPhaseHandlers->mGetCount(cmd, currentMode, defaultMode, state);
    }
    return cmd.mDummyCount;
}

void CmdSet::WatchDummyRegister(const SpiCmdData& cmd,
                                  uint64_t offset,
                                  uint8_t value,
                                  DummyPhaseState& state) const
{
    if (mDummyPhaseHandlers && mDummyPhaseHandlers->mObserveRegister)
    {
        mDummyPhaseHandlers->mObserveRegister(cmd, offset, value, state);
    }
}

void CmdSet::ResetDummyState(DummyPhaseState& state) const
{
    if (mDummyPhaseHandlers && mDummyPhaseHandlers->mResetState)
    {
        mDummyPhaseHandlers->mResetState(state);
    }
}

void CmdSet::GetValidCommands(BusMode mode, std::vector<uint8_t>& cmds) const
{
    for (uint16_t i = 0; i < mCmdCount; ++i)
    {
        if (!mCmds[i].IsValidForMode(mode))
        {
            continue;
        }

        uint8_t c  = mCmds[i].mCode;
        bool found = false;

        for (auto x : cmds)
        {
            if (x == c)
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            cmds.push_back(c);
        }
    }

    std::sort(cmds.begin(), cmds.end());
    cmds.erase(std::unique(cmds.begin(), cmds.end()), cmds.end());
}

void CmdSet::GetContinuousReadCommands(std::vector<const SpiCmdData*>& cmds) const
{
    for (uint16_t i = 0; i < mCmdCount; ++i)
    {
        if (!mCmds[i].mContinuousRead)
        {
            continue;
        }

        bool found = false;
        for (const SpiCmdData* existing : cmds)
        {
            if (existing->mCode == mCmds[i].mCode)
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            cmds.push_back(&mCmds[i]);
        }
    }
}

// ---------------------------------------------------------------------------
// SpiFlash runtime class
// ---------------------------------------------------------------------------

SpiFlash::SpiFlash()
    : mActiveCmdSet(nullptr)
    , mCurrentCmd(nullptr)
    , mSpiMode(SPI_MODE0)
    , mDefBusMode(SINGLE)
    , mCurBusMode(SINGLE)
    , mAddressBits(24)
    , mDataIn(false)
{
    for (size_t i = 0; i < kCmdSetCount; ++i)
    {
        mCmdSetPtrs.push_back(&kCmdSets[i]);
    }

    SelectCmdSet(SPI_FLASH_CMDSET_COMMON);
}

const CmdSet* SpiFlash::GetCommandSet(int id) const
{
    return FindCmdSetById(id);
}

void SpiFlash::SelectCmdSet(int id)
{
    mActiveCmdSet = GetCommandSet(id);
}

const SpiCmdData* SpiFlash::GetCommand(BusMode mode, uint8_t code) const
{
    return mActiveCmdSet ? mActiveCmdSet->GetCommand(mode, code) : nullptr;
}

void SpiFlash::GetValidCommands(std::vector<uint8_t>& cmds) const
{
    cmds.clear();
    if (mActiveCmdSet)
    {
        mActiveCmdSet->GetValidCommands(mCurBusMode, cmds);
    }
}

SpiFlash spiFlash;
