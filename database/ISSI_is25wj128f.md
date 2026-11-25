# Integrated Silicon Solution, Inc. (ISSI) IS25WJ128F

## Source

| Field | Value |
|---|---|
| Manufacturer | Integrated Silicon Solution, Inc. (ISSI) |
| Part number | IS25WJ128F |
| Document title | 128Mb 1.8V Serial Flash Memory with 133MHz Multi I/O SPI & Quad I/O QPI DTR Interface |
| Document number | No separate document number is listed in the supplied PDF header; the file is identified by the datasheet revision and product title |
| Document revision | A3 |
| Publication date | 2025-10-30 |
| Source URL or local filename | [ISSI_IS25WJ128F.pdf](../references/ISSI_IS25WJ128F.pdf) |
| Accessed | 2026-11-15T20:23:52-05:00 |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24 bits (`A23-A0`); valid addressing is `A22-A0` for the 128-Mbit part, with `A23` ignored for the 128-Mbit addressing space (`Table 8.2`, page 28). |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0x9D`; memory type: `0x71`; capacity: `0x18`; full response: `9D 71 18` (`Read JEDEC ID` section, pages 64-66). |
| Supply voltage | 1.65 V to 2.0 V (single-supply operation; 1.8 V typical) |
| Supported modes | Standard SPI, Fast Read, Dual Output, Dual I/O, Quad Output, Quad I/O, SPI DTR, Dual I/O DTR, Quad I/O DTR, and QPI; SPI modes 0 and 3 (`Features`, page 2; `General Description`, pages 3-4; `QPI` section, pages 188-191). |
| Package/temperature variants | Extended and Auto Grade (A2): `-40°C to +105°C`; package codes include SOIC, XSON, WSON, and TFBGA family options (`Features`, page 2; package section, pages 93-101). |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x03` | Normal Read | NORD | 1-1-1 | QPI: supported after `0x38`; DTR: not in this command; DPI: not documented | 0 | None | Max 80 MHz normal read (`8.2`, page 28) | Pages: 28-31 |
| `0x0B` | Fast Read | FRD | 1-1-1 | QPI: supported in QPI mode; DTR: `0x0D` is the DTR variant; DPI: not documented | 1 dummy byte / 8 clocks in SPI mode; dummy count is configurable in QPI via `0xC0` | None in SPI mode; QPI uses configured dummy cycles (`8.3`, page 30; `8.8`, page 42) | Max 133 MHz fast read (`Features`, page 2; `8.3`, page 30) | Pages: 2, 30-31 |
| `0x3B` | Fast Read Dual Output | FRDO | 1-1-2 | QPI: in quad mode only; DTR: not documented; DPI: not documented | 1 dummy byte / 8 clocks (`Fast Read Dual Output` section, page 35) | None | No separate part-limit table is provided beyond the fast-read family spec; the feature summary states 133 MHz fast-read capability | Pages: 2, 35-36 |
| `0xBB` | Fast Read Dual I/O | FRDIO | 1-2-2 | QPI: in quad mode only; DTR: not documented; DPI: not documented | Fixed 4 dummy cycles; mode bits follow address and are part of the dummy interval (`8.4`, page 32) | Continuous-read mode is enabled by `M5/M4 = 10b` (`XX10XXXXb`); any other value exits continuous mode | No separate part-specific table is provided beyond the family fast-read rating (`8.4`, page 32) | Pages: 32-34 |
| `0x6B` | Fast Read Quad Output | FRQO | 1-1-4 | QPI: in quad mode only; DTR: not documented; DPI: not documented | 1 dummy byte / 8 clocks | None | No separate part-specific limit is stated beyond the 133 MHz fast-read family rating (`8.6`, page 36) | Pages: 36-38 |
| `0xEB` | Fast Read Quad I/O | FRQIO | 1-4-4 | QPI: supported; DTR: `0xED` is the DTR variant; DPI: not documented | In SPI mode, the command uses dummy cycles and mode bits; in QPI mode the dummy count is configured with `0xC0` and default is 6 (`8.7`, pages 38-42) | Continuous-read mode uses `M7-M0` and `XX10XXXXb` in dual/quad I/O reads (`8.4`, page 32; `8.7`, page 39) | QPI fast-read frequency depends on `0xC0` dummy-cycle setting (`8.8`, page 42) | Pages: 38-42 |
| `0x0D` | Fast Read DTR | FRDTR | 1-1-1 (DTR) | DTR: supported; QPI: supported in QPI mode; DPI: not documented | Configurable in QPI via `0xC0`; default after reset is 6 dummy cycles in QPI; the datasheet also specifies DTR max 80 MHz (`Features`, page 2; `8.8`, page 42) | DTR uses both clock edges; mode bits are not described as a separate opcode phase in the summary | `DTR (Dual Transfer Rate) up to 80MHz` (`Features`, page 2; `8.33`, page 75) | Pages: 2, 42, 75-80 |
| `0xBD` | Fast Read Dual I/O DTR | FRDDTR | 1-2-2 (DTR) | DTR: supported; QPI: supported in QPI mode; DPI: not documented | Configurable via `0xC0`; continuous-read mode in DTR is also described | Continuous-read mode in DTR after mode bits are set (`8.34`, page 77) | Max DTR frequency is 80 MHz (`Feature`, page 2; `8.34`, page 77) | Pages: 2, 42, 77-80 |
| `0xED` | Fast Read Quad I/O DTR | FRQDTR | 1-4-4 (DTR) | DTR: supported; QPI: supported in QPI mode; DPI: not documented | Configurable via `0xC0`; the QPI-mode DTR operation uses 2-clock command coding and mode bits according to the same continuous-read rule | Continuous-read mode applies; `XX10XXXXb` enables the follow-on continuous read (`8.35`, page 80) | Max DTR frequency is 80 MHz (`Features`, page 2; `8.35`, page 80) | Pages: 2, 42, 80-83 |
| `0x02` | Page Program | PP | 1-1-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate limit stated; WREN/WIP rules apply (`8.11`, page 45) | Pages: 45-46 |
| `0x32` | Quad Input Page Program | PPQ | 1-1-4 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate limit stated; WREN/WIP rules apply (`8.12`, page 46) | Pages: 45-46 |
| `0x20` | 4-KB Sector Erase | SER | 1-1-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | WREN required; erase cycles and WIP rules apply (`8.13`, pages 47-49) | Pages: 47-49 |
| `0x52` | 32-KB Block Erase | BER32K | 1-1-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | WREN required; erase cycles and WIP rules apply (`8.13`, pages 47-49) | Pages: 47-49 |
| `0xD8` | 64-KB Block Erase | BER64K | 1-1-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | WREN required; erase cycles and WIP rules apply (`8.13`, pages 47-49) | Pages: 47-49 |
| `0xC7` / `0x60` | Chip Erase | CER | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Requires all sectors unprotected; WREN + WIP rules apply (`8.13`, pages 47-49; `Chip Erase` sequence, pages 5199-5225) | Pages: 47-49, 5199-5225 |
| `0x06` | Write Enable | WREN | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Required before program/erase/write-register operations (`8.14`, page 51) | Pages: 51-53 |
| `0x04` | Write Disable | WRDI | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate limit stated (`8.15`, page 52) | Pages: 52-53 |
| `0x50` | Volatile Status Register Write Enable | VSRWREN | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Used before volatile-status writes (`8.16`, page 53) | Pages: 53-55 |
| `0x05` | Read Status Register-1 | RDSR1 | 1-0-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate clock limit stated (`8.17`, page 55) | Pages: 55-56 |
| `0x35` | Read Status Register-2 | RDSR2 | 1-0-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate clock limit stated (`8.17`, page 55) | Pages: 55-56 |
| `0x15` | Read Status Register-3 | RDSR3 | 1-0-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate clock limit stated (`8.17`, page 55) | Pages: 55-56 |
| `0x01` / `0x31` / `0x11` | Write Status Register-1/-2/-3 | WRSR1 / WRSR2 / WRSR3 | 1-0-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | WREN required before writing status registers (`8.18`, page 56) | Pages: 56-57 |
| `0x38` | Enter QPI Mode | QPIEN | 1-0-0 | QPI: command itself selects QPI mode; DTR: not documented; DPI: not documented | 0 | None | No separate part-specific frequency limit stated (`8.19`, page 59) | Pages: 59-60 |
| `0xFF` | Exit QPI Mode | QPIDI | 4-0-0 | QPI: exits the QPI mode; DTR: not documented; DPI: not documented | 0 | None | No separate part-specific frequency limit stated (`8.19`, page 59) | Pages: 59-60 |
| `0x75` | Program/Erase Suspend | PERSUS | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Valid only during program/erase; status bits indicate suspend state (`8.20`, page 60) | Pages: 60-62 |
| `0x7A` | Program/Erase Resume | PERRSM | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Resume after suspend; no WREN required (`8.20`, page 60) | Pages: 60-62 |
| `0xB9` | Deep Power-Down | DP | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Device ignores all commands except `0xAB` until release (`8.21`, page 62) | Pages: 62-63 |
| `0xAB` | Release Deep Power-Down / Read Product ID | RDPD / RDID | 1-0-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 dummy bytes in the legacy product-ID usage; the command may be used as `RDPD` without data output (`8.22`, page 63; `8.23`, page 64) | None; the device-ID output itself is the response data | No separate limit stated (`8.22`, page 63; `8.23`, page 64) | Pages: 63-64 |
| `0x9F` | Read JEDEC ID | RDJDID | 1-0-1 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate limit stated (`8.24`, page 66) | Pages: 64-66 |
| `0x90` | Read Manufacturer and Device ID | RDMDID | 1-1-1 (SPI) / 1-4-4 (QPI) | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | No separate limit stated (`8.25`, page 67) | Pages: 67-68 |
| `0x4B` | Read Unique ID | RDUID | 1-1-1 | QPI: supported with fixed 8 dummy cycles; DTR: not documented; DPI: not documented | 1 dummy byte is shown in the SPI flow; QPI uses fixed 8 dummy cycles (`8.26`, page 68) | None | No separate limit stated (`8.26`, page 68) | Pages: 68-69 |
| `0x5A` | Read SFDP | RDSFDP | 1-1-1 | QPI: supported with fixed 8 dummy cycles; DTR: not documented; DPI: not documented | 8 dummy cycles in SPI/QPI (`8.27`, pages 69-70) | None | No separate limit stated (`8.27`, page 69) | Pages: 69-70 |
| `0x66` | Software Reset Enable | RSTEN | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Hardware reset uses RESET# low; software reset is a two-step sequence (`8.28`, pages 70-71) | Pages: 70-71 |
| `0x99` | Software Reset | RST | 1-0-0 | QPI: supported; DTR: not separately documented; DPI: not documented | 0 | None | Followed by `0x66` reset enable (`8.28`, pages 70-71) | Pages: 70-71 |
| `0xC0` | Set Read Parameters | SRP | 1-0-0 (QPI only) | QPI: supported; DTR: supported as part of DTR read configuration; DPI: not documented | 0 | None | QPI-only command; configures dummy-cycle and wrap length (`8.8`, page 42) | Pages: 42-43 |
| `0x0C` | Burst Read with Wrap | BRWW | 1-0-0 (QPI) | QPI: supported only in QPI mode; DTR: not documented; DPI: not documented | Configurable by `0xC0`; default is 6 dummy cycles with 8-byte wrap | None | `0xC0` configures the wrap length and dummy count (`8.9`, page 43) | Pages: 42-43 |
| `0x77` | Set Burst with Wrap | SBWW | 1-0-0 (SPI) | QPI: not applicable; DTR: not documented; DPI: not documented | 24 dummy bits before wrap bits | Wrap bits in the command body (`8.10`, page 44) | QE must be set before `0x77` in standard SPI mode (`8.10`, page 44) | Pages: 44-45 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x9F` | The JEDEC ID (`0x9F`) returns the manufacturer ID and the memory-type/capacity pair in the full 3-byte response: `9D 71 18`. The device’s legacy product-ID signature (`0xAB`) returns `0x17`, which is a separate electronic ID and not the JEDEC response (`8.23`, pages 64-66). |
| `0x90` | `0x90` returns manufacturer ID `0x9D` followed by the device ID `0x17` after a 3-byte address of `000000h`. This is distinct from the 3-byte JEDEC ID (`8.25`, pages 67-68). |
| `0xAB` | `0xAB` is both the release from deep power-down command and the legacy `RDID` product-ID read. The device ID is `0x17`; the command is not the same as the JEDEC ID read (`8.22` and `8.23`, pages 63-66). |
| `0x38` / `0xFF` | `0x38` enters QPI mode, and `0xFF` exits QPI mode. The QPI mode uses four I/O lines and is separate from the DTR configuration described by the DTR commands (`8.19`, pages 59-60). |
| `0xBB` / `0xEB` / `0xBD` / `0xED` | Continuous-read mode is enabled when the mode bits are `XX10XXXXb`; any other value exits continuous read mode. The command uses dummy clocks that include the mode bits and is described in the command-specific timing sections (`8.4`, `8.7`, pages 32-42). |
| `0x0D` / `0xBD` / `0xED` | The datasheet explicitly lists DTR read commands in SPI and QPI modes, with a family limit of 80 MHz DTR. The command-specific dummy-cycle count is configured by `0xC0` in QPI mode and by the read-parameter settings in the DTR read sections (`8.8`, pages 42-43; `8.33`-`8.35`, pages 75-83). |
| `0x77` | In standard SPI mode, `0x77` sets the wrap length (`8/16/32/64 bytes`) for subsequent quad-I/O reads. `QE` must be set before executing it (`8.10`, pages 44-45). |
| `0xC0` | `0xC0` is the QPI-only `Set Read Parameters` command. It configures dummy cycles and wrap length for the QPI read commands and the QPI `0x0C` burst-read-with-wrap mode (`8.8`, page 42; `8.9`, page 43). |
| `0x4B` | `0x4B` returns the unique 16-byte factory ID; the datasheet states it is supported in QPI mode with fixed 8 dummy cycles and repeats while `CE#` remains low (`8.26`, page 68). |

## Extraction Notes

- The supplied PDF contains searchable page-numbered text, and the citations above match the extracted page numbers.
- The file’s product title and feature list explicitly cite support for standard SPI, dual, dual I/O, quad, quad I/O, SPI DTR, dual I/O DTR, quad I/O DTR, and QPI operations (`page 2`).
- The instruction table is limited to commands explicitly documented in the supplied datasheet; no DPI support is described anywhere in the supplied PDF.
- `0x9F` is the JEDEC ID, while `0x90` and `0xAB` are separate product/device-signature commands that yield `9D 17` and `17h` respectively.
- Exact dummy cycles for some read commands are command- and mode-dependent; where the document is clearly mode-dependent, the entry records the documented rule and default instead of inferring a single fixed value.
