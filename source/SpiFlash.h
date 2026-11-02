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

#ifndef SPI_FLASH_H
#define SPI_FLASH_H

#include <cstddef>
#include <cstdint>
#include <vector>

struct BitField
{
    const char* mFieldName;
    uint8_t mUpperBit;
    uint8_t mLowerBit;

    uint32_t GetValue(uint64_t reg) const
    {
        return uint32_t((reg & ((1u << (mUpperBit + 1u)) - 1u)) >> mLowerBit);
    }
};

typedef BitField Bit;

struct RegisterData
{
    const char* mName;
    uint8_t mLen;
    const BitField* mBits;
    uint8_t mBitCount;

    const char* GetName() const
    {
        return mName;
    }

    size_t GetBitfieldCount() const
    {
        return mBitCount;
    }

    const BitField& at(size_t ix) const
    {
        return mBits[ix];
    }
};

enum SpiMode
{
    SPI_MODE0 = 0,
    SPI_MODE3 = 3
};

enum BusMode
{
    UNDEFINED = 0,
    SINGLE    = 1,
    DUAL      = 2,
    QUAD      = 4
};

enum CmdMode
{
    CM_RESERVED = 0,
    CM_1    = BusMode::SINGLE,
    CM_2    = BusMode::DUAL,
    CM_4    = BusMode::QUAD,
    CM_12   = (BusMode::SINGLE | BusMode::DUAL),
    CM_14   = (BusMode::SINGLE | BusMode::QUAD),
    CM_24   = (BusMode::DUAL | BusMode::QUAD),
    CM_124  = (BusMode::SINGLE | BusMode::DUAL | BusMode::QUAD),
    CM_ALL  = CM_124,
};

enum CmdOp
{
    OP_READ,
    OP_WRITE,
    OP_ERASE,
    OP_OTHER
};

enum CmdKind
{
    KIND_DATA,
    KIND_REG,
    KIND_CTRL,
    KIND_OTHER
};

enum AddrMode
{
    AM_KEEP   = 0,
    AM_SINGLE = BusMode::SINGLE,
    AM_DUAL   = BusMode::DUAL,
    AM_QUAD   = BusMode::QUAD
};

enum DataMode
{
    DM_KEEP   = 0,
    DM_SINGLE = BusMode::SINGLE,
    DM_DUAL   = BusMode::DUAL,
    DM_QUAD   = BusMode::QUAD
};

enum DummyMode
{
    DUMMY_MODE_NONE,
    DUMMY_MODE_CYCLES,
    DUMMY_MODE_BYTES
};

enum DtrPhase : uint8_t
{
    DTR_PHASE_COMMAND = 1 << 0,
    DTR_PHASE_ADDRESS = 1 << 1,
    DTR_PHASE_DUMMY   = 1 << 2,
    DTR_PHASE_DATA    = 1 << 3
};

enum NewMode
{
    NM_KEEP   = 0,
    NM_SINGLE = BusMode::SINGLE,
    NM_DUAL   = BusMode::DUAL,
    NM_QUAD   = BusMode::QUAD
};

struct CommandNames
{
    const char* mNames[4];
    // The referenced common entry must outlive this value.
    const CommandNames* mCommon = nullptr;
    bool mHasVendorNames = false; // Distinguishes explicit vendor names from inherited names.

    constexpr const char* operator[](size_t ix) const
    {
        return mNames[ix];
    }

    constexpr const CommandNames& Select(bool useCommon) const
    {
        return useCommon && mCommon ? *mCommon : *this;
    }
};

// Inherit all names, an abbreviation with local descriptions, or explicit vendor names.
constexpr CommandNames Inherit(const CommandNames& common)
{
    return { { common[0], common[1], common[2], common[3] }, &common };
}

constexpr CommandNames Inherit(const CommandNames& common, const char* name1,
                               const char* name2 = nullptr, const char* name3 = nullptr)
{
    return { { common[0], name1, name2, name3 }, &common };
}

constexpr CommandNames Inherit(const CommandNames& common, const CommandNames& names)
{
    return { { names[0], names[1], names[2], names[3] }, &common, true };
}

struct SpiCmdData
{
    // The raw 8-bit command/instruction code.
    uint8_t mCode;

    // The mode(s) supported by the instruction (SPI/DPI/QPI)
    // Determines the number of lanes used during the command/instruction phase.
    uint8_t mMode;

    // Indicates what kind of entity is being acted on (data/register/control/other)
    CmdKind mCmdKind;

    // Indicates the type of command operation (read/write/erase/other)
    CmdOp mCmdOp;

    // The number of address bits in the command's address phase (0 = no address phase).
    uint8_t mAddressBits;

    // The number of lanes used during the address phase.
    uint8_t mAddrMode;

    // The number of lanes used during the data phase.
    uint8_t mDataMode;

    // Indicates the mode to transition to at the conclusion of the current command/instruction.
    // Primarily used to switch in and out of DPI and QPI modes.
    uint8_t mNewMode;

    // Default dummy-phase length in bytes or clock cycles, as selected below.
    // The command set may override this count based on the command and device state;
    // the simulator uses this metadata count.
    uint8_t mDummyCount;

    // Select no dummy phase, clock cycles, or bytes (8 bits each) at the current
    // bus width. A zero count can still have a selected unit.
    DummyMode mDummyMode;

    // The command has an 8-bit mode phase that can enable instruction suppression.
    // A matching mode value causes the analyzer to reuse the current command on the next
    // transaction without reading its opcode; any address phase is still read.
    bool mContinuousRead;

    // The names to be displayed in bubble text and decoded protocol output.
    CommandNames mNames;

    // Provides data structures for decoding the bits in register data.
    const RegisterData* mRegList[4];

    // For mContinuousRead, the mode byte enables suppression when
    // (mode & mask) == value. A zero mask uses the default mask/value 0x30/0x20.
    uint8_t mContinuousReadModeMask;
    uint8_t mContinuousReadModeValue;

    // The command has an 8-bit mode phase, but the analyzer clears rather than
    // enables instruction suppression. This is independent of address presence.
    // If both flags are set, this flag takes precedence in the analyzer.
    // Either flag causes the mode byte to be read after any address and before
    // the dummy phase, using the current address-phase bus width.
    bool mModeByteOnly;

    // Transfer phases sampled on both SCK edges. Instructions remain STR
    // unless the command-set documentation explicitly says otherwise.
    uint8_t mDtrPhaseMask = 0;

    uint8_t GetCode() const
    {
        return mCode;
    }

    bool IsSingle() const
    {
        return (mMode & CM_1) != 0;
    }

    bool IsDual() const
    {
        return (mMode & CM_2) != 0;
    }

    bool IsQuad() const
    {
        return (mMode & CM_4) != 0;
    }

    bool IsValidForMode(BusMode mode) const
    {
        return (mMode & static_cast<uint8_t>(mode)) != 0;
    }

    bool HasBytePayload() const
    {
        return (mCmdKind == KIND_DATA || mCmdKind == KIND_OTHER) &&
               (mCmdOp == OP_READ || mCmdOp == OP_WRITE);
    }

    bool HasRegisterPayload() const
    {
        return mCmdKind == KIND_REG && (mCmdOp == OP_READ || mCmdOp == OP_WRITE);
    }

    bool IsTabularData() const
    {
        return mCmdKind == KIND_DATA && (mCmdOp == OP_READ || mCmdOp == OP_WRITE);
    }

    size_t NameCount(bool useCommon = false) const
    {
        const CommandNames& names = mNames.Select(useCommon);
        size_t count = 0;
        while (count < 4 && names[count] != nullptr)
        {
            ++count;
        }
        return count;
    }

    bool NamesEmpty(bool useCommon = false) const
    {
        return mNames.Select(useCommon)[0] == nullptr;
    }

    const char* LastName(bool useCommon = false) const
    {
        const size_t count = NameCount(useCommon);
        return count ? mNames.Select(useCommon)[count - 1] : nullptr;
    }

    const RegisterData* GetRegister(size_t ix) const
    {
        const size_t count = RegisterCount();
        return count ? mRegList[ix % count] : nullptr;
    }

    size_t RegisterCount() const
    {
        size_t count = 0;
        while (count < 4 && mRegList[count] != nullptr)
        {
            ++count;
        }
        return count;
    }
};

// Per-capture state used to resolve configurable dummy phases.
struct DummyPhaseState
{
    static constexpr uint8_t kDefaultDummyCount = 0xFF;

    uint8_t mDummyControl = 0;
    uint8_t mReadParameters = 0;
    uint8_t mDummyCount = kDefaultDummyCount;
    uint8_t mNvcrDummyCount = kDefaultDummyCount;
    bool mDtrEnabled = false;
    bool mNvcrDtrEnabled = false;
};

// Optional command-set-specific dummy timing and state handlers.
struct DummyPhaseHandlers
{
    uint8_t (*mGetCount)(const SpiCmdData& cmd, BusMode currentMode, BusMode defaultMode, const DummyPhaseState& state);
    void (*mObserveRegister)(const SpiCmdData& cmd, uint64_t offset, uint8_t value, DummyPhaseState& state);
    void (*mResetState)(DummyPhaseState& state);
};

struct CmdSet
{
    // Shall be unique, generally expected to be the JEDEC assigned ID for the manufacturer.
    // If the supported IC advertizes a different ID, mSubId can be used to avoid collisions.
    int mId;

    // Some vendor chips share the same ID due to acquisitions.
    // May be set to the actual IC's ID, while mId should be the generally accepted JEDEC ID for a manufacturer.
    int mSubId;

    // The name of the command-set. Generally following the form of "<2_CHAR_MFR_PREFIX>25 (<MFR_NAME>)"
    // Some names may only have a 3-character prefix.
    // Some devices may not be part of the 25-series interface.
    const char* mName;

    // The command set supported by the series.
    const SpiCmdData* mCmds;

    // The number of commands supported in mCmds.
    uint16_t mCmdCount;

    // Missing handlers use the command's count or leave state unchanged.
    const DummyPhaseHandlers* mDummyPhaseHandlers = nullptr;

    int GetId() const
    {
        return mId;
    }

    const char* GetName() const
    {
        return mName;
    }

    /**
     * @brief Gets a command that matches the current mode (SPI, DPI, QPI).
     *
     * @param mode The current mode.
     * @param code The command/instruction code.
     * @return const SpiCmdData* - Pointer to a matching command/instruction;
     *         otherwise, returns nullptr.
     */
    const SpiCmdData* GetCommand(BusMode mode, uint8_t code) const;

    /**
     * @brief Resolves the dummy count in the command's declared units.
     *
     * If no count handler is configured, the command's metadata count is returned.
     *
     * @param cmd Command being decoded.
     * @param currentMode Bus width during the dummy phase.
     * @param defaultMode Current protocol mode before command-specific lane changes.
     * @param state Configuration observed in this capture.
     * @return The effective byte or cycle count.
     */
    uint8_t GetDummyCount(const SpiCmdData& cmd,
                          BusMode currentMode,
                          BusMode defaultMode,
                          const DummyPhaseState& state) const;

    /**
     * @brief Tracks a decoded register byte that may affect dummy timing.
     *        Adapts state logic accordingly.
     *
     * Does nothing if no register handler is configured.
     *
     * @param cmd Register read or write command.
     * @param offset Zero-based byte offset within the command payload.
     * @param value Decoded register byte.
     * @param state Per-capture dummy state to update.
     */
    void WatchDummyRegister(const SpiCmdData& cmd,
                            uint64_t offset,
                            uint8_t value,
                            DummyPhaseState& state) const;

    /**
     * @brief Applies the dummy-timing effects of a valid device reset.
     *
     * Does nothing if no reset handler is configured.
     *
     * @param state Per-capture dummy state to update.
     */
    void ResetDummyState(DummyPhaseState& state) const;

    /**
     * @brief Generates an updated list of commands that are valid for the current
     *        mode of operation.
     * 
     * @param mode The current mode.
     * @param cmds The reference to the command list to be populated. This will be
     *             sorted (if not already) with unique entries.
     */
    void GetValidCommands(BusMode mode, std::vector<uint8_t>& cmds) const;

    /**
     * @brief Adds commands that support continuous read to the provided list.
     *
     * Commands are added only if the list does not already contain that opcode.
     *
     * @param cmds The list to append commands to; existing entries are preserved.
     */
    void GetContinuousReadCommands(std::vector<const SpiCmdData*>& cmds) const;
};

/**
 * @brief Lookup a JEDEC manufacturer ID and returns an associated display name.
 * @note This is a limited implementation. A complete implementation
 *       requires quite a bit more logic to handle due to continuation code.
 *       Also many codes have changed manufacturer over time. The lookup table
 *       here has taken some consideration in representing current and legacy
 *       manufacturers, it is possible the names do not fully represent all
 *       manufacturers.
 *
 * @param manufacturer_id The ID to lookup.
 * @return const char* - The string representing the manufacturer ID.
 */
const char* GetJedecManufacturerName(uint8_t manufacturer_id);

class SpiFlash
{
    const CmdSet* mActiveCmdSet;
    const SpiCmdData* mCurrentCmd;
    BusMode mCurBusMode;
    BusMode mDefBusMode;
    SpiMode mSpiMode;
    uint32_t mAddressBits;
    bool mDataIn;
    std::vector<const CmdSet*> mCmdSetPtrs;

public:
    /**
     * @brief Initializes current and default bus modes to SPI-mode and selects the common command set.
     */
    SpiFlash();

    /**
     * @brief Sets the default bus mode.
     *
     * @param mode The bus mode to use as the default.
     */
    void SetDefaultBusMode(BusMode mode)
    {
        mDefBusMode = mode;
    }

    /**
     * @brief Sets the current bus mode unless the supplied mode is UNDEFINED.
     *
     * @param mode The bus mode to set.
     */
    void SetCurrentBusMode(BusMode mode)
    {
        if (mode)
        {
            mCurBusMode = mode;
        }
    }

    /**
     * @brief Gets the current bus mode.
     *
     * @return The current bus mode.
     */
    BusMode GetCurrentBusMode() const
    {
        return mCurBusMode;
    }

    /**
     * @brief Gets the default bus mode.
     *
     * @return The default bus mode.
     */
    BusMode GetDefaultBusMode() const
    {
        return mDefBusMode;
    }

    /**
     * @brief Gets the current command.
     *
     * @return The current command, or nullptr if none is set.
     */
    const SpiCmdData* GetCurrentCommand() const
    {
        return mCurrentCmd;
    }

    /**
     * @brief Sets the current command.
     *
     * @param cmd The command to set, or nullptr to clear the current command.
     */
    void SetCurrentCommand(const SpiCmdData* cmd)
    {
        mCurrentCmd = cmd;
    }

    /**
     * @brief Gets a command from the active command set that is valid for the specified mode.
     *
     * @param mode The bus mode in which the command must be valid.
     * @param code The command/instruction code.
     * @return The matching command, or nullptr if none is available.
     */
    const SpiCmdData* GetCommand(BusMode mode, uint8_t code) const;

    /**
     * @brief Gets a command set by its ID.
     *
     * @param id The command-set ID.
     * @return The matching command set, or nullptr if the ID is unknown.
     */
    const CmdSet* GetCommandSet(int id) const;

    /**
     * @brief Selects the active command set by ID.
     *
     * If the ID is unknown, no command set is selected.
     *
     * @param id The command-set ID.
     */
    void SelectCmdSet(int id);

    /**
     * @brief Replaces the list with opcodes valid for the current bus mode and command set.
     *
     * @param cmds The list to clear and populate with valid opcodes.
     */
    void GetValidCommands(std::vector<uint8_t>& cmds) const;

    /**
     * @brief Gets the list of available command sets.
     *
     * @return A read-only reference to the command-set list.
     */
    const std::vector<const CmdSet*>& getCommandSets() const
    {
        return mCmdSetPtrs;
    }
};

extern SpiFlash spiFlash;

#endif // SPI_FLASH_H
