# GigaDevice GD25R128E

## Source

| Field | Value |
|---|---|
| Manufacturer | GigaDevice |
| Part number | GD25R128E |
| Document title | Uniform Sector Dual and Quad Serial Flash GD25R128E DATASHEET |
| Document number | DS-00751 |
| Document revision | 1.0 |
| Publication date | `2020-10-21` |
| Source URL or local filename | [GigaDevice_DS-00751-GD25R128E-Rev1.0.pdf](../references/GigaDevice_DS-00751-GD25R128E-Rev1.0.pdf) |
| Accessed | `2026-11-21T11:35:38-05:00` |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte; 256 blocks of 64 Kbyte, 256-byte pages, and 4-Kbyte sectors (pages 4, 7). |
| Address width | 24-bit address (`A23-A0`), most-significant byte first; address range `000000H-FFFFFFH` (pages 7, 14-16). |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0xC8`; memory type: `0x40`; capacity: `0x18`; full response: `C8 40 18` (pages 16, 27-28). |
| Supply voltage | 2.7 V to 3.6 V; industrial operating temperature -40 C to +85 C (pages 4, 43, 45-46). |
| Supported modes | Standard SPI, Dual SPI, and Quad SPI. QE is permanently `1`, so Quad I/O and Quad page programming are enabled. The datasheet does not document DTR/DDR operation (pages 8, 11-13). |
| Package/temperature variants | Industrial variants: `GD25R128ESIG` SOP8 208 mil, `GD25R128EWIG` WSON8 6x5 mm, and `GD25R128EYIG` WSON8 8x6 mm (pages 48-52). |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x06` | Write Enable | N/A | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated; AC `fC1` applies to commands except `0x03` (pages 17, 46). | Pages: 17 |
| `0x04` | Write Disable | N/A | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 17, 46). | Pages: 17 |
| `0x05` | Read Status Register-1 | RDSR | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | Continuous status output | No separate clock limit stated (pages 17-18, 46). | Pages: 17-18 |
| `0x35` | Read Status Register-2 | RDSR | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | Continuous status output | No separate clock limit stated (pages 17-18, 46). | Pages: 17-18 |
| `0x15` | Read Status Register-3 | RDSR | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | Continuous status output | No separate clock limit stated (pages 17-18, 46). | Pages: 17-18 |
| `0x01` | Write Status Register-1 | WRSR | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 18, 46). | Pages: 18 |
| `0x31` | Write Status Register-2 | WRSR | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 18, 46). | Pages: 18 |
| `0x11` | Write Status Register-3 | WRSR | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 18, 46). | Pages: 18 |
| `0x50` | Write Enable for Volatile Status Register | N/A | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (page 18). | Pages: 18 |
| `0x03` | Read Data Bytes | READ | 1-1-1 | DPI: no; QPI: no; DTR: not documented | 0 | None | Maximum `fR` = 80 MHz (pages 19, 46). | Pages: 19, 46 |
| `0x0B` | Read Data Bytes at Higher Speed | FAST_READ | 1-1-1 | DPI: no; QPI: no; DTR: not documented | 8 | None | Maximum `fC1` = 104 MHz (pages 19-20, 46). | Pages: 19-20, 46 |
| `0x3B` | Dual Output Fast Read | N/A | 1-1-2 | DPI: documented dual-output SPI; QPI: no; DTR: not documented | 8 | None | Maximum `fC1` = 104 MHz (pages 20, 46). | Pages: 20, 46 |
| `0x6B` | Quad Output Fast Read | N/A | 1-1-4 | DPI: no; QPI: not documented as a mode byte; DTR: not documented | 8 | None; QE is permanently `1` | Maximum `fC1` = 104 MHz (pages 21, 46). | Pages: 21, 46 |
| `0xBB` | Dual I/O Fast Read | N/A | 1-2-2 | DPI: documented dual-I/O SPI; QPI: no; DTR: not documented | 4 or 8 depending on DC bit: DC=0 4 cycles, DC=1 8 cycles | Continuous-read byte `M7-M0`; `M5-M4` must not equal `10b` | Maximum `fC1` = 104 MHz (pages 13, 21-22, 46). | Pages: 13, 21-22, 46 |
| `0xEB` | Quad I/O Fast Read | N/A | 1-4-4 | DPI: no; QPI: not documented as a mode byte; DTR: not documented | 6 or 10 depending on DC bit: DC=0 6 cycles, DC=1 10 cycles | Continuous-read byte `M7-M0`; `M5-M4` must not equal `10b`; optional 77H wrap settings | Maximum `fC1` = 104 MHz (pages 13, 22-23, 46). | Pages: 13, 22-23, 46 |
| `0x77` | Set Burst with Wrap | N/A | 1-0-4 | DPI: not documented; QPI: used with `0xEB` quad I/O reads; DTR: not documented | 24 dummy bits = 6 quad-lane clocks, followed by 8 wrap bits | `W6-W4`: W4 enables/disables wrap, W6-W5 select 8/16/32/64-byte length | No separate frequency limit stated (pages 23, 46). | Pages: 23 |
| `0x02` | Page Program | PP | 1-1-1 | DPI: not documented; QPI: no; DTR: not documented | 0 | None | No separate clock limit stated (pages 23-24, 46). | Pages: 23-24 |
| `0x32` | Quad Page Program | N/A | 1-1-4 | DPI: no; QPI: Quad-I/O programming; DTR: not documented | 0 | None; QE is permanently `1` | No separate clock limit stated (pages 24-25, 46). | Pages: 24-25 |
| `0x20` | Sector Erase | SE | 1-1-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 25, 46). | Pages: 25 |
| `0x52` | 32KB Block Erase | BE32 | 1-1-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 25-26, 46). | Pages: 25-26 |
| `0xD8` | 64KB Block Erase | BE64 | 1-1-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 26, 46). | Pages: 26 |
| `0xC7` / `0x60` | Chip Erase | CE | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 26-27, 46). | Pages: 26-27 |
| `0x90` | Read Manufacturer/Device ID | REMS | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 27, 46). | Pages: 27 |
| `0x9F` | Read Identification | RDID | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 27-28, 46). | Pages: 27-28 |
| `0x4B` | Read Unique ID | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 8 | None | No separate clock limit stated (pages 28, 46). | Pages: 28 |
| `0x44` | Erase Security Registers | N/A | 1-1-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 29, 46). | Pages: 29 |
| `0x42` | Program Security Registers | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | No separate clock limit stated (pages 29-30, 46). | Pages: 29-30 |
| `0x48` | Read Security Registers | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 8 | None | Maximum `fC1` = 104 MHz (pages 30, 46). | Pages: 30 |
| `0x66` / `0x99` | Enable Reset / Reset | N/A | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | Reset latency: 30 us except reset after erase, 12 ms (pages 31, 46). | Pages: 31 |
| `0x75` | Program/Erase Suspend | PES | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | Suspend acceptance requires SUS1/SUS2=0 and WIP=1 (page 31). | Pages: 31 |
| `0x7A` | Program/Erase Resume | PER | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | Resume after suspend; no separate clock limit stated (pages 32, 46). | Pages: 32 |
| `0xB9` | Deep Power-Down | DP | 1-0-0 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | None | Entry delay `tDP` = 3 us maximum (pages 32, 46). | Pages: 32 |
| `0xAB` | Release from Deep Power-Down and Read Device ID | RDI | 1-0-1 | DPI: not documented; QPI: not documented; DTR: not documented | 3 dummy bytes for ID read | None | Release delays `tRES1/tRES2` = 20 us maximum (pages 33, 46). | Pages: 33 |
| `0x5A` | Read Serial Flash Discoverable Parameter | SFDP | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 8 | None | No separate clock limit stated (pages 33-34). | Pages: 33-34 |
| `0x???` | RPMC Write Root Key Register | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | OP1 payload mode; exact OP1 opcode is not printed in the datasheet | Counter addresses `00H-03H`; root-key write timing 3-5.5 ms (pages 35-37, 46). | Pages: 35-37 |
| `0x???` | RPMC Update HMAC Key Register | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | OP1 payload mode; exact OP1 opcode is not printed in the datasheet | Counter addresses `00H-03H`; timing typically 120 us (pages 35, 37-38, 47). | Pages: 35, 37-38 |
| `0x???` | RPMC Increment Monotonic Counter | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | OP1 payload mode; exact OP1 opcode is not printed in the datasheet | Counter addresses `00H-03H`; timing 20-300 ms (pages 35, 38-39, 47). | Pages: 35, 38-39 |
| `0x???` | RPMC Request Monotonic Counter | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 0 | OP1 payload mode; exact OP1 opcode is not printed in the datasheet | Counter addresses `00H-03H`; timing 100-1200 us (pages 35, 39-40, 47). | Pages: 35, 39-40 |
| `0x???` | RPMC Read Data | N/A | 1-1-1 | DPI: not documented; QPI: not documented; DTR: not documented | 8 | OP2 read mode; exact OP2 opcode is not printed in the datasheet | OP2 delay is the same as Fast Read delay (pages 35, 40-41). | Pages: 35, 40-41 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x9F` | JEDEC identification returns manufacturer `0xC8`, memory type `0x40`, and capacity `0x18`, for full response `C8 40 18` (pages 16, 27-28). |
| `0x90` | Manufacturer/device ID response is manufacturer `0xC8` and device ID `0x17`; it is separate from the `0x9F` response (pages 16, 27). |
| `0xAB` | Device ID returned by the combined release/device-ID command is `0x17` (page 16). |
| `0xBB` | Mode byte is required, and `M5-M4` must not equal `10b`. The DC table counts from the end of address to data: 4 cycles at DC=0 and 8 at DC=1, including the 4 mode-byte cycles (pages 13, 21-22). |
| `0xEB` | Mode byte is required, and `M5-M4` must not equal `10b`. The DC table counts from the end of address to data: 6 cycles at DC=0 and 10 at DC=1, including the 2 mode-byte cycles (pages 13, 22-23). |
| `0x11` / `0x15` | SR3 bit 0 is DC, nonvolatile and default 0. `0x11` writes one SR3 byte; `0x15` reads SR3 (pages 11, 13, 18). |
| `0x4B` | The required address is `000000H`, followed by one dummy byte and a 128-bit unique ID (page 28). |
| `0x77` | Wrap-around is enabled when W4=0 and disabled by default at W4=1; W6-W5 select 8/16/32/64-byte wrap lengths (pages 23). |
| `0x66` / `0x99` | Reset requires `0x66` followed by `0x99` with CS# high between commands. Reset takes approximately 30 us normally or 12 ms after erase (pages 31, 46). |
| `0x75` / `0x7A` | Suspend and resume apply to page program and sector/block erase. `0x75` sets SUS1 or SUS2 and `0x7A` clears it (pages 31-32). |
| `0x44` / `0x42` / `0x48` | Three 1024-byte security registers exist; each register has OTP lock bits LB1-LB3. The lock bits make the corresponding register permanently read-only (pages 11-12, 29-30). |
| `0x???` | The RPMC section defines OP1 and OP2 as generic phase names and lists payload fields, but does not print a hex opcode for OP1 or OP2 in the supplied datasheet text. Their opcodes remain unverified and must not be inferred. |

## Extraction Notes

- Source conversion is complete: all 54 PDF pages were converted to [GigaDevice_DS-00751-GD25R128E-Rev1.0.txt](../references/GigaDevice_DS-00751-GD25R128E-Rev1.0.txt) with PDF-page markers.
- PDF page citations above use the datasheet's displayed page numbers; the PDF has 54 indexed pages and the displayed numbering matches those sections.
- The manufacturer states that the QE bit is permanently 1 and cannot be changed.
- DTR/DDR support is not documented. The datasheet documents Dual SPI and Quad SPI command lane usage, not a separate DTR/DDR mode.
- The datasheet's RPMC section identifies OP1 and OP2 but does not provide hexadecimal opcode values for them in the extracted text/table. Those two values are marked `0x???` rather than inferred.
- The `0xAB` command has a release-only form and a 3-dummy-byte device-ID form. The 3-dummy-byte form returns device ID `0x17`.
- Dummy-cycle values for `0xBB` and `0xEB` are measured between the end of address and the start of data (page 13), including the mode-byte transfer. The `0xEB` prose specifies the mode byte plus four dummy clocks at the default setting (page 22).
