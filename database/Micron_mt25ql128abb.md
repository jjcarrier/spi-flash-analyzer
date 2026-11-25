# Micron MT25QL128ABB

## Source

| Field | Value |
|---|---|
| Manufacturer | Micron |
| Part number | MT25QL128ABB |
| Document title | 128Mb, 3V Multiple I/O Serial Flash Memory |
| Document number | `CCM005-1718347970-10423` (document code in the PDF footer) |
| Document revision | D |
| Publication date | `2018-09` (footer shows Rev. D / 09/18; no exact day stated) |
| Source URL or local filename | [Micron_MT25QL128ABB1EW7-CAUT.pdf](../references/Micron_MT25QL128ABB1EW7-CAUT.pdf); page-preserved extraction: [Micron_MT25QL128ABB1EW7-CAUT.txt](../references/Micron_MT25QL128ABB1EW7-CAUT.txt) |
| Accessed | `2026-11-24T17:42:25-05:00` |
| Document format | PDF (96 pages) |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24-bit (`A23-A0`), 3-byte addresses MSB first for array accesses. Command-specific exceptions are noted below. |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0x20`; memory type: `0xBA` (3V); capacity: `0x18` (128Mb); full response: `20 BA 18`. The family table lists `0xBB` for 1.8V devices; that value is not applicable to this 3V part (page 37). |
| Supply voltage | 2.7 V to 3.6 V |
| Supported modes | Extended-SPI, Dual-SPI, and Quad-SPI protocols; STR and DTR. EVCR bit 5 enables DTR globally; EVCR bits 6 and 7 control dual/quad I/O command input. Quad protocol can also be entered/reset with `0x35`/`0xF5`. The datasheet does not use the terms DPI or QPI. |
| Package/temperature variants | Datasheet family options: SO16W, SO8W, TBGA24 (codes 12/14), W-PDFN-8 W7 (6mm × 5mm) and W9 (8mm × 6mm); IT (`-40°C to +85°C`), AT (`-40°C to +105°C`), UT (`-40°C to +125°C`). The supplied filename identifies W7; the complete ordering suffix applicability is not independently decoded here (pages 1-2). |

## Instruction Set

Lane order is instruction-address-data. `Ext/Dual/Quad` lists the datasheet's Extended-SPI, Dual-SPI, and Quad-SPI protocol columns in that order. Unless otherwise stated, DPI is not documented, QPI is not named (Quad-SPI is documented separately), and DTR is globally enabled by EVCR bit 5. No distinct abbreviation or mode byte is given in the command table; `N/A` and `None` are used accordingly. For non-READ commands, the general maximum clock limits are 133 MHz STR / 90 MHz DTR for IT/AT and Extended/Dual modes; UT Quad-SPI limits are 130 MHz STR / 88 MHz DTR. See command-specific read limits below (pages 30-32, 33, 87).

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---|---|---|---|
| `0x66` | RESET ENABLE | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 44 |
| `0x99` | RESET MEMORY | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 44 |
| `0x9E` / `0x9F` | READ ID | N/A | Extended-SPI: `1-0-1` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 37, 45 |
| `0xAF` | MULTIPLE I/O READ ID | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 45 |
| `0x5A` | READ SERIAL FLASH DISCOVERY PARAMETER | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 8 in all protocols (fixed) | None | 8-cycle frequency limits; see Tables 9-12 | Pages: 39, 43, 46 |
| `0x03` | READ | N/A | Extended-SPI: `1-1-1` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | `fR`: 54 MHz STR / 27 MHz DTR, all temperature grades | Pages: 39, 47, 87 |
| `0x0B` | FAST READ | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Factory default Ext/Dual/Quad: 8/8/10; configurable | None | Dummy-count dependent; max 133 MHz STR / 90 MHz DTR | Pages: 39, 43, 48, 30-32 |
| `0x3B` | DUAL OUTPUT FAST READ | N/A | Ext/Dual: `1-1-2` / `2-2-2` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Factory default Ext/Dual: 8/8; configurable | None | Dummy-count dependent; max 133 MHz STR / 90 MHz DTR | Pages: 39, 43, 48, 30-32 |
| `0xBB` | DUAL INPUT/OUTPUT FAST READ | N/A | Ext/Dual: `1-2-2` / `2-2-2` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Factory default Ext/Dual: 8/8; configurable | None | Dummy-count dependent; max 133 MHz STR / 90 MHz DTR | Pages: 39, 43, 49, 30-32 |
| `0x6B` | QUAD OUTPUT FAST READ | N/A | Ext/Quad: `1-1-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Factory default Ext/Quad: 8/10; configurable | None | Dummy-count and temperature dependent; IT/AT max 133 MHz STR / 90 MHz DTR; UT max 130/88 MHz | Pages: 39, 43, 49, 30-32 |
| `0xEB` | QUAD INPUT/OUTPUT FAST READ | N/A | Ext/Quad: `1-4-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Factory default Ext/Quad: 10/10; configurable | None | Dummy-count and temperature dependent; IT/AT max 133 MHz STR / 90 MHz DTR; UT max 130/88 MHz | Pages: 39, 43, 50, 30-32 |
| `0x0D` | DTR FAST READ | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: explicit DTR command; EVCR bit 5 selects DTR | Factory default Ext/Dual/Quad: 6/6/8; configurable | None | Dummy-count dependent; max 90 MHz DTR | Pages: 39, 43, 51, 31-32 |
| `0x3D` | DTR DUAL OUTPUT FAST READ | N/A | Ext/Dual: `1-1-2` / `2-2-2` | DPI: not documented; QPI: not named; DTR: explicit DTR command; EVCR bit 5 selects DTR | Factory default Ext/Dual: 6/6; configurable | None | Dummy-count dependent; max 90 MHz DTR | Pages: 39, 43, 51, 31-32 |
| `0xBD` | DTR DUAL INPUT/OUTPUT FAST READ | N/A | Ext/Dual: `1-2-2` / `2-2-2` | DPI: not documented; QPI: not named; DTR: explicit DTR command; EVCR bit 5 selects DTR | Factory default Ext/Dual: 6/6; configurable | None | Dummy-count dependent; max 90 MHz DTR | Pages: 39, 43, 52, 31-32 |
| `0x6D` | DTR QUAD OUTPUT FAST READ | N/A | Ext/Quad: `1-1-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: explicit DTR command; EVCR bit 5 selects DTR | Factory default Ext/Quad: 6/8; configurable | None | Dummy-count and temperature dependent; IT/AT max 90 MHz; UT max 88 MHz | Pages: 39, 43, 52, 31-32 |
| `0xED` | DTR QUAD INPUT/OUTPUT FAST READ | N/A | Ext/Quad: `1-4-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: explicit DTR command; EVCR bit 5 selects DTR | Factory default Ext/Quad: 8/8; configurable | None | Dummy-count and temperature dependent; IT/AT max 90 MHz; UT max 88 MHz | Pages: 39, 43, 53, 31-32 |
| `0xE7` | QUAD INPUT/OUTPUT WORD READ | N/A | Extended/Quad: `1-4-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: not supported | 4 (fixed) | None | General non-READ STR limit: 133 MHz IT/AT; 133 MHz Extended-SPI or 130 MHz Quad-SPI UT | Pages: 39, 47, 50, 87 |
| `0x06` | WRITE ENABLE | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 54 |
| `0x04` | WRITE DISABLE | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 54 |
| `0x05` | READ STATUS REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 39, 55, 87 |
| `0x70` | READ FLAG STATUS REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 55, 87 |
| `0xB5` | READ NONVOLATILE CONFIGURATION REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 55, 87 |
| `0x85` | READ VOLATILE CONFIGURATION REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 55, 87 |
| `0x65` | READ ENHANCED VOLATILE CONFIGURATION REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 55, 87 |
| `0x96` | READ GENERAL PURPOSE READ REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Ext/Dual/Quad: 8/8/8 (fixed 8 in Ext/Dual/Quad) | None | General non-READ command limit | Pages: 40, 43, 87 |
| `0x01` | WRITE STATUS REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 56, 87 |
| `0xB1` | WRITE NONVOLATILE CONFIGURATION REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 56, 87 |
| `0x81` | WRITE VOLATILE CONFIGURATION REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 56, 87 |
| `0x61` | WRITE ENHANCED VOLATILE CONFIGURATION REGISTER | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 56, 87 |
| `0x50` | CLEAR FLAG STATUS REGISTER | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 58, 87 |
| `0x02` | PAGE PROGRAM | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 59, 87 |
| `0xA2` | DUAL INPUT FAST PROGRAM | N/A | Ext/Dual: `1-1-2` / `2-2-2` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 59, 87 |
| `0xD2` | EXTENDED DUAL INPUT FAST PROGRAM | N/A | Ext/Dual: `1-2-2` / `2-2-2` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 59, 87 |
| `0x32` | QUAD INPUT FAST PROGRAM | N/A | Ext/Quad: `1-1-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 59, 87 |
| `0x38` | EXTENDED QUAD INPUT FAST PROGRAM | N/A | Ext/Quad: `1-4-4` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 59, 87 |
| `0x52` | 32KB SUBSECTOR ERASE | N/A | Ext/Dual/Quad: `1-1-0` / `2-2-0` / `4-4-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 63, 87 |
| `0x20` | 4KB SUBSECTOR ERASE | N/A | Ext/Dual/Quad: `1-1-0` / `2-2-0` / `4-4-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 63, 87 |
| `0xD8` | SECTOR ERASE | N/A | Ext/Dual/Quad: `1-1-0` / `2-2-0` / `4-4-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 40, 63, 87 |
| `0xC7` / `0x60` | BULK ERASE | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 63-64, 87 |
| `0x75` | PROGRAM/ERASE SUSPEND | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 65-66, 87 |
| `0x7A` | PROGRAM/ERASE RESUME | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 65-66, 87 |
| `0x4B` | READ OTP ARRAY | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | Ext/Dual/Quad: 8/8/10 | None | General non-READ command limit; page 67 specifies maximum `fC` | Pages: 41, 67 |
| `0x42` | PROGRAM OTP ARRAY | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 67-68, 87 |
| `0x35` | ENTER QUAD INPUT/OUTPUT MODE | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 72, 87 |
| `0xF5` | RESET QUAD INPUT/OUTPUT MODE | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 72, 87 |
| `0xB9` | ENTER DEEP POWER-DOWN | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 69, 87 |
| `0xAB` | RELEASE FROM DEEP POWER-DOWN | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 69, 87 |
| `0x2D` | READ SECTOR PROTECTION | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0x2C` | PROGRAM SECTOR PROTECTION | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xE8` | READ VOLATILE LOCK BITS | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xE5` | WRITE VOLATILE LOCK BITS | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xE2` | READ NONVOLATILE LOCK BITS | N/A | Ext/Dual/Quad: `1-1-1` / `2-2-2` / `4-4-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xE3` | WRITE NONVOLATILE LOCK BITS | N/A | Ext/Dual/Quad: `1-1-0` / `2-2-0` / `4-4-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xE4` | ERASE NONVOLATILE LOCK BITS | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xA7` | READ GLOBAL FREEZE BIT | N/A | Extended-SPI: `1-0-1` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0xA6` | WRITE GLOBAL FREEZE BIT | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0x27` | READ PASSWORD | N/A | Extended-SPI: `1-0-1` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0x28` | WRITE PASSWORD | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0x29` | UNLOCK PASSWORD | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 41, 87 |
| `0x9B` | INTERFACE ACTIVATION | N/A | Ext/Dual/Quad: `1-0-0` / `2-0-0` / `4-0-0` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 42, 87 |
| `0x9B` / `0x27` | CYCLIC REDUNDANCY CHECK | N/A | Ext/Dual/Quad: `1-0-1` / `2-0-2` / `4-0-4` | DPI: not documented; QPI: not named; DTR: global EVCR bit 5 | 0 | None | General non-READ command limit | Pages: 42, 73-74, 87 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x66` / `0x99` | RESET ENABLE must precede RESET MEMORY, with minimum `tSHSL2` deselect time between them. Reset is not accepted during WRITE STATUS REGISTER or WRITE NONVOLATILE CONFIGURATION REGISTER; resetting during a write/program/erase can abort it and corrupt data. Exit XIP before reset when possible (page 44). |
| `0x9E` / `0x9F` | READ ID returns the Device ID Data table: manufacturer `0x20`, memory type `0xBA` for 3V, capacity `0x18` for 128Mb, followed by factory/unique ID fields. Do not conflate this response with a `0x90` ID operation; `0x90` is not listed in this datasheet. The 1.8V family memory-type value is `0xBB` (page 37). |
| `0xAF` | MULTIPLE I/O READ ID returns the same device/factory identification data over the selected 1-, 2-, or 4-line protocol (page 45). |
| `0x5A` | Always uses 8 fixed dummy cycles, independent of configuration-register dummy settings. Data wraps at the 2048-byte SFDP boundary; volatile read-wrap settings do not apply (pages 43, 46). |
| `0x03` | READ uses 3-byte `A23-A0` addresses. Its maximum frequency is specifically 54 MHz STR / 27 MHz DTR; do not apply the FAST READ maxima to this opcode (pages 47, 87). |
| `0x0B`, `0x3B`, `0xBB`, `0x6B`, `0xEB`, `0x0D`, `0x3D`, `0xBD`, `0x6D`, `0xED` | FAST READ dummy cycles are configurable through the nonvolatile and volatile configuration registers; command-table counts are factory defaults. Required cycles depend on the command, protocol, frequency, and temperature grade. Insufficient cycles can produce incorrect data. The frequency tables are characterized, not 100% production tested (pages 29-32, 39, 43). |
| `0xE7` | QUAD INPUT/OUTPUT WORD READ requires `A0=0`, uses four dummy clocks, and is supported in Extended-SPI and Quad-SPI, not DTR; it is ignored in Dual-SPI. No data mode byte is specified (pages 47, 50). |
| `0x03`, fast-read opcodes, `0xE7` | The volatile configuration register controls read wrap: 16-, 32-, or 64-byte aligned wrap, or continuous addressing (default). XIP is not a mode byte: when enabled, the XIP confirmation bit is sampled on DQ0 during the first dummy clock; `0` keeps/activates XIP and `1` exits it. XIP additionally requires the documented configuration-register setup (pages 29, 76-77). |
| `0x96` | READ GENERAL PURPOSE READ REGISTER has a fixed 8 dummy cycles in Extended/Dual/Quad; the register is 64 bytes and outputs `0x00` after byte 64 without wrapping (pages 40, 43). |
| `0x06` / `0x04` | WRITE ENABLE is required before program, erase, and write-register operations. WRITE DISABLE clears WEL, except a protection error requires CLEAR FLAG STATUS REGISTER to clear the protection/error flags (pages 54, 59, 63). |
| `0x01`, `0xB1`, `0x81`, `0x61`, `0x50` | WRITE REGISTER commands require WRITE ENABLE, except CLEAR FLAG STATUS REGISTER. WRITE NONVOLATILE CONFIGURATION REGISTER transmits its 2-byte value least-significant byte first; other register write lengths are specified in Table 20 (pages 40, 56, 58). |
| `0x02`, `0xA2`, `0xD2`, `0x32`, `0x38` | Program operations require WRITE ENABLE and accept 1-256 data bytes. Data crossing the page boundary wraps to the start of that page; excess bytes beyond the maximum page size are not guaranteed (pages 40, 59). |
| `0x20`, `0x52`, `0xD8`, `0xC7` / `0x60` | Erase operations require WRITE ENABLE. A protected target blocks erase; WEL and flag-status behavior differs by operation as described on page 63 (pages 40-41, 63-64). |
| `0x75` / `0x7A` | Suspend/resume apply to active program/erase operations and have state-dependent read/program restrictions. One nested suspend is supported; reads from a suspended sector/subsector can return indeterminate data (pages 65-66). |
| `0x4B` / `0x42` | OTP read/program addresses are 3 bytes and cover 64 data bytes plus the OTP control byte. OTP read does not roll over; after location `0x40` it continues outputting that location. Programming requires WRITE ENABLE; OTP control-byte bit 0 can permanently lock the array when cleared (pages 67-68). |
| `0x35` / `0xF5` | ENTER/RESET QUAD INPUT/OUTPUT MODE takes effect immediately. The datasheet says WRITE ENABLE must not have been executed for these commands. This is a Quad-SPI protocol control, not a manufacturer-named QPI mode (page 72). |
| `0xB9` / `0xAB` | Deep power-down ignores most commands; RESET ENABLE, RESET, hardware reset, and power-loss rescue are also listed exceptions. RELEASE FROM DEEP POWER-DOWN is void if extra clocks are sent while selected; standby follows after `tRDP` (page 69). |
| `0xE2` | READ NONVOLATILE LOCK BITS uses a 4-byte address, unlike ordinary 3-byte array addresses (Table 20, page 41). |
| `0x9B` / `0x27` | CRC sequence activates with `0x9B`, then uses subcommand `0x27`; expected CRC is 64 bits. Option `0xFF` checks the whole device and `0xFE` checks a range with 32-bit start/stop addresses. The result is reported in flag-status bit 4; CRC data is retained in the general-purpose read register on failure (pages 42, 73-74). |
| All commands | EVCR bit 5 set to 0 selects DTR, and the datasheet states that all commands then operate in DTR. Command-specific DTR lane/cycle details are explicitly tabulated for the named DTR READ commands; do not infer command-specific DTR phase timing from the STR lane column (pages 33, 39-44). |

## Extraction Notes

- The text extraction was regenerated from the supplied 96-page PDF using PyMuPDF and preserves each page boundary. Page citations above use the PDF's printed page numbers, which match its page sequence.
- The instruction set covers all command entries in Table 20 (pages 39-42), including register, OTP, protection, password, and CRC commands omitted from the prior extraction. Lane values and command dummy-cycle defaults are transcribed by protocol column; `0` means the phase is absent.
- The datasheet documents Extended-SPI, Dual-SPI, and Quad-SPI, but does not document DPI or use the QPI term. Quad-SPI support is not relabeled as QPI.
- DTR is controlled globally by EVCR bit 5. The DTR read opcodes are separately identified in the command table; other rows do not imply any unlisted DTR-specific phase encoding.
- STR/DTR fast-read limits vary by command, dummy-cycle count, and temperature grade. The listed values are the table maxima, not guaranteed frequencies for every cycle count. For UT Quad-SPI, the maximum is 130 MHz STR / 88 MHz DTR; IT/AT Quad-SPI maxima are 133 MHz STR / 90 MHz DTR (pages 30-32, 87).
- The clock-frequency tables note that the tuning data pattern capability can assist host data-latching adjustment above 133 MHz STR or 66 MHz DTR; these are tuning thresholds, not replacements for the command-specific maximum-frequency tables (pages 30-32).
- Table 20's command names are used as the expanded instruction names. No separate abbreviation column is present in the datasheet, so abbreviations are `N/A`.
- The datasheet does not list a `0x90` READ ID opcode. Its documented `0x9E`/`0x9F` ID response and `0xAF` Multiple I/O Read ID response are treated separately from any other ID convention.
