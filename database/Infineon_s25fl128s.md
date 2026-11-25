# Infineon S25FL128S

## Source

| Field | Value |
|---|---|
| Manufacturer | Infineon |
| Part number | S25FL128S |
| Document title | 128 Mb (16 MB)/256 Mb (32 MB) FL-S Flash SPI Multi-I/O, 3.0 V |
| Document number | 001-98283 |
| Document revision | *T |
| Publication date | 2025-04-21 |
| Source URL or local filename | [Infineon-s25fl128s-s25fl256s-128-mb-16-mb-256-mb-32-mb-fl-s-flash-spi-multi-io-3-v-datasheet-en.pdf](../references/Infineon-s25fl128s-s25fl256s-128-mb-16-mb-256-mb-32-mb-fl-s-flash-spi-multi-io-3-v-datasheet-en.pdf) |
| Accessed | 2026-11-16T22:30:26-05:00 |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24-bit byte addressing for the S25FL128S main array; the family also supports 32-bit extended-address mode, but the S25FL128S effectively ignores bits 31-24 because the main flash array only needs 24 bits of address (`Extended address`, page 47). |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0x01`; memory type: not documented as a 3-byte JEDEC memory-type byte in this family datasheet; capacity: not documented as a separate 3-byte capacity byte in the `0x9F` response; full response: the `0x9F` command returns the vendor ID/ID-CFI sequence beginning with `0x01`, followed by the device-identification/CFI information defined in the ID-CFI address space (`Read Identification`, pages 75-77). The family-specific device IDs are `0x17` for S25FL128S and `0x18` for S25FL256S, read via `0x90`/`0xAB` as separate device-signature commands. |
| Supply voltage | Core supply `VCC = 2.7 V to 3.6 V`; I/O supply `VIO = 1.65 V to 3.6 V`; DDR read limits are specified for `VIO = VCC = 3.0 V to 3.6 V` (`Performance summary`, pages 1-3). |
| Supported modes | Standard SPI, read/fast read, dual-output, dual-I/O, quad-output, quad-I/O, DDR Fast Read, DDR Dual I/O, DDR Quad I/O, 24-bit and 32-bit extended-address mode, and AutoBoot. SPI modes 0 and 3 are supported. The family does not define a separate dedicated QPI-mode entry command; quad read functionality is enabled through the read commands and configuration bits. |
| Package/temperature variants | Industrial (`-40°C to +85°C`), Industrial Plus (`-40°C to +105°C`), and AEC-Q100 grade 3, grade 2, and grade 1 (`-40°C to +85°C`, `-40°C to +105°C`, and `-40°C to +125°C`); package options include SOIC, WSON/DFN, and FBGA (`Features`, page 2). |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x03` | Read | READ | 1-1-1 | DPI: not documented; QPI: no dedicated QPI mode; DTR: not documented | 0 | None | Max 50 MHz; the family also specifies a 66 MHz reduced-I/O-voltage read limit for `VIO = 1.65 V to 2.7 V` (`Table 2`, page 3) | Pages: 3, 47, 68-69 |
| `0x0B` | Fast Read | FAST_READ | 1-1-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 or 8 depending on the latency code (LC) in the Configuration Register | None | Max 133 MHz; with lower I/O voltage (`VIO = 1.65 V to 2.7 V`) the limit is 66 MHz (`Table 1` and `Table 2`, page 3) | Pages: 3, 91-92 |
| `0x3B` | Dual Output Read | DOR | 1-1-2 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 or 8 depending on frequency/latency code | None | Max 104 MHz (`Table 1`, page 3) | Pages: 3, 92-94 |
| `0x6B` | Quad Output Read | QOR | 1-1-4 | DPI: not documented; QPI: supported through the quad-read command set with the `QUAD` bit enabled; DTR: not documented | 0 or 8 depending on frequency/latency code | None; the `QUAD` configuration bit must be set | Max 104 MHz (`Table 1`, page 3) | Pages: 3, 93-95 |
| `0xBB` | Dual I/O Read | DIOR | 1-2-2 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | Depends on LC; in Enhanced High Performance mode, four mode-bit cycles follow the address before latency/data | Upper nibble `Axh` keeps the device in continuous dual-I/O high-performance read mode; lower nibble is “don’t care” | Max 104 MHz (`Table 1`, page 3) | Pages: 3, 95-100 |
| `0xEB` | Quad I/O Read | QIOR | 1-4-4 | DPI: not documented; QPI: supported through the quad I/O read command set with the `QUAD` bit enabled; DTR: not documented | Depends on LC; in enhanced high-performance read mode the address is followed by mode bits and a latency period before data | Upper nibble `Axh` keeps the device in continuous quad-I/O high-performance read mode; other values release it after the next `CS#` high | Max 104 MHz (`Table 1`, page 3) | Pages: 3, 100-104 |
| `0x0D` | DDR Fast Read | DDRFR | 1-1-1 (DDR) | DPI: not documented; QPI: not a dedicated mode; DTR: not documented; DDR is supported via the DDR read command set | Depends on LC and EHPLC timing; address is followed by the required latency window before data | Command-specific mode-bit patterns are used to keep the device in continuous DDR read mode; complementary nibble patterns are used in the EHPLC sequence | Max 80 MHz (`Table 3`, page 3) | Pages: 3, 103-104, 6035-6089 |
| `0xBD` | DDR Dual I/O Read | DDRDIOR | 1-2-2 (DDR) | DPI: not documented; QPI: not a dedicated mode; DTR: not documented; DDR supported | Depends on LC/EHPLC; mode bits are part of the internal latency window | Continuous DDR read mode follows the documented mode-bit rules for the dual I/O DDR sequence | Max 80 MHz (`Table 3`, page 3) | Pages: 3, 6035-6089 |
| `0xED` | DDR Quad I/O Read | DDRQIOR | 1-4-4 (DDR) | DPI: not documented; QPI: not a dedicated mode; DTR: not documented; DDR supported | Depends on LC/EHPLC; address plus optional mode bits precede the latency/data phase | Continuous DDR read mode follows the documented mode-bit rules for the quad I/O DDR sequence | Max 80 MHz (`Table 3`, page 3) | Pages: 3, 6035-6089 |
| `0x02` | Page Program | PP | 1-1-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Program throughput is a device capability, not a per-command clock limit; `WRITE ENABLE` and status monitoring still apply (`Table 4`, page 3; command set summary, pages 72-73) | Pages: 3, 72-73 |
| `0x32` | Quad Page Program | QPP | 1-1-4 | DPI: not documented; QPI: supported through the quad page-program command set; DTR: not documented | 0 | None; the `QUAD` configuration bit must be set | Max 80 MHz (`Table 48`, pages 72-73) | Pages: 72-73 |
| `0x20` | 4-KB Parameter Sector Erase | P4E | 1-1-0 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Erase timing and status monitoring follow the standard program/erase sequence; no independent frequency limit is stated in the command table | Pages: 72-73 |
| `0xD8` | 64-KB or 256-KB Erase | SE | 1-1-0 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Erase timing and status monitoring follow the standard program/erase sequence; no independent frequency limit is stated in the command table | Pages: 72-73 |
| `0x06` | Write Enable | WREN | 1-0-0 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | No separate command-rate ceiling is stated; required before program/erase/register writes | Pages: 72-73 |
| `0x04` | Write Disable | WRDI | 1-0-0 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | No separate command-rate ceiling is stated | Pages: 72-73 |
| `0x05` | Read Status Register-1 | RDSR1 | 1-0-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 48`, pages 72-73) | Pages: 72-73, 79-80 |
| `0x07` | Read Status Register-2 | RDSR2 | 1-0-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 48`, pages 72-73) | Pages: 72-73 |
| `0x35` | Read Configuration Register-1 | RDCR | 1-0-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 48`, pages 72-73) | Pages: 72-73 |
| `0x90` | Read Electronic Manufacturer ID / Device ID | READ_ID | 1-1-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 49`, page 76) | Pages: 75-77 |
| `0x9F` | Read ID (JEDEC Manufacturer ID and JEDEC CFI) | RDID | 1-0-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 48`, page 72; `Read Identification`, page 77) | Pages: 72, 77-78 |
| `0xAB` | Read Electronic Signature | RES | 1-0-1 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 3 dummy bytes | None | Max 50 MHz (`Read Electronic Signature`, page 78) | Pages: 78 |
| `0xF0` | Software Reset | RESET | 1-0-0 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 48`, page 74) | Pages: 74 |
| `0xFF` | Mode Bit Reset | MBR | 1-0-0 | DPI: not documented; QPI: not a dedicated mode; DTR: not documented | 0 | None | Max 133 MHz (`Table 48`, page 74) | Pages: 74 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x90` | `READ_ID` is the manufacturer/device ID command. It returns the manufacturer ID `0x01` and the device ID `0x17` for S25FL128S or `0x18` for S25FL256S after a 24-bit address of `000000h` or `000001h`. The output toggles between address `000000h` and `000001h` until `CS#` goes high (`READ_ID`, pages 75-77; `Table 49`, page 76). |
| `0x9F` | `RDID` is a separate command from `0x90` and is described as the “Read ID (JEDEC Manufacturer ID and JEDEC CFI)” command. The datasheet explicitly states the response is the ID-CFI sequence beginning with the JEDEC manufacturer ID `0x01`; it does not present a simple 3-byte `manufacturer-type-capacity` tuple like some other SPI flash families (`Read Identification`, pages 75-77). |
| `0xAB` | `RES` is the legacy Electronic Signature read and is not recommended for new software. The datasheet says `RES` returns a single electronic signature byte, and the device ID table shows `0x17` for S25FL128S and `0x18` for S25FL256S (`RES values`, page 78). |
| `0x0B` / `0x3B` / `0x6B` | The product family uses command-specific latency codes (LC) in the Configuration Register to set the dummy-cycle count for the read commands. The datasheet states the dummy count is a function of SCK frequency and the selected latency code (`Fast Read`, pages 91-92; `Dual Output Read`, pages 92-94; `Quad Output Read`, pages 93-95). |
| `0xBB` / `0xEB` | Dual and quad I/O reads can enter continuous high-performance mode using the upper nibble `Axh` in the mode bits. Any other mode-bit pattern releases the device from enhanced high-performance read mode when `CS#` next rises (`Dual I/O Read`, pages 95-100; `Quad I/O Read`, pages 100-104). |
| `0x0D` / `0xBD` / `0xED` | DDR read commands transfer address and data on both edges of SCK. The maximum DDR read frequency is 80 MHz, and the datasheet uses the EHPLC mode-bit pattern to keep the device in continuous DDR-read mode (`DDR Fast Read`, pages 6035-6089). |
| `0x32` / `0x38` / `0xFF` | The family uses the `QUAD` configuration bit for quad page-program and quad-read features. The `Mode Bit Reset` command (`0xFF`) resets the high-performance continuous-read mode and returns the device to the normal state (`Table 48`, page 74; `Quad I/O Read`, pages 100-104). |
| `0xF0` | The software reset command is `0xF0`, distinct from the `0x90` manufacturer/device ID command and `0x9F` JEDEC ID command. The datasheet lists both as separate informational commands in the command summary (`Table 48`, pages 72-74). |

## Extraction Notes

- This datasheet covers both the S25FL128S and S25FL256S; the S25FL128S-specific device ID in the `0x90` / `0xAB` tables is `0x17`, and the S25FL256S value is `0x18`.
- The `0x9F` command is not described here as a simple 3-byte JEDEC memory-type/capacity tuple; the datasheet states that `0x9F` returns the ID-CFI sequence beginning with the JEDEC manufacturer ID `0x01`, with device-specific information following (`Read Identification`, pages 75-77).
- The product family supports 24-bit legacy addressing by default and 32-bit extended-address mode. For the S25FL128S specifically, the device effectively ignores bits 31-24 of any address because the main array uses 24-bit addressing (`Extended address`, page 47).
- The family supports DDR read operation (`0x0D`, `0xBD`, `0xED`) but does not present the modes as a dedicated QPI/DTR mode switch; the command set and configuration bits determine the active read mode.
- The PDF contains searchable page-numbered text, and the citations above match the extracted page numbers in the supplied document. 
