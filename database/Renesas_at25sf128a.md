# Renesas AT25SF128A

## Source

| Field | Value |
|---|---|
| Manufacturer | Renesas Electronics |
| Part number | AT25SF128A |
| Document title | AT25SF128A Datasheet |
| Document number | DS-AT25SF128A-168 |
| Document revision | P |
| Publication date | `2024-11-13` |
| Source URL or local filename | [Renesas_AT25SF128A-168P_DST_20241112.pdf](../references/Renesas_AT25SF128A-168P_DST_20241112.pdf) |
| Accessed | `2026-11-15T20:48:37-05:00` |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24 bits (`A23-A0`), `000000h-FFFFFFh`, MSB-first; command-specific exceptions are noted below |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0x1F`; memory type: `0x89`; capacity: `0x01`; full response: `0x1F 0x89 0x01` (PDF page 15, Table 10; page 30, Figure 22). No continuation code is listed. |
| Supply voltage | 2.7-3.6 V |
| Supported modes | Standard SPI modes 0 and 3. Datasheet explicitly lists Dual SPI commands (`0x3B`, `0xBB`, `0x92`) and Quad SPI commands (`0x6B`, `0xEB`, `0xE7`, `0x94`, `0x32`); Quad commands require QE=1. The datasheet does not document DTR or a 4-4-4 QPI command mode. |
| Package/temperature variants | Industrial: -40 to 85 °C; extended: -40 to 105 °C. Packages: 8-lead 208-mil SOIC (SHB), 8-pad 5 x 6 x 0.6 mm DFN (MHB), 8-pad 6 x 8 x 0.8 mm DFN (MWUB), and 16-lead 300-mil SOIC (SXUB). Ordering information lists SHB/MHB at 85 °C and SHBHD, SXUBHD, and MWUBHD at 105 °C; exact ordering-code and frequency footnotes apply (PDF pages 1, 53). |

## Instruction Set

`Abbrev.` is `N/A` where the datasheet gives no separate instruction abbreviation. `General` frequency means the limit explained in Extraction Notes. The datasheet documents Dual SPI and Quad SPI commands by name; it does not call them DPI or QPI.

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x06` | Write Enable | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-18 |
| `0x04` | Write Disable | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-18 |
| `0x05` | Read Status Register-1 | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-18 |
| `0x35` | Read Status Register-2 | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-18 |
| `0x15` | Read Status Register-3 | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-18 |
| `0x50` | Write Enable for Volatile Status Register | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 20 |
| `0x01` | Write Status Register-1 | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 20 |
| `0x31` | Write Status Register-2 | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 20 |
| `0x11` | Write Status Register-3 | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 20 |
| `0x03` | Read Data | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | 70 MHz maximum at 2.7-3.6 V | Pages 16, 21 |
| `0x0B` | Fast Read | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 8 | None | General | Pages 16, 21 |
| `0x3B` | Dual Output Fast Read | N/A | 1-1-2 | DPI: Dual SPI explicitly documented; QPI (4-4-4): not documented; DTR: not documented | 8 | None | General | Pages 10, 16, 22 |
| `0xBB` | Dual I/O Fast Read | N/A | 1-2-2 | DPI: Dual SPI explicitly documented; QPI (4-4-4): not documented; DTR: not documented | 0 | 8-bit continuous-read mode byte | General | Pages 10, 16, 23 |
| `0x6B` | Quad Output Fast Read | N/A | 1-1-4 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented; Quad SPI command documented | 8 | QE must be 1 | 133 MHz at 3.0-3.6 V, -40 to 85 °C; 120 MHz at 3.0-3.6 V, -40 to 105 °C | Pages 10, 16, 22, 49-50, 53 |
| `0xEB` | Quad I/O Fast Read | N/A | 1-4-4 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented; Quad SPI command documented | 4 | 8-bit continuous-read mode byte; QE must be 1 | General | Pages 10, 16, 24-25 |
| `0xE7` | Quad I/O Word Fast Read | N/A | 1-4-4 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented; Quad SPI command documented | 2 | 8-bit continuous-read mode byte; QE must be 1 | General | Pages 10, 16, 26-27 |
| `0x02` / `0xF2` | Page Program | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 38 |
| `0x32` | Quad Page Program | N/A | 1-1-4 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented; Quad SPI command documented | 0 | QE must be 1 | General | Pages 10, 16-17, 39 |
| `0x20` | Block Erase (4 KB) | N/A | 1-1-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16, 40 |
| `0x52` | Block Erase (32 KB) | N/A | 1-1-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16, 41 |
| `0xD8` | Block Erase (64 KB) | N/A | 1-1-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16, 41 |
| `0xC7` / `0x60` | Chip Erase | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16, 42 |
| `0x66` | Enable Reset | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16, 37 |
| `0x99` | Reset Device | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16, 37 |
| `0x77` | Set Burst with Wrap | N/A | 1-0-4 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 24 dummy bits on four lanes (6 clocks) | 8-bit wrap byte (`W7-W0`) follows on four lanes | General | Pages 16-18, 27 |
| `0x75` | Erase / Program Suspend | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 43 |
| `0x7A` | Erase / Program Resume | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 44 |
| `0xB9` | Deep Power-Down | N/A | 1-0-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 16-17, 32 |
| `0xAB` | Release from Deep Power-Down / Read Device ID | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 24 for ID read; 0 for release-only | None | General | Pages 16-17, 33 |
| `0x90` | Read Manufacturer / Device ID | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 17, 28 |
| `0x92` | Dual I/O Read Manufacturer / Device ID | N/A | 1-2-2 | DPI: Dual SPI explicitly documented; QPI (4-4-4): not documented; DTR: not documented | 4 | None | General | Pages 10, 17, 28 |
| `0x94` | Quad I/O Read Manufacturer / Device ID | N/A | 1-4-4 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented; Quad SPI command documented | 4 after 8 mode bits, per Table 11 footnote 10 | Mode bits are listed in Table 11 footnote 10 but not described in command prose; QE must be 1 | General | Pages 10, 17-18, 29 |
| `0x9F` | Read JEDEC ID | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 15, 17, 30 |
| `0x4B` | Read Unique ID Number | N/A | 1-0-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 32 | None | General | Pages 17, 31 |
| `0x5A` | Read Serial Flash Discoverable Parameter | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 8 | None | General | Pages 17, 44 |
| `0x44` | Erase Security Registers | N/A | 1-1-0 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 17, 35 |
| `0x42` | Program Security Registers | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 0 | None | General | Pages 17, 36 |
| `0x48` | Read Security Registers | N/A | 1-1-1 | DPI: not stated; QPI (4-4-4): not documented; DTR: not documented | 8 | None | General | Pages 17, 34 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x03` / `0x0B` | Use a 24-bit address. Fast Read (`0x0B`) adds one dummy byte (8 clocks); Read Data (`0x03`) has no dummy phase. |
| Addressless commands | `0x06`, `0x04`, `0x05`, `0x35`, `0x15`, `0x50`, `0x01`, `0x31`, `0x11`, `0xC7`, `0x60`, `0x66`, `0x99`, `0x75`, `0x7A`, `0xB9`, `0xAB`, `0x9F`, and `0x4B` have no address phase. `0x77` has 24 dummy clocks instead of an address; other addressed commands use the 24-bit address specified in Part Details. |
| `0x3B` / `0x6B` | Address remains single-lane; data is output on two or four lanes, respectively. Both use one dummy byte (8 clocks). QE is required for quad operation. |
| `0xBB` | The 24-bit address and 8-bit continuous-read mode byte are input two bits per clock. M5:M4 = `10` suppresses the opcode on the following read after CS rises and falls; otherwise send the opcode. No separate dummy clocks are specified. |
| `0xEB` | The 24-bit address and 8-bit continuous-read mode byte are input four bits per clock, followed by four dummy clocks. M5:M4 = `10` suppresses the opcode on the following read after CS rises and falls; otherwise send the opcode. QE must be 1. |
| `0xE7` | Quad I/O word read requires address bit A0 = 0, an 8-bit continuous-read mode byte, and two dummy clocks. M5:M4 = `10` suppresses the opcode on the following read after CS rises and falls. QE must be 1. |
| `0x77` | The single-lane opcode is followed by 24 dummy bits and 8 wrap bits on four lanes, as shown by Table 11 footnote 9 and Figure 18. W4 = 0 enables wrapping; W4 = 1 disables it (power-on default). W6:W5 select 8-, 16-, 32-, or 64-byte wrap length. Applies to `0xEB` and `0xE7`. |
| `0x02` / `0xF2` | Datasheet command table lists both Page Program opcodes; its revision history says their descriptions were combined. Write Enable is required before program. |
| `0x32` | Quad Page Program uses 1-1-4 lanes and requires QE = 1 and Write Enable. |
| `0x20` / `0x52` / `0xD8` / `0xC7` / `0x60` | Require Write Enable. Addressed erase commands use 24-bit addresses; the chip-erase commands have no address phase. |
| `0x06` / `0x04` / `0x01` / `0x31` / `0x11` / `0x50` | Write Enable is required before write, erase, program, and security-register erase/program commands. `0x50` enables volatile status-register writes and does not set WEL. |
| `0x75` / `0x7A` | Suspend applies to block erase and page program, not chip erase. Resume is accepted only when SUS = 1 and RDY/BSY = 0. The datasheet warns repeated suspend/resume can significantly delay completion. |
| `0x66` / `0x99` | Send Enable Reset followed by Reset with no intervening command. The device accepts no commands for approximately 30 μs after accepting Reset; resetting during an active or suspended erase/program may corrupt data. |
| `0xAB` | Release-only uses the opcode without dummy clocks and requires the specified recovery interval; the ID-read form uses three dummy bytes (24 clocks) before the electronic device ID. |
| `0x90` / `0x92` / `0x94` | These are manufacturer/device-ID commands, not the `0x9F` JEDEC response. The address is 24-bit `000000h`; using `000001h` reads the device ID first. Table 10 gives manufacturer ID `0x1F` and device ID `0x17`. The `0x92` and `0x94` sequences have four dummy clocks; `0x94` requires QE = 1. |
| `0x9F` | Returns the three-byte JEDEC response `0x1F 0x89 0x01`; do not use the `0x90`/`0x92`/`0x94` or `0xAB` device ID as the JEDEC memory type or capacity. The command should not be issued in Deep Power-Down and is not decoded during erase/program. |
| `0x4B` | Four dummy bytes (32 clocks) precede the factory-set 64-bit unique ID. |
| `0x5A` / `0x48` | Each read uses one dummy byte (8 clocks) after the 24-bit address. Security-register reads use the documented security-register address encoding. |
| `0x44` / `0x42` | Security-register erase/program use a 24-bit address and require Write Enable. |

## Extraction Notes

- Source page references are PDF/displayed page numbers; the extracted text preserves PDF page boundaries in [Renesas_AT25SF128A-168P_DST_20241112.txt](../references/Renesas_AT25SF128A-168P_DST_20241112.txt). The full 60-page PDF yielded searchable text on every page.
- `General` frequency limits: at both 85 °C and 105 °C, the maximum is 120 MHz at 3.0-3.6 V and 108 MHz at 2.7-3.6 V, except where specified otherwise. Read Data (`0x03`) is limited to 70 MHz at 2.7-3.6 V. Quad Output Fast Read (`0x6B`) is limited to 133 MHz at 3.0-3.6 V through 85 °C and 120 MHz at 3.0-3.6 V through 105 °C; a `0x6B` limit below 3.0 V is not specified in these tables. Ordering-information frequency footnotes distinguish the industrial and extended-temperature ordering codes (PDF pages 49-50, 53).
- The manufacturer documents Dual SPI and Quad SPI command groups (PDF page 10), but does not use the acronyms DPI/QPI or document 4-4-4 QPI or DTR. The lane values above describe each instruction's phases and are not used to infer those modes.
- JEDEC ID (`0x9F`) is separately documented as manufacturer `0x1F`, memory type `0x89`, capacity `0x01` (PDF pages 15, 30). Manufacturer/device ID commands `0x90`, `0x92`, and `0x94` return manufacturer `0x1F` and device ID `0x17`; `0xAB` electronic device ID is `0x17` (PDF pages 15, 28-29, 33). No continuation code is listed.
- The datasheet gives no separate instruction abbreviations; `N/A` is used instead of inventing one.
- Table 11 footnote 9 and Figure 18 show `0x77` dummy and wrap bits on four lanes; the previous extraction incorrectly described 24 single-lane clocks.
- `0x94` prose states four dummy clocks but does not mention a mode byte; Table 11 footnote 10 lists eight mode bits followed by four dummy clocks, and Figure 21 shows six clocks between address and ID. The mode value and any instruction-suppression behavior for `0x94` are not specified.
