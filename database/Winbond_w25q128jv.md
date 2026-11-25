# Winbond W25Q128JV

## Source

| Field | Value |
|---|---|
| Manufacturer | Winbond Electronics |
| Part number | W25Q128JV |
| Document title | W25Q128JV Serial Flash Memory Data Sheet |
| Document number | W25Q128JV Revision J |
| Document revision | J |
| Publication date | 2024-04-25 |
| Source URL or local filename | [Winbond_W25Q128JV_RevJ_04252024_Plus.pdf](../references/Winbond_W25Q128JV_RevJ_04252024_Plus.pdf) |
| Accessed | `2026-11-15T20:43:42-05:00` |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24-bit address (`A23-A0`); all standard read/program/erase commands use a 24-bit byte address, MSB-first. |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0xEF`; memory type: `0x40` for `W25Q128JV-IN/IQ/JQ`; `0x70` for `W25Q128JV-IM*/JM*`; capacity: `0x18`; full response: `EF 40 18` or `EF 70 18` (pages 21-23). The datasheet explicitly notes the `0x17` device ID is a separate identifier returned by `0x90`/`0x92`/`0x94` and is not the JEDEC memory-type/capacity byte pair. |
| Supply voltage | 2.7 V to 3.6 V operating range; read-frequency range depends on supply voltage: `FR = 133 MHz` at `3.0-3.6 V`, `FR = 104 MHz` at `2.7-3.0 V` (page 60). |
| Supported modes | Standard SPI, Dual SPI, and Quad SPI. The datasheet does not claim DTR mode on this part; the note states DTR/QPI support belongs to a separate `W25Q128JV-M` DTR datasheet (page 22). |
| Package/temperature variants | Ordering suffixes such as IN/IQ/JQ vs IM/JM affect the ID mapping (`0x40` vs `0x70` memory type) and QE defaults; the exact package suffix used for this local copy was not stated in the document excerpt. |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x03` | Read Data | N/A | 1-1-1 | Dual SPI/Quad SPI: not supported; DTR: not documented | 0 | None | `fR` maximum = 50 MHz; page 65 AC table (`FR = 133 MHz`/`104 MHz` does not apply to `0x03`). | Pages: 28-29, 65 |
| `0x0B` | Fast Read | N/A | 1-1-1 | Dual SPI/Quad SPI: not supported on the standard SPI command; DTR: not documented | 8 | None | Up to `FR = 133 MHz` at `3.0-3.6 V`; up to `FR = 104 MHz` at `2.7-3.0 V` (pages 29-30, 60, 65). | Pages: 29-30, 60, 65 |
| `0x3B` | Fast Read Dual Output | N/A | 1-1-2 | DPI: yes; QPI: no; DTR: not documented | 8 | None | Dual-output read uses `FR` limits: up to 133 MHz at 3.0-3.6 V, up to 104 MHz at 2.7-3.0 V (pages 30-31, 60, 65). | Pages: 30-31, 60, 65 |
| `0xBB` | Fast Read Dual I/O | N/A | 1-2-2 | DPI: yes (dual I/O continuous-read); QPI: no; DTR: not documented | 0 (the mode bits are a continuous-read mode byte, not spare dummy clocks) | Continuous-read mode byte `M7-M0 = Fxh` (figure `22a`; page 33 note) | Same `FR` limits as above, subject to supply voltage (pages 32-33, 60, 65). | Pages: 32-33, 60, 65 |
| `0x6B` | Fast Read Quad Output | N/A | 1-1-4 | DPI: no; QPI: yes (`QE=1` required); DTR: not documented | 8 | None; `QE` must be enabled | Same `FR` limits as above (pages 31-32, 60, 65). | Pages: 31-32, 60, 65 |
| `0xEB` | Fast Read Quad I/O | N/A | 1-4-4 | DPI: no; QPI: yes (`QE=1` required); DTR: not documented | 4 in SPI-mode timing; `M7-M0 = Fxh` must be set in the continuous-read mode byte (figure 24a) | Continuous-read mode byte `M7-M0 = Fxh` plus wrap setting via `0x77` when enabled | Same `FR` limits as above (pages 33-35, 60, 65). | Pages: 33-35, 60, 65 |
| `0x77` | Set Burst with Wrap | N/A | 1-0-4 | QPI: used in conjunction with `0xEB`; DTR: not documented | 24 dummy bits before the 8 wrap bits, then 8 wrap bits | Wrap bits `W6-W4` select 8/16/32/64-byte window; `W4 = 1` disables wrap. | Not a frequency-limited command in the datasheet; the wrap feature is part of quad read timing. | Pages: 35-36 |
| `0x02` | Page Program | N/A | 1-1-1 | Standard SPI only; DTR: not documented | 0 | None | Write/erase operations are subject to the device write-enable/BUSY state machine; no separate frequency limit is stated here. | Pages: 36-37 |
| `0x32` | Quad Input Page Program | N/A | 1-1-4 | QPI: yes (`QE=1` set); DTR: not documented | 0 | None; `QE` must be enabled | Same write timing constraints; no separate data-rate ceiling in this document. | Pages: 36-37 |
| `0x20` | Sector Erase (4 KB) | N/A | 1-1-0 | Standard SPI; no DTR mode documented | 0 | None | Writes/erase timings follow WEL/BUSY rules; no independent frequency limit is stated. | Pages: 38-39 |
| `0x52` | Block Erase (32 KB) | N/A | 1-1-0 | Standard SPI; no DTR mode documented | 0 | None | Writes/erase timings follow WEL/BUSY rules; no independent frequency limit is stated. | Pages: 39-40 |
| `0xD8` | Block Erase (64 KB) | N/A | 1-1-0 | Standard SPI; no DTR mode documented | 0 | None | Writes/erase timings follow WEL/BUSY rules; no independent frequency limit is stated. | Pages: 40-41 |
| `0xC7` / `0x60` | Chip Erase | N/A | 1-0-0 | Standard SPI; no DTR mode documented | 0 | None | Writes/erase timings follow WEL/BUSY rules; no independent frequency limit is stated. | Pages: 41-42 |
| `0x06` | Write Enable | N/A | 1-0-0 | Standard SPI; no DTR mode documented | 0 | None | Requires WEL before page program/erase/write-status operations. | Pages: 24, 228-235 |
| `0x50` | Write Enable for Volatile Status Register | N/A | 1-0-0 | Standard SPI; no DTR mode documented | 0 | None | Used to update volatile status bits without setting WEL; no maximum SCLK is stated. | Pages: 24, 2313-2343 |
| `0x04` | Write Disable | N/A | 1-0-0 | Standard SPI; no DTR mode documented | 0 | None | Resets WEL after write operations. | Pages: 25, 2352-2356 |
| `0x05` | Read Status Register-1 | N/A | 1-0-1 | Standard SPI only | 0 | Repeated reads while `/CS` stays low | No separate frequency limit stated. | Pages: 25-26 |
| `0x35` | Read Status Register-2 | N/A | 1-0-1 | Standard SPI only | 0 | Repeated reads while `/CS` stays low | No separate frequency limit stated. | Pages: 25-26 |
| `0x15` | Read Status Register-3 | N/A | 1-0-1 | Standard SPI only | 0 | Repeated reads while `/CS` stays low | No separate frequency limit stated. | Pages: 25-26 |
| `0x01` | Write Status Register-1 | N/A | 1-0-1 | Standard SPI only | 0 | None; WREN or WEVSR required depending on non-volatile/volatile write mode | No separate frequency limit stated; subject to WEL/WEVSR state. | Pages: 26, 2467-2481 |
| `0x31` | Write Status Register-2 | N/A | 1-0-1 | Standard SPI only | 0 | None; requires WREN | No separate frequency limit stated. | Pages: 26 |
| `0x11` | Write Status Register-3 | N/A | 1-0-1 | Standard SPI only | 0 | None; requires WREN | No separate frequency limit stated. | Pages: 26 |
| `0x90` | Read Manufacturer / Device ID | N/A | 1-1-1 | Standard SPI only; no DTR mode documented | 0 (24-bit address `0x000000` is required, followed by the IDs) | None | No separate frequency limit stated; the device ID is `0x17`, with manufacturer `0xEF` (page 46). | Pages: 21-23, 46 |
| `0x92` | Read Manufacturer / Device ID Dual I/O | N/A | 1-2-2 | DPI: yes; QPI: no; DTR: not documented | 0 (the 8-bit mode byte is a continuous-read value, not dummy cycles) | Continuous-read mode byte `M7-M0 = Fxh` | Same `FR` limits as above (pages 47, 4465-4643). | Pages: 47, 60, 65 |
| `0x94` | Read Manufacturer / Device ID Quad I/O | N/A | 1-4-4 | QPI: yes (`QE=1` required); DTR: not documented | 4 quad-lane dummy clocks after the address and mode byte, before ID output (instruction sequence and Figure 41; see Extraction Notes) | Continuous-read mode byte `M7-M0 = Fxh` | Same `FR` limits as above (pages 48, 4465-4643). | Pages: 48, 60, 65 |
| `0x4B` | Read Unique ID Number | N/A | 1-0-1 | Standard SPI only | 4 bytes (32 clocks) of dummy data before 64-bit serial number | None | No separate frequency limit stated. | Pages: 49-50 |
| `0x9F` | Read JEDEC ID | N/A | 1-0-1 | Standard SPI only; no DTR mode documented | 0 | None | No separate frequency limit stated. | Pages: 21-23, 50-51 |
| `0x5A` | Read SFDP Register | N/A | 1-1-1 | Standard SPI only | 8 | None | No separate frequency limit stated. | Pages: 51-52 |
| `0x44` | Erase Security Register | N/A | 1-1-0 | Standard SPI only | 0 | None | Subject to WEL/BUSY rules. | Pages: 52-53 |
| `0x42` | Program Security Register | N/A | 1-1-1 | Standard SPI only | 0 | None | Subject to WEL/BUSY rules. | Pages: 53-54 |
| `0x48` | Read Security Register | N/A | 1-1-1 | Standard SPI only | 8 | None | No separate frequency limit stated. | Pages: 54-55 |
| `0x66` / `0x99` | Enable Reset / Reset Device | N/A | 1-0-0 | Standard SPI only | 0 | None | Reset period is approximately `30 µs`; hardware `RESET` is available on selected package variants (pages 59, 1023-1037). | Pages: 59, 1023-1037 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x03` | Read Data is standard SPI only; the datasheet says it does not operate in dual/quad modes. It allows clock rates from DC to `fR`; the actual `fR` value is supply-voltage dependent and listed in the AC table (pages 28-29, 60, 65). |
| `0x0B` | Fast Read is the standard SPI high-speed read. It is the same underlying read command as `0x03` but with eight dummy clocks inserted after the address. |
| `0x3B` | Dual-output read uses two I/O lines. The datasheet notes the IO0/IO1 output timing and that the designated `M7-M0` mode bits are not used for this command. |
| `0x6B` | Quad-output read requires `QE=1` in Status Register-2. The command uses 8 dummy clocks and is limited by the same `FR` clock range as other fast reads. |
| `0xBB` | Dual I/O read uses the mode byte `M7-M0 = Fxh` for continuous-read compatibility. The document says the mode bits should be set to `Fxh` for compatibility with the dual I/O read sequence. |
| `0xEB` | Quad I/O read uses four I/O lines and requires `QE=1`; the datasheet also describes a wrap-around mode via `0x77`. The command uses a mode byte `M7-M0 = Fxh` and four dummy clocks in SPI mode before the data phase. |
| `0x77` | Set Burst with Wrap modifies the continuation behavior of subsequent `0xEB` reads. `W4=1` is the default and disables wrap-around; `W6-W5` select 8/16/32/64-byte window lengths. |
| `0x90`, `0x92`, `0x94` | These `Read Manufacturer / Device ID` commands return `0xEF` for Winbond plus a device ID byte of `0x17` for the `IN/IQ/JQ` and `IM/JM` families; the device ID is not the JEDEC `0x9F` memory-type/capacity pair. The datasheet lists the `0x17` device ID table separately from JEDEC. |
| `0x9F` | This is the JEDEC ID and is separate from the manufacturer/device ID. The part-specific values are `EF 40 18` (standard variants) and `EF 70 18` (IM/JM variants). |
| `0x66` / `0x99` | The software reset needs the two-instruction sequence `66h` followed by `99h`; the device requires roughly `30 µs` to reset. Hardware `/RESET` is available only on selected package variants. |
| `0x90` / `0x92` / `0x94` / `0xEB` | The datasheet text says the continuous-read `M7-M0` value should be `Fxh` for compatibility. This is a mode-byte requirement, not an arbitrary dummy value. |

## Extraction Notes

- This datasheet explicitly distinguishes the JEDEC ID (`0x9F`) from the manufacturer/device IDs (`0x90`/`0x92`/`0x94`); the `0x17` device ID is not a JEDEC memory-type/capacity response.
- The `W25Q128JV` document is a single family datasheet and states: “For DTR, QPI support, please refer to the W25Q128JV-M DTR datasheet.” The present part thus does not claim DTR support in this document; the quad SPI support described here is in standard 1-1-4 / 1-4-4 SPI bus modes, not QPI/DTR mode bytes.
- SPI Mode 0 and Mode 3 are both supported; input data is sampled on the rising edge, and output data is read on the falling edge (page 1007).
- Operating frequency depends on supply voltage: `FR = 133 MHz` at `3.0-3.6 V`, `FR = 104 MHz` at `2.7-3.0 V`, and `fR = 50 MHz` for the `0x03` read-data command (page 65).
- The document notes a separate `W25Q128JV-M` part family for DTR/QPI support, so any DTR/QPI support claim must be validated against that exact datasheet rather than inferred from the standard `W25Q128JV` command set.
- The prose in section 8.2.25 (page 48) says `0x94` is followed by four dummy clock cycles and then the address. This conflicts with the instruction-sequence table (page 13) and Figure 41 (page 48): they place the address first, then the `M7-M0` mode byte (the first “dummy” field, as note 11 specifies), then two dummy bytes (four quad-lane clocks), and then ID output. The prose ordering is treated as a wording mistake; the implementation follows the sequence shown in the table and figure.
