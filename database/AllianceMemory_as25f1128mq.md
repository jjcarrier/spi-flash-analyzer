# Alliance Memory AS25F1128MQ

## Source

| Field | Value |
|---|---|
| Manufacturer | Alliance Memory |
| Part number | AS25F1128MQ; applicable orderable parts: AS25F1128MQ-70SIN and AS25F1128MQ-70WIN |
| Document title | Alliance Memory - AS25F1128MQ : 1.8V 128Mb Serial NOR Flash V1.1 |
| Document number | N/A |
| Document revision | Rev. 1.1 |
| Publication date | `2022-09` |
| Source URL or local filename | [AllianceMemory_1p8V_128Mb_Serial_NOR_Flash_AS25F1128MQ_Sep2022_rev1.1.pdf](../references/AllianceMemory_1p8V_128Mb_Serial_NOR_Flash_AS25F1128MQ_Sep2022_rev1.1.pdf) |
| Accessed | `2026-11-15T20:36:03-05:00` |
| Document format | PDF (79 pages) |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24 bits, `A23-A0`; address is sent most-significant bit first |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0x52`; memory type: `0x42`; capacity: `0x18`; full response: `0x52 0x42 0x18`; no continuation code is documented |
| Supply voltage | `1.65-1.95 V` |
| Supported modes | Standard SPI, Dual SPI, Quad SPI, and QPI. Power-up default is SPI. QE in Status Register-2 must be set before QPI entry and Quad SPI operations. |
| Package/temperature variants | `AS25F1128MQ-70SIN`: 8-pin SOP, 208-mil; `AS25F1128MQ-70WIN`: 8-pad WSON, 6 x 5 mm. Industrial operating range: `-40 to +85 °C`. `TR` suffix denotes tape-and-reel. |

## Instruction Set

Lane order is instruction-address-data. `SPI` and `QPI` entries are given separately where the datasheet specifies both. `Not listed` means the instruction is absent from the datasheet's QPI instruction table, not a separately stated prohibition. The datasheet does not use the acronym DPI; its explicit dual-lane support is described as Dual SPI / dual input-output. DTR is explicitly unsupported in the SFDP table. Unless otherwise noted, the AC table allows up to 133 MHz at `1.65-1.95 V` and industrial temperature; Read Data (`0x03`) is limited to 50 MHz. `N/A` in Abbrev. means no command mnemonic is provided.

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---|---|---|---|
| `0x06` | Write Enable | WREN | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 20 |
| `0x50` | Write Enable for Volatile Status Register | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 20 |
| `0x04` | Write Disable | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 21 |
| `0x05` | Read Status Register-1 | N/A | SPI `1-0-1`; QPI `4-0-4` | DPI: not named; QPI: yes; DTR: no | 0 | None; output repeats while `/CS` remains low | 133 MHz max | Pages: 16, 18, 22 |
| `0x35` | Read Status Register-2 | N/A | SPI `1-0-1`; QPI `4-0-4` | DPI: not named; QPI: yes; DTR: no | 0 | None; output repeats while `/CS` remains low | 133 MHz max | Pages: 16, 18, 22 |
| `0x01` | Write Status Register-1 and Register-2 | N/A | SPI `1-0-1`; QPI `4-0-4` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 23 |
| `0x31` | Write Status Register-2 | N/A | SPI `1-0-1`; QPI `4-0-4` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 24 |
| `0x03` | Read Data | N/A | SPI `1-1-1`; QPI: not listed | DPI: not named; QPI: not listed; DTR: no | 0 | None | 50 MHz max | Pages: 16, 25, 73 |
| `0x0B` | Fast Read | N/A | SPI `1-1-1`; QPI `4-4-4` | DPI: not named; QPI: yes; DTR: no | SPI: 8; QPI: 4/6/8, configured by `0xC0` (default 4) | None | SPI: 133 MHz max; QPI: 80/108/133 MHz settings | Pages: 16, 18, 25-27, 58, 62, 73 |
| `0x3B` | Fast Read Dual Output | N/A | SPI `1-1-2`; QPI: not listed | DPI: Dual SPI output explicitly supported; QPI: not listed; DTR: no | 8 | None | 133 MHz max | Pages: 17, 27, 62-63, 73 |
| `0xBB` | Fast Read Dual I/O | N/A | SPI `1-2-2`; QPI: not listed | DPI: Dual SPI I/O explicitly supported; QPI: not listed; DTR: no | 0 separate dummy cycles; 8 mode bits | `M7-M4 = 0xA` suppresses the next instruction byte; `M3-M0` don't care | 133 MHz max | Pages: 17, 19, 29-30, 62-63, 73 |
| `0x6B` | Fast Read Quad Output | N/A | SPI `1-1-4`; QPI: not listed | DPI: not named; QPI: not listed; DTR: no | 8 | None | 133 MHz max | Pages: 17, 28, 62, 73 |
| `0xEB` | Fast Read Quad I/O | N/A | SPI `1-4-4`; QPI `4-4-4` | DPI: not named; QPI: yes; DTR: no | SPI: 16 dummy bits = 4 clocks on four data lanes; QPI: 4/6/8 clocks via `0xC0`, default 4 | SPI: 8 mode bits; `M7-M4 = 0xA` omits next instruction byte, `M3-M0` don't care. In QPI, mode bits count as dummy clocks. | SPI: 133 MHz max; QPI: 80/108/133 MHz settings | Pages: 17-19, 31-33, 62-63, 73 |
| `0x02` | Page Program | N/A | SPI `1-1-1`; QPI `4-4-4` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 34-35, 73 |
| `0x33` | Quad Page Program | N/A | SPI `1-4-4`; QPI `4-4-4` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 17-19, 36-37, 73 |
| `0x20` | Sector Erase (4 KB) | N/A | SPI `1-1-0`; QPI `4-4-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 38, 73 |
| `0x52` | Block Erase (32 KB) | N/A | SPI `1-1-0`; QPI `4-4-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 39, 73 |
| `0xD8` | Block Erase (64 KB) | N/A | SPI `1-1-0`; QPI `4-4-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 40, 73 |
| `0x60` / `0xC7` | Chip Erase | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 41, 73 |
| `0x75` | Erase / Program Suspend | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 42-43, 73 |
| `0x7A` | Erase / Program Resume | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 44, 73 |
| `0xB9` | Deep Power-down | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 45-46, 73 |
| `0xAB` | Release Deep Power-down / Device ID | N/A | SPI `1-0-1`; QPI `4-0-0` (release only) | DPI: not named; QPI: release command listed; DTR: no | SPI ID path: 24 dummy bits (3 bytes); QPI release: 0 | None | 133 MHz max | Pages: 16, 18, 46-47, 73 |
| `0x90` | Read Manufacturer / Device ID | N/A | SPI `1-1-1`; QPI `4-4-4` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 48 |
| `0x92` | Read Manufacturer / Device ID Dual I/O | N/A | SPI `1-2-2`; QPI: not listed | DPI: Dual SPI I/O explicitly supported; QPI: not listed; DTR: no | 0 separate dummy cycles stated | 8 mode bits shown; value/continuous-read effect not stated | 133 MHz max | Pages: 17, 49 |
| `0x94` | Read Manufacturer / Device ID Quad I/O | N/A | SPI `1-4-4`; QPI: not listed | DPI: not named; QPI: not listed; DTR: no | Diagram includes mode/dummy phases; count not stated | Diagram shows `M7-M0`; exact mode semantics not stated | 133 MHz max | Pages: 17, 50 |
| `0x9F` | Read JEDEC ID | N/A | SPI `1-0-1`; QPI `4-0-4` | DPI: not named; QPI: yes; DTR: no | 0 | None; response repeats while `/CS` remains low | 133 MHz max | Pages: 16, 18, 51 |
| `0x38` | Enable QPI | N/A | SPI `1-0-0`; QPI: not applicable (entry command is SPI-only) | DPI: not named; QPI: enables QPI; DTR: no | 0 | None | 133 MHz max | Pages: 16, 52 |
| `0xFF` | Disable QPI | N/A | SPI: not applicable; QPI `4-0-0` | DPI: not named; QPI: exits to SPI; DTR: no | 0 | None | 133 MHz max | Pages: 19, 52 |
| `0xE7` | Word Read Quad I/O | N/A | SPI `1-4-4`; QPI: not listed | DPI: not named; QPI: not listed; DTR: no | 2 | 8 mode bits; `M7-M4 = 0xA` omits the next instruction byte; `M3-M0` don't care | 133 MHz max | Pages: 17, 53-54, 73 |
| `0x77` | Set Burst with Wrap | N/A | SPI `1-0-4` (Quad input parameter); QPI: not listed | DPI: not named; QPI: not listed; DTR: no | 24 dummy bits precede 8 wrap bits; clock conversion not stated | Wrap bits `W6-W4`; `W4=0` enables wrap, `W6-W5` select 8/16/32/64 bytes | 133 MHz max | Pages: 17, 19, 31-32, 54-55 |
| `0x0C` | Burst Read with Wrap | N/A | QPI `4-4-4`; SPI: not listed | DPI: not named; QPI: yes; DTR: no | QPI: 4/6/8 clocks via `0xC0`, default 4 | None | QPI: 80/108/133 MHz settings | Pages: 19, 32, 56-58 |
| `0xC0` | Set Read Parameters | N/A | QPI `4-0-4`; SPI: not accepted | DPI: not named; QPI: yes; DTR: no | 0 | Parameter byte `P7-P0` | QPI settings select 80/108/133 MHz | Pages: 19, 32, 58 |
| `0x66` / `0x99` | Enable Reset / Reset | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 59 |
| `0x5A` | Read Serial Flash Discovery Parameter (SFDP) | N/A | SPI `1-1-1`; QPI: not listed | DPI: not named; QPI: not listed; DTR: no | 8 | None | 133 MHz max | Pages: 16, 60-63, 73 |
| `0xB1` | Enter Secured OTP | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 64 |
| `0xC1` | Exit Secured OTP | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 64 |
| `0x2B` | Read Security Register | N/A | SPI `1-0-1`; QPI `4-0-4` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 65 |
| `0x2F` | Write Security Register | N/A | SPI `1-0-0`; QPI `4-0-0` | DPI: not named; QPI: yes; DTR: no | 0 | None | 133 MHz max | Pages: 16, 18, 66 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x9F` | The three-byte JEDEC response is `0x52 0x42 0x18`. This is distinct from the `0x90` manufacturer/device-ID response. |
| `0x90`, `0x92`, `0x94`, `0xAB` | Manufacturer/device ID data are not the `0x9F` JEDEC response. `0x90` with address `0x000000` reads manufacturer `0x52` then device ID `0x17`; address `0x000001` reverses the order. The datasheet identifies `0x17` as the AS25F1128MQ device ID. |
| `0x03` | Read Data is limited to 50 MHz; other instructions are specified up to 133 MHz under the AC-table conditions. |
| `0xBB` | Mode value `0xAx` suppresses the next command byte; `M3-M0` don't care. |
| `0xEB`, `0xE7`, `0x6B`, `0x33`, `0x77` | These Quad SPI commands require QE in Status Register-2. For `0xEB`, mode value `0xAx` suppresses the next command byte; `0xE7` documents the same upper-nibble condition and requires even address A0. `0xE7` uses two dummy clocks. |
| `0xEB`, `0x0B`, `0x0C`, `0xC0` | QPI read dummy-clock settings are 4, 6, or 8 clocks with maximum-frequency settings of 80, 108, or 133 MHz; default is 4 clocks. `0xC0` is QPI-only. In QPI `0xEB`, the mode bits are counted as dummy clocks. |
| `0x77`, `0xEB`, `0xE7` | SPI wrap applies to `0xEB` and `0xE7` after `0x77`; wrap lengths are 8/16/32/64 bytes within a 256-byte page. QPI `0xEB` does not use this wrap feature; QPI wrap uses `0x0C`. |
| `0x38`, `0xFF` | Power-up starts in SPI. `0x38` enters QPI only when QE=1; `0xFF` exits QPI. SPI and QPI are mutually exclusive. |
| `0x01`, `0x31`, `0x02`, `0x33`, `0x20`, `0x52`, `0xD8`, `0x60`, `0xC7` | Write Enable is required before status-register write, program, and erase operations. Quad program/reads additionally require QE. |
| `0x75`, `0x7A` | Suspend applies to sector/block erase or page/quad-page program, not chip erase. The datasheet documents restricted commands during suspend and possible corruption if power is lost while suspended. |
| `0x66`, `0x99` | Reset requires the two commands in sequence, clears volatile settings including continuous-read/read-parameter/wrap state, and takes about 30 us. Reset during active or suspended program/erase can corrupt data. |
| `0x2B`, `0x2F`, `0xB1`, `0xC1` | Security-register/secured-OTP behavior is separately defined; the 4-Kbit secured OTP is independent of the main array and becomes read-only after lock-down. |
| `0x5A` | SFDP data on pages 61-63 specify address-mode support, read opcodes/latencies, erase types, and DTR unsupported. These are manufacturer-programmed parameters. |

## Extraction Notes

- The complete page-separated text conversion is [AllianceMemory_1p8V_128Mb_Serial_NOR_Flash_AS25F1128MQ_Sep2022_rev1.1.txt](../references/AllianceMemory_1p8V_128Mb_Serial_NOR_Flash_AS25F1128MQ_Sep2022_rev1.1.txt); all 79 pages yielded searchable text. Page citations above use the PDF's displayed `N of 79` numbering.
- The manufacturer/device-ID table lists manufacturer `0x52`, device ID `0x17` for AS25F1128MQ, JEDEC memory type `0x42`, and capacity `0x18`. No continuation code is documented.
- The SFDP table explicitly reports 3-byte/24-bit addressing, support for single-input dual-output, dual-input dual-output, single-input quad-output, and quad-input quad-output reads; it marks Dual Transfer Rate unsupported.
- The datasheet uses “Dual SPI” and does not use the term “DPI.” The stated dual input/output support is recorded directly from its SFDP table, not inferred from lane counts.
- `0x77` specifies 24 dummy bits followed by an 8-bit wrap parameter; the number of clock cycles for the dummy-bit phase is not stated.
- For `0xC0`, the instruction table identifies the `P7-P0` parameter and the resulting QPI read timing options, but the available extraction does not establish how parameter values select the 4/6/8-clock and frequency settings; no value mapping is inferred.
- Exact SR1/SR2 bit positions are not captured in this entry; no vendor-specific status-register bitfield mapping is inferred.
- For `0x94`, the figure shows mode and dummy phases without an unambiguous cycle count or mode-value rule; those details are left explicit rather than inferred.
- The document provides no separate document number. No family value beyond the named AS25F1128MQ orderable variants is assigned to this part.
