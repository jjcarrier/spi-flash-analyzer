# Microchip MC25VF128

## Source

| Field | Value |
|---|---|
| Manufacturer | Microchip Technology |
| Part number | MC25VF128 |
| Document title | 128-Mbit, 3V Quad Peripheral Interface (QPI) Flash Memory |
| Document number | DS20007141 |
| Document revision | A (`DS20007141A`) |
| Publication date | June 2026; day not specified (page 82) |
| Source URL or local filename | [Microchip_MC25VF128-128-Mbit-3V-Quad-Peripheral-Interface-Flash-Memory-DataSheet-DS20007141.pdf](../references/Microchip_MC25VF128-128-Mbit-3V-Quad-Peripheral-Interface-Flash-Memory-DataSheet-DS20007141.pdf) |
| Accessed | 2026-11-21T17:31:23-05:00 |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 MiB serial NOR; 256-byte pages, 4-KiB sectors, 32- and 64-KiB blocks (pages 1, 5, 8). |
| Address width | Three bytes, `A23` first through `A0`, MSB first. Instructions and data are also MSB first. Address exceptions are listed below (pages 1, 16, 19). |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0x20`; memory type: `0x40` (called device type); capacity/device ID: `0x18`; full response: `0x20 0x40 0x18`. No continuation codes or additional memory types are specified (page 34). |
| Supply voltage | 2.7–3.6 V (page 1). |
| Supported modes | SPI modes 0 and 3; single, dual and quad SPI, QPI, and SPI/QPI DTR reads. A distinct two-line command DPI protocol is not documented. QPI requires SR2 IOC = 1 (pages 1, 14, 16–19). |
| Package/temperature variants | Industrial I: -40 to +85 °C; Industrial Plus V: -40 to +105 °C. 166 MHz ordering variants: 24-ball BGA (TB), 8-lead SOIC (SN), 16-lead SOIC (SO), 8-lead SOIJ (SM), 8-contact WSON (MF); optional T tape-and-reel indicator (page 83). |
| Status registers | SR1 bits 7:0: SRP0, SEC, TB, BP2, BP1, BP0, WEL, BUSY. SR2: SUS, CMP, LB3, LB2, LB1, reserved, IOC, SRP1. SR3: HLDRST, DRV1, DRV0, reserved, reserved, reserved, DC1, DC0 (pages 13–14). |

## Instruction Set

Lane notation is command-address-data; `0` denotes an absent phase. SPI/QPI alternatives are shown separately. Unless otherwise stated, DPI is not documented and DTR is not specified for the instruction itself. `166 MHz` is the instruction-table maximum, subject to the DC/read-parameter restrictions below, 2.7–3.6 V, and the I/V temperature ranges (pages 1, 15, 19, 52). Dummy counts include mode bits where stated; DTR opcodes use single-rate command phases, then both edges for address/data (page 19).

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x03` | Read Memory | READ | SPI 1-1-1 | QPI: no; DTR: no | 0 | None | 108 MHz | Pages: 17, 20 |
| `0x0B` | High-Speed Read | N/A | SPI 1-1-1; QPI 4-4-4 | QPI: yes; DTR: no | SPI 8; QPI 4/6/8/10 via `0xC0` | None documented for high-speed read; see `0xEB` discrepancy | SPI 166 MHz; QPI table Q | Pages: 17, 21–22, 26, 33 |
| `0x3B` | SPI Dual Output Read | SDOR | SPI 1-1-2 | QPI: no; DTR: no | 8 | None | 166 MHz | Pages: 15, 17, 22–23 |
| `0xBB` | SPI Dual I/O Read | SDIOR (table: SDOIR) | SPI 1-2-2 | QPI: no; DTR: no | 4/8 including mode, table D | M[5:4] = `10` enables opcode omission; otherwise next command is new | Table D | Pages: 15, 17, 23–24 |
| `0x6B` | SPI Quad Output Read | SQOR | SPI 1-1-4 | QPI: no; DTR: no; IOC = 1 | 8 | None | 166 MHz | Pages: 15, 17, 24–25 |
| `0xEB` | Fast Quad I/O Read | FQIOR | SPI 1-4-4; QPI 4-4-4 | QPI: yes; DTR: no; IOC = 1 | SPI 4/6/8/10 including mode, table D; QPI 4/6/8/10 via `0xC0` | M[5:4] = `10` enables opcode omission; otherwise next command is new | SPI table D; QPI table Q | Pages: 15, 17, 25–26, 33 |
| `0xE7` | Word Quad I/O Read | WQIOR | SPI 1-4-4 | QPI: no; DTR: no; IOC = 1 | 4/8 including mode, table D | M[5:4] = `10` enables opcode omission | Table D | Pages: 15, 17, 27–28 |
| `0x0D` | DTR Fast Read | DTR_FR | SPI 1-1-1; QPI 4-4-4 | QPI: yes; DTR: address/data; QPI output wording conflicts, see notes | SPI 4/6/8/10, table D; QPI 4/6/8/10 via `0xC0` | None documented | SPI table D; QPI table Q; max 108 MHz | Pages: 15, 17, 19, 28–29, 33 |
| `0xBD` | DTR Fast Dual I/O Read | DTR_FDIOR | SPI 1-2-2 | QPI: no; DTR: address/data | 4/6/8/10 including mode, table D | M[5:4] = `10` enables opcode omission | Table D; max 108 MHz | Pages: 15, 17, 19, 29–30 |
| `0xED` | DTR Fast Quad I/O Read | DTR_FQIOR | SPI 1-4-4; QPI 4-4-4 | QPI: yes; DTR: address/data; IOC = 1 | SPI 4/6/8/10 including mode, table D; QPI 4/6/8/10 via `0xC0` | M[5:4] = `10` enables opcode omission | SPI table D; QPI table Q; max 108 MHz | Pages: 15, 18–19, 30–33 |
| `0x77` | Set Burst with Wrap in SPI Mode | SB | SPI 1-0-4 | QPI: no; DTR: no; IOC = 1 per table footnote | 6 clocks / 24 dummy bits, phase width not explicitly specified | W[6:4] selects wrap, not continuous-read mode | 166 MHz | Pages: 18–19, 32 |
| `0x0C` | Read Burst with Wrap in QPI Mode | RBQPI | QPI 4-4-4 | QPI: yes only; DTR: no | 4/6/8/10 via `0xC0` | None documented | Table Q | Pages: 18, 33 |
| `0x0E` | DTR Read Burst with Wrap in QPI Mode | DTR_RBQPI | QPI 4-4-4 | QPI: yes only; DTR: address/data | 4/6/8/10 via `0xC0` | None documented | Table Q; max 108 MHz | Pages: 18–19, 33 |
| `0xC0` | Set Read Parameters | SRP | QPI 4-0-4 | QPI: yes only; DTR: not specified for command | 0 | P[5:4] dummy setting; P[1:0] wrap length; one parameter byte | 166 MHz | Pages: 18, 33 |
| `0x9F` | JEDEC-ID Read | N/A | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 34 |
| `0x90` | Read Manufacturer/Device ID | RMDID | SPI 1-1-1; QPI 4-4-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 34–35 |
| `0x92` | Read Manufacturer/Device ID in SPI Dual I/O | RMDSDIO | SPI 1-2-2 | QPI: no | 4 | None documented | 166 MHz | Pages: 16, 35 |
| `0x94` | Read Manufacturer/Device ID in SPI Quad I/O | RMDQPIO | SPI 1-4-4 | QPI: no; IOC = 1 | 6 | None documented | 166 MHz | Pages: 16, 19, 35 |
| `0x4B` | Read Unique ID Number | RUID | SPI 1-0-1 | QPI: no | 32 | None | 166 MHz | Pages: 16, 36 |
| `0x5A` | Serial Flash Discoverable Parameters | SFDP | SPI 1-1-1 | QPI: no | 8 | None | 166 MHz | Pages: 16, 36 |
| `0x20` | 4-KB Sector Erase | SE | SPI 1-1-0; QPI 4-4-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18–19, 36 |
| `0x52` | 32-KB Block Erase | BE_32KB | SPI 1-1-0; QPI 4-4-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18–19, 37 |
| `0xD8` | 64-KB Block Erase | BE_64KB | SPI 1-1-0; QPI 4-4-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18–19, 37–38 |
| `0x60` / `0xC7` | Chip Erase | CE | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 38–39 |
| `0x02` | Page Program | PP | SPI 1-1-1; QPI 4-4-4 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 39–40 |
| `0x32` | SPI Quad Input Page Program | SPI Quad Inp.PP (1-1-4) | SPI 1-1-4; address width conflicts with prose, see notes | QPI: no; IOC = 1 | 0 | None | 166 MHz | Pages: 18, 40–41 |
| `0x75` | Program/Erase Suspend | SUS | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 41 |
| `0x7A` | Program/Erase Resume | RES | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 41–42 |
| `0x48` | Read Security Register | RSR | SPI 1-1-1 | QPI: no | 8 | None | 166 MHz | Pages: 18, 42 |
| `0x42` | Program Security Register | PSR | SPI 1-1-1 | QPI: no | 0 | None | 166 MHz | Pages: 18, 42 |
| `0x44` | Erase Security Register | ESR | SPI 1-1-0 | QPI: no | 0 | None | 166 MHz | Pages: 18, 42–43 |
| `0x05` | Read Status Register 1 | RDSR1 | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 43 |
| `0x35` | Read Status Register 2 | RDSR2 | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 43 |
| `0x15` | Read Status Register 3 | RDSR3 | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 43 |
| `0x01` | Write Status Register 1 | WRSR1 | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 19, 43–44 |
| `0x31` | Write Status Register 2 | WRSR2 | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 43–44 |
| `0x11` | Write Status Register 3 | WRSR3 | SPI 1-0-1; QPI 4-0-4 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 43–44 |
| `0x06` | Write Enable | WREN | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 45 |
| `0x50` | Volatile Status Register Write Enable | VSWREN | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 45–46 |
| `0x04` | Write Disable | WRDI | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 46–47 |
| `0x38` | Enable Quad I/O | EQIO | SPI 1-0-0 | QPI: enters; DTR: not specified | 0 | None | 166 MHz | Pages: 16, 20–21 |
| `0xFF` | Reset Quad I/O | RSTQIO | QPI 4-0-0 | QPI: exits; DTR: not specified | 0 | None | 166 MHz | Pages: 16, 21 |
| `0x66` | Reset Enable | RSTEN | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 19 |
| `0x99` | Reset Memory | RST | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 16, 19 |
| `0xB9` | Enter Power-Down Mode | PD | SPI 1-0-0; QPI 4-0-0 | QPI: yes | 0 | None | 166 MHz | Pages: 18, 47 |
| `0xAB` | Release from Power-Down and Read ID | RPD (text also says RDPD) | SPI 1-0-0/1; QPI 4-0-0/4 | QPI: yes | Release only: 0; read ID: SPI 24, QPI 6 | None | 166 MHz | Pages: 18, 48 |

## Command Notes

| Opcode | Notes |
|---:|---|
| Read timing | **Table D**, SR3 DC[1:0] = `00`, `01`, `10`, `11` respectively; each pair is dummy clocks / maximum MHz: `0x0B` SPI, `0x3B`, `0x6B`: 8/166 for all settings; `0xBB`, `0xE7`: 4/108, 8/166, 4/108, 8/166; `0xEB`: 6/166, 4/108, 8/166, 10/166; `0x0D`, `0xBD`: 6/90, 4/66, 8/90, 10/108; `0xED`: 8/90, 4/66, 6/66, 10/108. `00` is the documented default (page 15). |
| `0xC0` | **Table Q**, P[5:4] = `00`, `01`, `10`, `11`: STR 4/80, 6/108, 8/166, 10/166 clocks/MHz; DTR 4/66, 6/66, 8/80, 10/108. P[1:0] = `00`, `01`, `10`, `11` selects 8, 16, 32, 64 bytes. Reset defaults: four dummy clocks, eight-byte wrap. Page 33 says reprogram dummy clocks after entering QPI before `0x0B`, `0xEB`, or `0x0C`. |
| `0xBB` / `0xEB` / `0xE7` / `0xBD` / `0xED` | M[7:0] is within, not additional to, the specified dummy interval. Continuous read with M[5:4] = `10` omits the next opcode. Exit/reset sequences are `0xFFFF` for 16 clocks on SIO0 (`0xBB`), `0xFF` for eight clocks (`0xEB`/`0xE7`), `0xFF` for 20 clocks (`0xBD`), and `0xFF` for ten clocks (`0xED`); the DTR counts and hex values as printed do not fully specify how the repeated bits are driven (pages 23, 25–27, 29–31). |
| `0xEB` | Page 26's QPI fast-quad section says to issue `0x0B` but describes continuous `0xEB`; the instruction table and `0xC0` section list `0xEB` in QPI. The exact QPI opcode/mode-phase behavior conflicts in the source and needs manufacturer clarification (pages 17, 26, 33). |
| `0x0D` | Page 28 describes QPI data on the falling edge, while table footnote 12 specifies both edges; DTR output timing is therefore internally inconsistent (pages 19, 28–29). |
| `0xE7` | Address A0 must be zero; page 27 later says no restrictions on accessible addresses during continuous operation, without clarifying whether A0 still applies. |
| `0x77` / `0x0C` / `0x0E` | `0x77` sets SPI wrap for `0xEB`, `0xE7`, `0xED`: W4 = 0 enables, W4 = 1 disables (reset default); W[6:5] selects 8/16/32/64 bytes. QPI `0x0C`/`0x0E` wrap is set separately by `0xC0`. Page 32 says 24 dummy bits, while table 5-11 says six dummy clocks and quad data; the dummy-phase lane width is not explicitly stated (pages 18–19, 32–33). |
| `0x90` / `0x92` / `0x94` | Address is respectively `0x000000`, `0xFFFFFF`, `0x000000`; response is manufacturer `0x20`, device `0x17`, not the `0x9F` JEDEC response (pages 34–35). |
| `0x4B` / `0x5A` | `0x4B` returns a factory-programmed 128-bit ID after 32 dummy clocks. `0x5A` takes a three-byte SFDP address and eight dummy clocks (page 36). |
| `0x20` / `0x52` / `0xD8` / `0x60` / `0xC7` | WREN required; protected targets are not erased, and chip erase is ignored if any area is protected. Sector selection uses A23:A12, 32-KiB block A23:A15, 64-KiB block A23:A16; remaining address bits are don't-care. The sector-erase prose says three or four bytes, but the part-specific table and diagram show three (pages 18–19, 36–38). |
| `0x02` / `0x32` | WREN required; program 1–256 whole bytes of previously erased data, with excess wrapping within the 256-byte page; only the last 256 bytes are used if more are sent. Table 5-11 explicitly labels `0x32` 1-1-4, but page 40 says address and data cycles each use two clocks per byte, suggesting quad address; figure 5-36 does not clearly resolve the command/address phase. Do not treat either interpretation as unambiguous (pages 18, 39–41). |
| `0x75` / `0x7A` | One program/sector/block erase may be suspended; chip erase cannot be suspended. Wait 22 µs after suspend before the next command; reads in the suspended area are undefined. Page 41 requires 1000 µs between resume and next suspend, whereas table 6-8 lists minimum 50 µs; this timing conflict is unresolved (pages 41–42, 53). |
| `0x48` / `0x42` / `0x44` | SPI only; WREN required for program/erase. Page 16 describes three 256-byte registers at `0x001000`, `0x002000`, `0x003000` with A7:A0 byte address; page 42 table uses A9:A0 and the feature overview says three 1024-byte registers. Capacity/address range is conflicting. LB1–LB3 permanently lock their corresponding registers when set (pages 2, 15–16, 42–43). |
| `0x01` / `0x31` / `0x11` | One data byte per command per section 5.47; use `0x06` before nonvolatile writes or `0x50` before volatile writes. Table 5-11 footnote 6 says `0x01` can program both SR1 and SR2 but does not specify the second-byte sequence, conflicting with the one-byte description. IOC cannot be cleared in QPI; LB bits are OTP (pages 19, 43–45). |
| `0x38` / `0xFF` | IOC must be set before `0x38`; SIO[3:1] must be high during that SPI command. Entering QPI retains WEL and suspend status but resets wrap length; exiting QPI retains WEL, suspend and wrap settings. QPI commands use four lanes (pages 14, 20–21). |
| `0x66` / `0x99` | Send `0x66` followed by `0x99` in separate chip-select transactions; any intervening instruction cancels reset enable. Reset returns to SPI and clears volatile read parameters, WEL and suspend state. Reset during program/erase aborts it and can corrupt the affected data (pages 12, 19). |
| `0xB9` / `0xAB` | Power-down ignores commands other than release and is ignored while busy. `0xAB` alone releases; with three dummy bytes it reads electronic device ID `0x17`. Three dummy bytes equal 24 SPI or six QPI clocks; it is not the JEDEC ID. Observe TSBR1/TSBR2 after release (pages 47–48, 53). |

## Extraction Notes

- Citations use PDF page numbers, which match the printed page numbers. The complete page-delimited text conversion is [the matching extracted text](../references/Microchip_MC25VF128-128-Mbit-3V-Quad-Peripheral-Interface-Flash-Memory-DataSheet-DS20007141.txt).
- This entry covers the MC25VF128 variants explicitly listed on page 83, not similarly named parts. Revision A gives only a month and year.
- Instruction table footnotes say QPI command bytes take two clocks, ordinary QPI address/data bytes two clocks, and SPI command bytes eight clocks; dual/quad and DTR phases have the command-specific widths and edge behavior listed above (page 19).
- No distinct DPI command interface is documented; dual-I/O SPI is not assumed to be DPI. A DTR capability in the feature list does not imply DTR support for every opcode.
- The source contains internal discrepancies documented above; no undocumented command phases, continuation codes, or frequency limits have been assumed.
