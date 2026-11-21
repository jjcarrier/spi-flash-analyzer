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

#include <iterator>
#include <cstdio>

#include "SpiFlashSimulationDataGenerator.h"
#include "SpiFlashAnalyzerSettings.h"

#include <AnalyzerHelpers.h>

#include "SpiFlash.h"

namespace
{
constexpr int kSetBurstWithWrapPayloadBytes = 1;
constexpr U32 kDataAddress = 0x000100;
constexpr char kDataPayload[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit.";

bool IsDataTransfer(const SpiCmdData& cmd)
{
    if (cmd.mCmdKind != KIND_DATA)
    {
        return false;
    }

    switch (cmd.mCmdOp)
    {
    case OP_READ:
        switch (cmd.GetCode())
        {
        case SPI_FLASH_CMD_READ_DATA:
        case SPI_FLASH_CMD_FAST_READ:
        case SPI_FLASH_CMD_BURST_READ_WRAP:
        case SPI_FLASH_CMD_DTR_FAST_READ:
        case SPI_FLASH_CMD_DTR_BURST_READ_WRAP:
        case SPI_FLASH_CMD_READ_DUAL_OUT:
        case SPI_FLASH_CMD_DTR_READ_DUAL_OUT:
        case SPI_FLASH_CMD_READ_QUAD_OUT:
        case SPI_FLASH_CMD_DTR_READ_QUAD_OUT:
        case SPI_FLASH_CMD_READ_DUAL_IO:
        case SPI_FLASH_CMD_DTR_READ_DUAL_IO:
        case SPI_FLASH_CMD_READ_WORD_QUAD_IO:
        case SPI_FLASH_CMD_READ_QUAD_IO:
        case SPI_FLASH_CMD_DTR_READ_QUAD_IO:
            return true;
        default:
            return false;
        }
    case OP_WRITE:
        switch (cmd.GetCode())
        {
        case SPI_FLASH_CMD_PAGE_PROGRAM:
        case SPI_FLASH_CMD_QUAD_INPUT_PAGE_PROGRAM:
        case SPI_FLASH_CMD_QUAD_IO_PAGE_PROGRAM_33:
        case SPI_FLASH_CMD_QUAD_IO_PAGE_PROGRAM_38:
        case SPI_FLASH_CMD_DUAL_INPUT_PAGE_PROGRAM:
        case SPI_FLASH_CMD_DUAL_IO_PAGE_PROGRAM:
        case SPI_FLASH_CMD_PAGE_PROGRAM_F2:
            return true;
        default:
            return false;
        }
    default:
        return false;
    }
}

constexpr uint8_t kInfineonJedecIdPrefix[] = { 0x01 };
constexpr uint8_t kInfineonManufacturerDeviceId[] = { 0x01, 0x17 };
constexpr uint8_t kInfineonDeviceManufacturerId[] = { 0x17, 0x01 };
constexpr uint8_t kInfineonElectronicSignature[] = { 0x17 };
const SpiFlashSimulationResponse kInfineonSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0x01, 0x00, kInfineonManufacturerDeviceId, static_cast<uint8_t>(std::size(kInfineonManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0x01, 0x01, kInfineonDeviceManufacturerId, static_cast<uint8_t>(std::size(kInfineonDeviceManufacturerId)) },
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0x00, 0x00, kInfineonJedecIdPrefix, static_cast<uint8_t>(std::size(kInfineonJedecIdPrefix)) },
    { SPI_FLASH_CMD_READ_ELECTRONIC_ID, 0x00, 0x00, kInfineonElectronicSignature, static_cast<uint8_t>(std::size(kInfineonElectronicSignature)) },
};

constexpr uint8_t kAllianceJedecId[] = { 0x52, 0x42, 0x18 };
constexpr uint8_t kAllianceManufacturerDeviceId[] = { 0x52, 0x17 };
constexpr uint8_t kAllianceDeviceManufacturerId[] = { 0x17, 0x52 };
constexpr uint8_t kAllianceDeviceId[] = { 0x17 };
const SpiFlashSimulationResponse kAllianceSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0x01, 0x00, kAllianceManufacturerDeviceId, static_cast<uint8_t>(std::size(kAllianceManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0x01, 0x01, kAllianceDeviceManufacturerId, static_cast<uint8_t>(std::size(kAllianceDeviceManufacturerId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL, 0xFFFFFF, 0x000000, kAllianceManufacturerDeviceId, static_cast<uint8_t>(std::size(kAllianceManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0x00, 0x00, kAllianceJedecId, static_cast<uint8_t>(std::size(kAllianceJedecId)) },
    { SPI_FLASH_CMD_READ_ELECTRONIC_ID, 0x00, 0x00, kAllianceDeviceId, static_cast<uint8_t>(std::size(kAllianceDeviceId)) },
};

constexpr uint8_t kRenesasJedecId[] = { 0x1F, 0x89, 0x01 };
constexpr uint8_t kRenesasManufacturerDeviceId[] = { 0x1F, 0x17 };
constexpr uint8_t kRenesasDeviceManufacturerId[] = { 0x17, 0x1F };
constexpr uint8_t kRenesasDeviceId[] = { 0x17 };
constexpr uint8_t kRenesasUniqueId[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07 };
const SpiFlashSimulationResponse kRenesasSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_UNIQUE_ID, 0, 0, kRenesasUniqueId, static_cast<uint8_t>(std::size(kRenesasUniqueId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0xFFFFFF, 0, kRenesasManufacturerDeviceId, static_cast<uint8_t>(std::size(kRenesasManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0xFFFFFF, 1, kRenesasDeviceManufacturerId, static_cast<uint8_t>(std::size(kRenesasDeviceManufacturerId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL, 0xFFFFFF, 0, kRenesasManufacturerDeviceId, static_cast<uint8_t>(std::size(kRenesasManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL, 0xFFFFFF, 1, kRenesasDeviceManufacturerId, static_cast<uint8_t>(std::size(kRenesasDeviceManufacturerId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_QUAD, 0xFFFFFF, 0, kRenesasManufacturerDeviceId, static_cast<uint8_t>(std::size(kRenesasManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_QUAD, 0xFFFFFF, 1, kRenesasDeviceManufacturerId, static_cast<uint8_t>(std::size(kRenesasDeviceManufacturerId)) },
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kRenesasJedecId, static_cast<uint8_t>(std::size(kRenesasJedecId)) },
    { SPI_FLASH_CMD_READ_ELECTRONIC_ID, 0, 0, kRenesasDeviceId, static_cast<uint8_t>(std::size(kRenesasDeviceId)) },
};

constexpr uint8_t kWinbondManufacturerDeviceId[] = { 0xEF, 0x17 };
constexpr uint8_t kWinbondJedecId[] = { 0xEF, 0x40, 0x18 };
constexpr uint8_t kWinbondUniqueId[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07 };
const SpiFlashSimulationResponse kWinbondSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_UNIQUE_ID, 0, 0, kWinbondUniqueId, static_cast<uint8_t>(std::size(kWinbondUniqueId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0xFFFFFF, 0x000000, kWinbondManufacturerDeviceId, static_cast<uint8_t>(std::size(kWinbondManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL, 0xFFFFFF, 0x000000, kWinbondManufacturerDeviceId, static_cast<uint8_t>(std::size(kWinbondManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_QUAD, 0xFFFFFF, 0x000000, kWinbondManufacturerDeviceId, static_cast<uint8_t>(std::size(kWinbondManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kWinbondJedecId, static_cast<uint8_t>(std::size(kWinbondJedecId)) },
};

constexpr uint8_t kFujitsu64JedecId[] = { 0x04, 0x7F, 0x03, 0x02 };
constexpr uint8_t kFujitsu4MJedecId[] = { 0x04, 0x7F, 0x49, 0x03 };
const SpiFlashSimulationResponse kFujitsu64Response = {
    SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kFujitsu64JedecId, static_cast<uint8_t>(std::size(kFujitsu64JedecId))
};
const SpiFlashSimulationResponse kFujitsu4MResponse = {
    SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kFujitsu4MJedecId, static_cast<uint8_t>(std::size(kFujitsu4MJedecId))
};
constexpr uint8_t kIssiJedecId[] = { 0x9D, 0x71, 0x18 };
const SpiFlashSimulationResponse kIssiSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kIssiJedecId, static_cast<uint8_t>(std::size(kIssiJedecId)) },
};
constexpr uint8_t kMicronJedecId[] = { 0x20, 0xBA, 0x18 };
const SpiFlashSimulationResponse kMicronSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kMicronJedecId, static_cast<uint8_t>(std::size(kMicronJedecId)) },
};
constexpr uint8_t kSyntheticJedecId[] = { 0x7F, 0x00, 0x00 };
const SpiFlashSimulationResponse kSyntheticSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kSyntheticJedecId, static_cast<uint8_t>(std::size(kSyntheticJedecId)) },
};
constexpr uint8_t kGigaDeviceJedecId[] = { 0xC8, 0x40, 0x18 };
constexpr uint8_t kGigaDeviceManufacturerDeviceId[] = { 0xC8, 0x17 };
constexpr uint8_t kGigaDeviceDeviceId[] = { 0x17 };
constexpr uint8_t kGigaDeviceUniqueId[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                                            0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F };
const SpiFlashSimulationResponse kGigaDeviceSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_UNIQUE_ID, 0xFFFFFF, 0, kGigaDeviceUniqueId, static_cast<uint8_t>(std::size(kGigaDeviceUniqueId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0xFFFFFF, 0, kGigaDeviceManufacturerDeviceId, static_cast<uint8_t>(std::size(kGigaDeviceManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kGigaDeviceJedecId, static_cast<uint8_t>(std::size(kGigaDeviceJedecId)) },
    { SPI_FLASH_CMD_READ_ELECTRONIC_ID, 0, 0, kGigaDeviceDeviceId, static_cast<uint8_t>(std::size(kGigaDeviceDeviceId)) },
};

constexpr uint8_t kMacronixJedecId[] = { 0xC2, 0x20, 0x18 };
const SpiFlashSimulationResponse kMacronixSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0x00, 0x00, kMacronixJedecId, static_cast<uint8_t>(std::size(kMacronixJedecId)) },
    { SPI_FLASH_CMD_READ_QPI_ID, 0x00, 0x00, kMacronixJedecId, static_cast<uint8_t>(std::size(kMacronixJedecId)) },
};

constexpr uint8_t kMicrochipJedecId[] = { 0x20, 0x40, 0x18 };
constexpr uint8_t kMicrochipManufacturerDeviceId[] = { 0x20, 0x17 };
constexpr uint8_t kMicrochipDeviceId[] = { 0x17 };
const SpiFlashSimulationResponse kMicrochipSimulationResponses[] = {
    { SPI_FLASH_CMD_READ_JEDEC_ID, 0, 0, kMicrochipJedecId, static_cast<uint8_t>(std::size(kMicrochipJedecId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID, 0xFFFFFF, 0, kMicrochipManufacturerDeviceId, static_cast<uint8_t>(std::size(kMicrochipManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL, 0xFFFFFF, 0xFFFFFF, kMicrochipManufacturerDeviceId, static_cast<uint8_t>(std::size(kMicrochipManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_QUAD, 0xFFFFFF, 0, kMicrochipManufacturerDeviceId, static_cast<uint8_t>(std::size(kMicrochipManufacturerDeviceId)) },
    { SPI_FLASH_CMD_READ_ELECTRONIC_ID, 0, 0, kMicrochipDeviceId, static_cast<uint8_t>(std::size(kMicrochipDeviceId)) },
};

struct VendorSimulationData
{
    uint8_t mManufacturerId;
    const SpiFlashSimulationResponse* mResponses;
    size_t mResponseCount;

    const SpiFlashSimulationResponse* FindResponse(uint8_t code, U32& address) const
    {
        const SpiFlashSimulationResponse* fallback = nullptr;
        for (size_t i = 0; i < mResponseCount; ++i)
        {
            const SpiFlashSimulationResponse& response = mResponses[i];
            if (response.mCode != code)
            {
                continue;
            }

            if ((address & response.mAddressMask) == response.mAddressValue)
            {
                return &response;
            }

            if (!fallback)
            {
                fallback = &response;
            }
        }

        if (fallback)
        {
            // Keep the emitted address consistent with the configured response.
            address = (address & ~fallback->mAddressMask) | fallback->mAddressValue;
        }

        return fallback;
    }
};

const VendorSimulationData kVendorSimulationData[] = {
    { SPI_FLASH_CMDSET_INFINEON,   kInfineonSimulationResponses,   std::size(kInfineonSimulationResponses)   },
    { SPI_FLASH_CMDSET_ALLIANCE,   kAllianceSimulationResponses,   std::size(kAllianceSimulationResponses)   },
    { SPI_FLASH_CMDSET_RENESAS,    kRenesasSimulationResponses,    std::size(kRenesasSimulationResponses)    },
    { SPI_FLASH_CMDSET_WINBOND,    kWinbondSimulationResponses,    std::size(kWinbondSimulationResponses)    },
    { SPI_FLASH_CMDSET_GIGADEVICE, kGigaDeviceSimulationResponses, std::size(kGigaDeviceSimulationResponses) },
    { SPI_FLASH_CMDSET_MACRONIX,   kMacronixSimulationResponses,   std::size(kMacronixSimulationResponses)   },
    { SPI_FLASH_CMDSET_MICROCHIP,  kMicrochipSimulationResponses,  std::size(kMicrochipSimulationResponses)  },
    { SPI_FLASH_CMDSET_ISSI,       kIssiSimulationResponses,       std::size(kIssiSimulationResponses)       },
    { SPI_FLASH_CMDSET_MICRON,     kMicronSimulationResponses,     std::size(kMicronSimulationResponses)     },
    { SPI_FLASH_CMDSET_COMMON,     kSyntheticSimulationResponses,  std::size(kSyntheticSimulationResponses)  },
};

BusMode NormalizeBusMode(int mode)
{
    switch (mode)
    {
    case SINGLE:
        return SINGLE;
    case DUAL:
        return DUAL;
    case QUAD:
        return QUAD;
    default:
        return SINGLE;
    }
}

const SpiCmdData* FindModeTransition(const CmdSet& set, BusMode from, BusMode to)
{
    for (uint16_t i = 0; i < set.mCmdCount; ++i)
    {
        const SpiCmdData& cmd = set.mCmds[i];
        if ((cmd.mNewMode == to) &&
            (cmd.mCmdKind == KIND_CTRL) &&
            (cmd.mCmdOp == OP_OTHER) &&
            !cmd.mAddressBits &&
            (set.GetCommand(from, cmd.GetCode()) == &cmd))
        {
            return &cmd;
        }
    }
    return nullptr;
}

const SpiCmdData* FindArrayRead(const CmdSet& set, BusMode mode, U8 code, bool dtr)
{
    const SpiCmdData* cmd = set.GetCommand(mode, code);
    if (!cmd || cmd->mCmdKind != KIND_DATA || cmd->mCmdOp != OP_READ ||
        !cmd->mAddressBits || cmd->mNewMode ||
        bool(cmd->mDtrPhaseMask & DTR_PHASE_DATA) != dtr)
    {
        return nullptr;
    }
    const BusMode address = cmd->mAddrMode ? NormalizeBusMode(cmd->mAddrMode) : mode;
    const BusMode data = cmd->mDataMode ? NormalizeBusMode(cmd->mDataMode) : address;
    const BusMode expectedAddress =
        ((code == SPI_FLASH_CMD_READ_DUAL_IO) || (code == SPI_FLASH_CMD_DTR_READ_DUAL_IO)) ? DUAL :
        ((code == SPI_FLASH_CMD_READ_QUAD_IO) || (code == SPI_FLASH_CMD_DTR_READ_QUAD_IO)) ? QUAD : mode;
    const BusMode expectedData =
        ((code == SPI_FLASH_CMD_READ_DUAL_OUT) || (code == SPI_FLASH_CMD_READ_DUAL_IO) ||
        (code == SPI_FLASH_CMD_DTR_READ_DUAL_IO)) ? DUAL :
        ((code == SPI_FLASH_CMD_READ_QUAD_OUT) || (code == SPI_FLASH_CMD_READ_QUAD_IO) ||
        (code == SPI_FLASH_CMD_DTR_READ_QUAD_IO)) ? QUAD : mode;
    return ((address == expectedAddress) && (data == expectedData)) ? cmd : nullptr;
}

enum SpiFlashSimulationStates
{
    CLOCK_LOW        = 0,
    MOSI_LOW         = 0,
    MISO_LOW         = 0,
    D2_LOW           = 0,
    D3_LOW           = 0,
    CLOCK_HIGH       = 2,
    MOSI_HIGH        = 4,
    MISO_HIGH        = 8,
    D2_HIGH          = 16,
    D3_HIGH          = 32,
    QUARTER_CLOCK    = 64,
    HALF_CLOCK_DELAY = 128
};

enum SpiChipSelectStates
{
    CS_LOW  = 0,
    CS_HIGH = 1
};
} // namespace

void SpiFlashSimulationDataGenerator::SetSpiMode(SpiMode mode)
{
    mSpiMode = mode;
}

uint8_t SpiFlashSimulationDataGenerator::IdleClockState() const
{
    return (mSpiMode == SPI_MODE0) ? CLOCK_LOW : CLOCK_HIGH;
}

uint8_t SpiFlashSimulationDataGenerator::Delay(uint8_t halfClocks)
{
    return halfClocks + HALF_CLOCK_DELAY;
}

const SpiFlashSimulationResponse* SpiFlashSimulationDataGenerator::GetSimulationResponse(uint8_t code,
                                                                                         U32& address) const
{
    if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_FUJITSU) && (code == SPI_FLASH_CMD_READ_JEDEC_ID))
    {
        return (mSettings->mAddressLength == SPI_FLASH_ADDR_BITS_16) ? &kFujitsu64Response : &kFujitsu4MResponse;
    }
    for (const VendorSimulationData& vendor : kVendorSimulationData)
    {
        if (vendor.mManufacturerId == mSettings->mManufacturer)
        {
            return vendor.FindResponse(code, address);
        }
    }

    return nullptr;
}

SpiFlashSimulationDataGenerator::SpiFlashSimulationDataGenerator()
    : mChipSelectSimulationData(nullptr)
    , mClockSimulationData(nullptr)
    , mMosiSimulationData(nullptr)
    , mMisoSimulationData(nullptr)
    , mD2SimulationData(nullptr)
    , mD3SimulationData(nullptr)
    , mSettings(nullptr)
    , mSimulationSampleRateHz(0)
    , mPendingBitsIx(0)
    , mRandomState(1)
    , mSequenceIndex(0)
    , mStartupComplete(false)
    , mSimulationReady(false)
    , mSpiMode(SPI_MODE0)
    , mResetEnabled(false)

{
}

SpiFlashSimulationDataGenerator::~SpiFlashSimulationDataGenerator()
{
}

void SpiFlashSimulationDataGenerator::Initialize(U32 simulation_sample_rate, SpiFlashAnalyzerSettings *settings)
{
    double target_frequency = simulation_sample_rate / 10;
    mSimulationSampleRateHz = simulation_sample_rate;
    mSettings               = settings;
    mResetEnabled  = false;
    mDummyState = DummyPhaseState{};
    mMicronEvcr = 0xFF;
    mMicronNvcr = 0xFFFF;
    mRandomState = 1;
    mPendingBits.clear();
    mPendingBitsIx = 0;
    const BusMode initialBusMode = NormalizeBusMode(settings ? settings->mBusMode : SINGLE);
    mStartupSequence.clear();
    mLoopSequence.clear();
    mSequenceIndex = 0;
    mStartupComplete = false;
    mSimulationReady = false;
    if (target_frequency > 104000000)
    {
        target_frequency = 104000000;
    }
    if (settings && (settings->mManufacturer == SPI_FLASH_CMDSET_MACRONIX) && (target_frequency > 84000000))
    {
        target_frequency = 84000000;
    }
    if (settings && ((settings->mManufacturer == SPI_FLASH_CMDSET_MICROCHIP) ||
                     (settings->mManufacturer == SPI_FLASH_CMDSET_GIGADEVICE)) && (target_frequency > 80000000))
    {
        target_frequency = 80000000;
    }
    mClockGenerator.Init(target_frequency, simulation_sample_rate);
    SetSpiMode(mSettings->mSpiMode == SPI_MODE3 ? SPI_MODE3 : SPI_MODE0);
    mFlash.SelectCmdSet(mFlash.GetCommandSet(mSettings->mManufacturer) ? mSettings->mManufacturer : SPI_FLASH_CMDSET_COMMON);
    mFlash.SetCurrentCommand(nullptr);
    mFlash.SetCurrentBusMode(initialBusMode);
    mFlash.SetDefaultBusMode(initialBusMode);

    const CmdSet* set = mFlash.GetCommandSet(mSettings->mManufacturer);
    if (!set)
    {
        set = mFlash.GetCommandSet(SPI_FLASH_CMDSET_COMMON);
    }
    const CmdSet* continuousSet = mFlash.GetCommandSet(U8(settings->mContinuousRead >> 8));
    const SpiCmdData* continuous = continuousSet
        ? continuousSet->GetCommand(initialBusMode, U8(settings->mContinuousRead)) : nullptr;
    if (continuous && settings->mContinuousRead)
    {
        mStartupSequence.push_back({ continuous, true });
        if (continuous->mDataMode)
        {
            mFlash.SetCurrentBusMode(NormalizeBusMode(continuous->mDataMode));
        }
    }
    if (initialBusMode != SINGLE)
    {
        const SpiCmdData* exit = FindModeTransition(*set, initialBusMode, SINGLE);
        if (!exit)
        {
            std::fprintf(stderr, "SPI flash simulation error: selected starting mode has no modeled exit to SPI.\n");
            return;
        }
        mStartupSequence.push_back({ exit });
    }
    const U8 oneShot[] = { SPI_FLASH_CMD_READ_JEDEC_ID };
    for (U8 code : oneShot)
    {
        const SpiCmdData* cmd = set->GetCommand(SINGLE, code);
        if (!cmd || (cmd->mCmdOp != OP_READ) || cmd->mAddressBits)
        {
            std::fprintf(stderr, "SPI flash simulation error: selected command set has no SPI JEDEC ID read.\n");
            return;
        }
        mStartupSequence.push_back({ cmd });
    }
    const U8 reads[] = {
        SPI_FLASH_CMD_READ_DATA, SPI_FLASH_CMD_READ_DUAL_OUT, SPI_FLASH_CMD_READ_DUAL_IO,
        SPI_FLASH_CMD_DTR_READ_DUAL_IO, SPI_FLASH_CMD_READ_QUAD_OUT, SPI_FLASH_CMD_READ_QUAD_IO,
        SPI_FLASH_CMD_DTR_READ_QUAD_IO
    };
    for (U8 code : reads)
    {
        const bool dtr = code == SPI_FLASH_CMD_DTR_READ_DUAL_IO || code == SPI_FLASH_CMD_DTR_READ_QUAD_IO;
        if (const SpiCmdData* cmd = FindArrayRead(*set, SINGLE, code, dtr))
        {
            mLoopSequence.push_back({ cmd });
        }
    }
    for (BusMode mode : { DUAL, QUAD })
    {
        const SpiCmdData* enter = FindModeTransition(*set, SINGLE, mode);
        const SpiCmdData* exit = FindModeTransition(*set, mode, SINGLE);
        if (!enter || !exit)
        {
            continue;
        }
        std::vector<SequenceStep> modeReads;
        const SpiCmdData* normalRead = FindArrayRead(*set, mode, SPI_FLASH_CMD_READ_DATA, false);
        if (!normalRead)
        {
            normalRead = FindArrayRead(*set, mode, SPI_FLASH_CMD_FAST_READ, false);
        }
        if (normalRead)
        {
            modeReads.push_back({ normalRead });
        }
        const U8 modeCodes[] = {
            U8((mode == DUAL) ? SPI_FLASH_CMD_READ_DUAL_OUT : SPI_FLASH_CMD_READ_QUAD_OUT),
            U8((mode == DUAL) ? SPI_FLASH_CMD_READ_DUAL_IO : SPI_FLASH_CMD_READ_QUAD_IO),
            U8((mode == DUAL) ? SPI_FLASH_CMD_DTR_READ_DUAL_IO : SPI_FLASH_CMD_DTR_READ_QUAD_IO)
        };
        for (U8 code : modeCodes)
        {
            const bool dtr = code == SPI_FLASH_CMD_DTR_READ_DUAL_IO || (code == SPI_FLASH_CMD_DTR_READ_QUAD_IO);
            const SpiCmdData* cmd = FindArrayRead(*set, mode, code, dtr);
            if (cmd)
            {
                modeReads.push_back({ cmd });
            }
        }
        if (!modeReads.empty())
        {
            mLoopSequence.push_back({ enter });
            mLoopSequence.insert(mLoopSequence.end(), modeReads.begin(), modeReads.end());
            mLoopSequence.push_back({ exit });
        }
    }
    if (mLoopSequence.empty())
    {
        std::fprintf(stderr, "SPI flash simulation error: selected command set has no supported SPI array reads.\n");
        return;
    }
    mSimulationReady = true;

    if (settings->mChipSelect.mChannelIndex < 1000)
    {
        mChipSelectSimulationData = mSimulationChannels.Add(settings->mChipSelect, mSimulationSampleRateHz, BIT_HIGH);
    }
    else
    {
        mChipSelectSimulationData = nullptr;
    }

    mClockSimulationData = mSimulationChannels.Add(settings->mClock,
                                                   mSimulationSampleRateHz,
                                                   (settings->mSpiMode == 3) ? BIT_HIGH : BIT_LOW);
    mMosiSimulationData  = mSimulationChannels.Add(settings->mMosi, mSimulationSampleRateHz, BIT_HIGH);

    if (settings->mMiso.mChannelIndex < 1000)
    {
        mMisoSimulationData = mSimulationChannels.Add(settings->mMiso, mSimulationSampleRateHz, BIT_HIGH);
    }
    else
    {
        mMisoSimulationData = nullptr;
    }

    if (settings->mD2.mChannelIndex < 1000)
    {
        mD2SimulationData = mSimulationChannels.Add(settings->mD2, mSimulationSampleRateHz, BIT_HIGH);
    }
    else
    {
        mD2SimulationData = nullptr;
    }

    if (settings->mD3.mChannelIndex < 1000)
    {
        mD3SimulationData = mSimulationChannels.Add(settings->mD3, mSimulationSampleRateHz, BIT_HIGH);
    }
    else
    {
        mD3SimulationData = nullptr;
    }

    mSimulationChannels.AdvanceAll(mClockGenerator.AdvanceByHalfPeriod(100));
}

uint32_t SpiFlashSimulationDataGenerator::NextRandom()
{
    mRandomState ^= mRandomState << 13;
    mRandomState ^= mRandomState >> 17;
    mRandomState ^= mRandomState << 5;
    return mRandomState;
}

U32 SpiFlashSimulationDataGenerator::GenerateSimulationData(U64 largest_sample_requested,
                                                            U32 sample_rate,
                                                            SimulationChannelDescriptor **simulation_channel)
{
    if (!mSimulationReady)
    {
        *simulation_channel = nullptr;
        return 0;
    }
    U64 adjusted_largest_sample_requested =
      AnalyzerHelpers::AdjustSimulationTargetSample(largest_sample_requested, sample_rate, mSimulationSampleRateHz);

    while (mClockSimulationData->GetCurrentSampleNumber() < adjusted_largest_sample_requested)
    {
        GenerateNext();
    }

    *simulation_channel = mSimulationChannels.GetArray();
    return mSimulationChannels.GetCount();
}

void SpiFlashSimulationDataGenerator::GenerateNext()
{
    U8 b;
    U8 idleClk = IdleClockState();

    if (mPendingBitsIx >= mPendingBits.size())
    {
        mSimulationChannels.AdvanceAll(mClockGenerator.AdvanceByHalfPeriod(10));

        mPendingBits.clear();
        // Set clock in neutral state before CS is activated
        mPendingBits.push_back(CS_HIGH | idleClk);
        // Activate CS
        mPendingBits.push_back(CS_LOW | idleClk);
        // Add some delay
        mPendingBits.push_back(Delay(1));
        // Generate command bits
        const SpiCmdData* command = GenerateSequenceCommandBits(mFlash, mPendingBits);
        U8 lastLines = 0;
        U8 lastClock = idleClk;
        for (auto it = mPendingBits.rbegin(); it != mPendingBits.rend(); ++it)
        {
            if (!(*it & HALF_CLOCK_DELAY))
            {
                const U8 previous = *it;
                lastLines = previous & (MOSI_HIGH | MISO_HIGH | D2_HIGH | D3_HIGH);
                lastClock = previous & CLOCK_HIGH;
                if (previous & QUARTER_CLOCK)
                {
                    mPendingBits.push_back(previous);
                }
                break;
            }
        }
        if (command && (command->mCmdOp == OP_READ) && (command->mDtrPhaseMask & DTR_PHASE_DATA))
        {
            // Avoid an extra DTR output transfer on the return to idle.
            mPendingBits.push_back(CS_HIGH | lastClock | lastLines);
        }
        else
        {
            mPendingBits.push_back(CS_LOW | idleClk | lastLines);
        }
        mPendingBits.push_back(CS_HIGH | idleClk | lastLines);
        mPendingBitsIx = 0;
    }

    // Get next bits or delay
    b = mPendingBits[mPendingBitsIx++];
    if (b & HALF_CLOCK_DELAY)
    {
        mSimulationChannels.AdvanceAll(mClockGenerator.AdvanceByHalfPeriod(b & 0x7F));
    }
    else
    {
        // DTR events advance by a quarter period; other events use a half period.
        SetBit(mChipSelectSimulationData, b & CS_HIGH);
        SetBit(mClockSimulationData, b & CLOCK_HIGH);
        SetBit(mMosiSimulationData, b & MOSI_HIGH);
        SetBit(mMisoSimulationData, b & MISO_HIGH);
        SetBit(mD2SimulationData, b & D2_HIGH);
        SetBit(mD3SimulationData, b & D3_HIGH);
        mSimulationChannels.AdvanceAll(mClockGenerator.AdvanceByHalfPeriod((b & QUARTER_CLOCK) ? 0.5 : 1.0));
    }
}

void SpiFlashSimulationDataGenerator::GenerateDoubleTransfer(U8 lines, std::vector<U8>& bits, bool edgeDriven)
{
    U8 previous = IdleClockState();
    for (auto it = bits.rbegin(); it != bits.rend(); ++it)
    {
        if (!(*it & HALF_CLOCK_DELAY))
        {
            previous = *it;
            break;
        }
    }

    if (!(previous & QUARTER_CLOCK) && (previous & CLOCK_HIGH))
    {
        previous = U8((previous & ~CLOCK_HIGH) | QUARTER_CLOCK);
        bits.push_back(previous);
    }

    const U8 clock = previous & CLOCK_HIGH;
    const U8 oldLines = previous & (MOSI_HIGH | MISO_HIGH | D2_HIGH | D3_HIGH);
    bits.push_back(U8(QUARTER_CLOCK | clock | (edgeDriven ? oldLines : lines)));
    bits.push_back(U8(QUARTER_CLOCK | (clock ^ CLOCK_HIGH) | lines));
}

void SpiFlashSimulationDataGenerator::GenerateByte(U8 b, std::vector<U8> &bits, BusMode busMode, bool dataIn,
                                                    bool dtr, bool edgeDriven)
{
    busMode = NormalizeBusMode(busMode);

    // Bits for all the lines at once 0 - CS, 1 - CLK, 2-5 data bits
    U8 lines = 0;
    // Mask for extracting bits x    1b    2b  x    4b
    static const U8 mask[5] = { SPI_FLASH_MASK_NONE,
                                SPI_FLASH_MASK_1B,
                                SPI_FLASH_MASK_2B,
                                SPI_FLASH_MASK_NONE,
                                SPI_FLASH_MASK_4B };
    // row 0 for output, row 1 for input
    // CS is on bit 0
    // CLK on bit 1
    // Data line are on bits 2-5 hence shifts
    static const U8 shift[2][5] = {
        { 0, 5, 4, 0, 2 },
        { 0, 4, 4, 0, 2 }
    };

    for (auto i = 0; i < 8;)
    {
        // Extract as many bits as bus mode wants, they will be left aligned
        lines = b & mask[busMode];
        // shift right to bits 2-5 (for quad), 2-3 (for dual), o 2 or 3 for single mode
        lines >>= shift[dataIn][busMode];

        b <<= busMode;
        i += busMode;
        if (dtr)
        {
            GenerateDoubleTransfer(lines, bits, edgeDriven);
        }
        else
        {
            bits.push_back(CS_LOW | lines | CLOCK_LOW);
            bits.push_back(CS_LOW | lines | CLOCK_HIGH);
        }
    }
}

void SpiFlashSimulationDataGenerator::GenerateCommandBits(SpiFlash &flash, const SpiCmdData *cmd, std::vector<U8> &bits)
{
    int n;
    bool dataIn        = false;
    U32 address        = 0;
    BusMode curBusMode = NormalizeBusMode(flash.GetCurrentBusMode());
    BusMode defBusMode = NormalizeBusMode(flash.GetDefaultBusMode());
    const bool simulateAlliance = mSettings->mManufacturer == SPI_FLASH_CMDSET_ALLIANCE;
    const bool simulateAllianceWordRead = simulateAlliance && cmd->GetCode() == SPI_FLASH_CMD_READ_WORD_QUAD_IO;
    const bool simulateMicrochip = mSettings->mManufacturer == SPI_FLASH_CMDSET_MICROCHIP;
    const bool simulateGigaDevice = mSettings->mManufacturer == SPI_FLASH_CMDSET_GIGADEVICE;
    const bool simulateRenesas = mSettings->mManufacturer == SPI_FLASH_CMDSET_RENESAS;
    const bool micronDtr = mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON && mDummyState.mDtrEnabled;
    const uint8_t phases = cmd->mDtrPhaseMask |
        (micronDtr ? DTR_PHASE_ADDRESS | DTR_PHASE_DUMMY | DTR_PHASE_DATA : 0);
    const bool dtrOutput = (phases & DTR_PHASE_DATA) && cmd->mCmdOp == OP_READ;
    const CmdSet* cmdSet = flash.GetCommandSet(mSettings->mManufacturer);
    const bool resetPending = mResetEnabled;
    // Add some delay before CS goes low
    bits.push_back(Delay(SPI_FLASH_DELAY_MIN));

    // generate cmd bits if mActiveCmd is not set
    if (flash.GetCurrentCommand() == nullptr)
    {
        const size_t commandStart = bits.size();
        GenerateByte(cmd->GetCode(), bits, curBusMode, dataIn, (phases & DTR_PHASE_COMMAND) != 0);
        if (simulateMicrochip && cmd->GetCode() == SPI_FLASH_CMD_ENTER_QPI)
        {
            for (size_t i = commandStart; i < bits.size(); ++i)
            {
                bits[i] |= MISO_HIGH | D2_HIGH | D3_HIGH;
            }
        }
    }

    // if bus width changes after command code change current bus mode
    if (cmd->mAddrMode)
    {
        curBusMode = NormalizeBusMode(cmd->mAddrMode);
    }

    const uint8_t code = cmd->GetCode();
    const bool dataTransfer = IsDataTransfer(*cmd);
    const bool addressSelectsDeviceId = code == SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID ||
        code == SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_DUAL ||
        code == SPI_FLASH_CMD_READ_MANUFACTURER_DEVICE_ID_QUAD;
    const SpiFlashSimulationResponse* simulationResponse = nullptr;

    // generate address
    if (cmd->mAddressBits)
    {
        address = dataTransfer ? kDataAddress :
                  addressSelectsDeviceId ? U32(NextRandom() & 1u) : U32(NextRandom());
        if (simulateAllianceWordRead || ((simulateMicrochip || simulateRenesas) &&
                                         (cmd->GetCode() == SPI_FLASH_CMD_READ_WORD_QUAD_IO)))
        {
            address &= ~U32(1);
        }
        if ((simulateMicrochip || simulateRenesas) &&
            ((code == SPI_FLASH_CMD_PROGRAM_SECURITY_REG) || (code == SPI_FLASH_CMD_ERASE_SECURITY_REG) ||
             (code == SPI_FLASH_CMD_READ_SECURITY_REG)))
        {
            address = U32((1 + NextRandom() % 3) << 12) | (address & 0xFF);
        }
        simulationResponse = GetSimulationResponse(code, address);
        U32 addressBits =
            (cmd->mAddressBits != SPI_FLASH_ADDR_ADAPT)
                ? cmd->mAddressBits
                : mSettings->mAddressLength;
        if (addressBits > SPI_FLASH_ADDR_BITS_24)
        {
            GenerateByte(U8(address >> 24), bits, curBusMode, dataIn, (phases & DTR_PHASE_ADDRESS) != 0);
        }
        if (addressBits > SPI_FLASH_ADDR_BITS_16)
        {
            GenerateByte(U8(address >> 16), bits, curBusMode, dataIn, (phases & DTR_PHASE_ADDRESS) != 0);
        }
        if (addressBits > 8)
        {
            GenerateByte(U8(address >> 8), bits, curBusMode, dataIn, (phases & DTR_PHASE_ADDRESS) != 0);
        }
        GenerateByte(U8(address), bits, curBusMode, dataIn, (phases & DTR_PHASE_ADDRESS) != 0);
    }
    else
    {
        simulationResponse = GetSimulationResponse(code, address);
    }

    // for continuous read mode command generate M bits
    if (cmd->mContinuousRead || cmd->mModeByteOnly)
    {
        U8 modeByte = 0xFF;
        if (cmd->mContinuousRead && !cmd->mModeByteOnly)
        {
            const U8 mask = cmd->mContinuousReadModeMask ? cmd->mContinuousReadModeMask : 0x30;
            const U8 value = cmd->mContinuousReadModeMask ? cmd->mContinuousReadModeValue : 0x20;
            if ((modeByte & mask) == value)
            {
                modeByte ^= U8(mask & -int(mask));
            }
        }
        GenerateByte(modeByte, bits, curBusMode, dataIn, (phases & DTR_PHASE_DUMMY) != 0);
    }

    const U8 dummyCount = cmdSet ? cmdSet->GetDummyCount(*cmd, curBusMode, defBusMode, mDummyState)
                                 : cmd->mDummyCount;
    // Add some dummy bytes if needed
    if (cmd->mDummyMode == DUMMY_MODE_BYTES)
    {
        for (auto i = 0; i < dummyCount; ++i)
        {
            GenerateByte(0xFF, bits, curBusMode, dataIn, (phases & DTR_PHASE_DUMMY) != 0);
        }
    }
    // or maybe some dummy cycles
    else if (cmd->mDummyMode == DUMMY_MODE_CYCLES)
    {
        for (auto i = 0; i < dummyCount; ++i)
        {
            const U8 lines = MOSI_HIGH | MISO_HIGH | D2_HIGH | D3_HIGH;
            if (phases & DTR_PHASE_DUMMY)
            {
                GenerateDoubleTransfer(lines, bits, false);
                GenerateDoubleTransfer(lines, bits, false);
            }
            else
            {
                bits.push_back(CS_LOW | lines | CLOCK_LOW);
                bits.push_back(CS_LOW | lines | CLOCK_HIGH);
            }
        }
    }

    // Switch to other bus mode if this is 1-1-2 or 1-1-4 command
    if (cmd->mDataMode)
    {
        curBusMode = NormalizeBusMode(cmd->mDataMode);
    }

    // Generate data for commands that have it
    dataIn = (cmd->mCmdOp == OP_READ);
    switch (cmd->mCmdKind)
    {
    case KIND_REG:
        // For Register read or write just one or to bytes
        n = (int)cmd->RegisterCount();
        break;
    case KIND_DATA:
    case KIND_OTHER:
        // For data read or write generate up to 50 bytes
        if ((cmd->mCmdOp == OP_READ) || (cmd->mCmdOp == OP_WRITE))
        {
            n = SPI_FLASH_DATA_MIN + NextRandom() % SPI_FLASH_DATA_MAX;
        }
        else
        {
            n = 0;
        }
        break;
    default:
        // Commands does not have any additional data
        n = 0;
    }

    if (dataTransfer)
    {
        n = static_cast<int>(std::size(kDataPayload) - 1);
    }
    else if ((cmd->GetCode() == SPI_FLASH_CMD_SET_BURST_WITH_WRAP) &&
             (cmd->mCmdKind == KIND_OTHER) && (cmd->mCmdOp == OP_WRITE))
    {
        n = kSetBurstWithWrapPayloadBytes;
    }
    else if (simulationResponse)
    {
        n = simulationResponse->mDataLength;
    }
    else if (simulateMicrochip && (cmd->GetCode() == SPI_FLASH_CMD_READ_UNIQUE_ID))
    {
        n = 16;
    }
    else if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON) &&
             ((code == SPI_FLASH_CMD_WRITE_NONVOLATILE_CR) || (code == SPI_FLASH_CMD_READ_NONVOLATILE_CR)))
    {
        n = 2;
    }

    // Generate data
    for (auto i = 0; i < n; ++i)
    {
        U8 dataByte = U8(NextRandom());
        if (dataTransfer)
        {
            dataByte = U8(kDataPayload[i]);
        }
        else if (simulateAlliance && (cmd->GetCode() == SPI_FLASH_CMD_SET_BURST_WITH_WRAP))
        {
            dataByte = U8((NextRandom() % 4) << 5);
        }
        else if (simulateMicrochip && ((cmd->GetCode() == SPI_FLASH_CMD_WRITE_STATUS_REG_3) ||
                                       (cmd->GetCode() == SPI_FLASH_CMD_READ_STATUS_REG_3)))
        {
            dataByte &= 0xFC;
        }
        else if (simulateGigaDevice && ((cmd->GetCode() == SPI_FLASH_CMD_WRITE_STATUS_REG_3) ||
                                        (cmd->GetCode() == SPI_FLASH_CMD_READ_STATUS_REG_3)))
        {
            dataByte &= 0xFE;
        }
        else if (simulateGigaDevice && (cmd->GetCode() == SPI_FLASH_CMD_READ_STATUS_REG_2))
        {
            dataByte |= 0x02;
        }
        else if (simulateMicrochip && (cmd->GetCode() == SPI_FLASH_CMD_SET_READ_PARAMETERS))
        {
            dataByte &= 0x0F;
        }
        else if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON) &&
                 (code == SPI_FLASH_CMD_READ_ENHANCED_VOLATILE_CR))
        {
            dataByte = mMicronEvcr;
        }
        else if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON) &&
                 (code == SPI_FLASH_CMD_READ_NONVOLATILE_CR))
        {
            dataByte = U8(mMicronNvcr >> (8 * i));
        }
        else if (simulationResponse)
        {
            dataByte = simulationResponse->mData[i];
        }
        else if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_MACRONIX) &&
                 (cmd->GetCode() == SPI_FLASH_CMD_SET_BURST_LENGTH))
        {
            dataByte = U8(NextRandom() % 5);
            if (dataByte == 4)
            {
                dataByte = 0x10;
            }
        }
        else if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_MACRONIX) &&
                 (cmd->GetCode() == SPI_FLASH_CMD_WRITE_STATUS_REG) && (i == 1))
        {
            dataByte &= 0x3F;
        }
        GenerateByte(dataByte, bits, curBusMode, dataIn, (phases & DTR_PHASE_DATA) != 0,
                     dtrOutput);
        if ((mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON) && (cmd->mCmdOp == OP_WRITE))
        {
            if (code == SPI_FLASH_CMD_WRITE_ENHANCED_VOLATILE_CR)
            {
                mMicronEvcr = dataByte;
            }
            else if (code == SPI_FLASH_CMD_WRITE_NONVOLATILE_CR)
            {
                const uint16_t mask = uint16_t(0xFFu << (8 * i));
                mMicronNvcr = uint16_t((mMicronNvcr & ~mask) | (uint16_t(dataByte) << (8 * i)));
            }
        }
        if (cmdSet && (cmd->mCmdKind == KIND_REG))
        {
            cmdSet->WatchDummyRegister(*cmd, i, dataByte, mDummyState);
        }
    }

    if (dtrOutput && (n > 0))
    {
        const U8 previous = bits.back();
        bits.push_back(previous);
        bits.push_back(U8((previous ^ CLOCK_HIGH) | QUARTER_CLOCK));
    }
    if (cmdSet && (cmd->mCode == SPI_FLASH_CMD_RESET && resetPending))
    {
        cmdSet->ResetDummyState(mDummyState);
        if (mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON)
        {
            mMicronEvcr = U8(((mMicronNvcr & 0x08) << 4) |
                             ((mMicronNvcr & 0x04) << 4) |
                             (mMicronNvcr & 0x30) | 0x08 |
                             ((mMicronNvcr >> 6) & 0x07));
        }
    }
    // If command changed bus mode update it
    // (commands like Enter/Exit QPI mode)
    if (cmd->mNewMode)
    {
        defBusMode = NormalizeBusMode(cmd->mNewMode);
    }
    if (simulateMicrochip || (mSettings->mManufacturer == SPI_FLASH_CMDSET_MICRON))
    {
        if ((cmd->GetCode() == SPI_FLASH_CMD_RESET) && mResetEnabled)
        {
            defBusMode = simulateMicrochip ? SINGLE : NormalizeBusMode(mSettings->mBusMode);
        }
        mResetEnabled = cmd->GetCode() == SPI_FLASH_CMD_RESET_ENABLE;
    }

    flash.SetDefaultBusMode(defBusMode);
    flash.SetCurrentBusMode(defBusMode);
}

const SpiCmdData* SpiFlashSimulationDataGenerator::GenerateSequenceCommandBits(SpiFlash &flash, std::vector<U8> &bits)
{
    if (!mSimulationReady)
    {
        return nullptr;
    }
    if (!mStartupComplete && mSequenceIndex == mStartupSequence.size())
    {
        mStartupComplete = true;
        mSequenceIndex = 0;
    }
    const auto& sequence = mStartupComplete ? mLoopSequence : mStartupSequence;
    const SequenceStep& step = sequence[mSequenceIndex++];
    if (mStartupComplete && (mSequenceIndex == sequence.size()))
    {
        mSequenceIndex = 0;
    }
    if (step.mSuppressInstruction)
    {
        flash.SetCurrentCommand(step.mCommand);
    }
    GenerateCommandBits(flash, step.mCommand, bits);
    if (step.mSuppressInstruction)
    {
        flash.SetCurrentCommand(nullptr);
    }
    return step.mCommand;
}
