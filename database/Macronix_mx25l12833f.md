# Macronix MX25L12833F

## Source

| Field | Value |
|---|---|
| Manufacturer | Macronix |
| Part number | MX25L12833F |
| Document title | MX25L12833F, 3V, 128Mb, x1/x2/x4 CMOS MXSMIO (Serial Multi I/O) Flash Memory |
| Document number | PM2517 |
| Document revision | 1.0 |
| Publication date | 2017-10-17 |
| Source URL or local filename | [Macronix_MX25L12833F, 3V, 128Mb, v1.0.pdf](../references/Macronix_MX25L12833F, 3V, 128Mb, v1.0.pdf) |
| Accessed | 2026-11-15T19:45:31-05:00 |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 128 Mbit / 16 Mbyte |
| Address width | 24-bit (`A23-A0`) |
| JEDEC ID (`0x9F`) | Manufacturer ID: `0xC2`; memory type: `0x20`; capacity: `0x18`; full response: `C2 20 18` (Table 6 / pages 25, 31-32). |
| Supply voltage | 2.7 V to 3.6 V; the datasheet describes the part as a 3V Flash memory and names the 3.0-3.6 V range in the read-performance table. |
| Supported modes | SPI mode 0 and mode 3; single I/O, dual I/O, and quad I/O; QPI mode is available via `0x35` (`EQIO`) and exits via `0xF5` (`RSTQIO`). DPI and DTR are not documented in this datasheet. |
| Package/temperature variants | 8-pin SOP (200 mil), 16-pin SOP (300 mil), 8-land WSON (6x5 mm), and 8-land WSON (8x6 mm). The datasheet does not separate a part-specific temperature-grade table in the supplied file. |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
|---:|---|---|---|---|---:|---|---|---|
| `0x00` | No Operation | NOP | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | This command only terminates `RSTEN`; it does not affect other commands. | Pages: 15-16, 68 |
| `0x03` | Read Data | READ | 1-1-1 | QPI: supported after `0x35`; DPI/DTR: not documented | 0 | None | Datasheet feature list states up to 133 MHz for all protocols; exact `READ` limit is not separately stated. | Pages: 15-16, 21-22, 37-38 |
| `0x0B` | Fast Read | FAST_READ | 1-1-1 | QPI: supported after `0x35`; DPI/DTR: not documented | 8 | None | Read-performance table gives 104 MHz at 8 dummy cycles and 133 MHz at 10 dummy cycles; the `R` note indicates the 3.0-3.6 V range. | Pages: 15-16, 32, 38-39 |
| `0xBB` | 2 x I/O Read | 2READ | 1-2-2 | QPI: supported after `0x35`; DPI/DTR: not documented | 4 | None | Read-performance table lists 104 MHz at 4 dummy cycles and 104 MHz at 6 dummy cycles; upper limit remains 133 MHz for the family table. | Pages: 15-16, 32, 40 |
| `0x3B` | 1I/2O Read | DREAD | 1-1-2 | QPI: supported after `0x35`; DPI/DTR: not documented | 8 | None | Read-performance table lists 104 MHz at 8 dummy cycles; 133 MHz is the top-end family value for the 10-cycle row. | Pages: 15-16, 32, 39 |
| `0x6B` | 1I/4O Read | QREAD | 1-1-4 | QPI: supported after `0x35`; DPI/DTR: not documented | 8 | None | Read-performance table lists 84 MHz at 6 dummy cycles and 104 MHz at 8 dummy cycles; 133 MHz is the top-end family value for 10-cycle reads. | Pages: 15-16, 32, 41-42 |
| `0xEB` | 4 x I/O Read | 4READ | 1-4-4 | QPI: supported after `0x35`; DPI/DTR: not documented | 6 | None | Read-performance table lists 84 MHz at 4 dummy cycles and 104 MHz at 8 dummy cycles; 133 MHz is the top-end family value for the 10-cycle row. | Pages: 15-16, 32, 42-45 |
| `0x02` | Page Program | PP | 1-1-1 | QPI: supported in QPI mode after `0x35`; DPI/DTR: not documented | 0 | None | Write timing and WEL/BUSY rules apply; exact maximum clock is not separately stated in the same table. | Pages: 15-16, 52-53 |
| `0x38` | Quad Page Program | 4PP | 1-4-4 | QPI: not separately documented in the command table; DPI/DTR: not documented | 0 | None | The datasheet states a quad input/output page program is available; page and protection rules apply. | Pages: 15-16, 54 |
| `0x20` | Sector Erase | SE | 1-1-0 | QPI: supported after `0x35`; DPI/DTR: not documented | 0 | None | Erase timings and WEL/BUSY rules apply; no separate frequency table is given for erase commands. | Pages: 15-16, 48 |
| `0x52` | Block Erase (32 KB) | BE32K | 1-1-0 | QPI: supported after `0x35`; DPI/DTR: not documented | 0 | None | Erase timings and WEL/BUSY rules apply; no separate frequency table is given for erase commands. | Pages: 15-16, 49 |
| `0xD8` | Block Erase (64 KB) | BE | 1-1-0 | QPI: supported after `0x35`; DPI/DTR: not documented | 0 | None | Erase timings and WEL/BUSY rules apply; no separate frequency table is given for erase commands. | Pages: 15-16, 50 |
| `0xC7` | Chip Erase | CE | 1-0-0 | QPI: supported after `0x35`; DPI/DTR: not documented | 0 | None | Erase timings and WEL/BUSY rules apply; no separate frequency table is given for erase commands. | Pages: 15-16, 51 |
| `0x06` | Write Enable | WREN | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Required before PP/4PP/SE/BE/CE/WRSR and the protection-register write commands. | Pages: 15-18 |
| `0x04` | Write Disable | WRDI | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | No dedicated frequency limit stated. | Pages: 15-20 |
| `0x68` | Write Protection Selection | WPSEL | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | OTP selection bit; once set to `1`, BP mode is disabled and individual-sector protection is enabled. | Pages: 15-16, 58-60 |
| `0x35` | Enable QPI Mode | EQIO | 1-0-0 | QPI: command itself enables the QPI interface; DPI/DTR: not documented | 0 | None | QPI mode is reset with `0xF5` (`RSTQIO`). | Pages: 14-15, 35-36 |
| `0xF5` | Reset QPI Mode | RSTQIO | 1-0-0 | QPI: command itself resets the QPI-mode interface; DPI/DTR: not documented | 0 | None | Returns from 4-I/O QPI mode to 1-I/O SPI mode. | Pages: 14-15, 35-36 |
| `0x75` / `0xB0` | Program/Erase Suspend | PGM/ERS Suspend | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | The datasheet lists both `0x75` and `0xB0` as suspend opcodes; after suspend, only read/resume/reset commands are accepted. | Pages: 15-16, 66-68 |
| `0x7A` / `0x30` | Program/Erase Resume | PGM/ERS Resume | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Resume is issued as `0x7A` or `0x30`; WREN is not required. | Pages: 15-16, 68 |
| `0xB9` | Deep Power-down | DP | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | After CS# high, the device waits `tDP` before entering deep power-down; all commands except `RDP` are ignored. | Pages: 15-16, 55 |
| `0xAB` | Release from Deep Power-down / Read Electronic Signature | RDP / RES | 1-0-0 / 1-0-1 | QPI: supported for `RDP`; `RES` is legacy read of the 8-bit electronic signature; DPI/DTR: not documented | 0 | None | `0xAB` is overloaded: `RDP` exits deep power-down; `RES` reads the legacy device signature and is not recommended for new designs. | Pages: 15-16, 22-25, 55 |
| `0x9F` | Read ID | RDID | 1-0-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | `RDID` returns 3 bytes: manufacturer ID `0xC2`, memory type `0x20`, capacity `0x18`. | Pages: 15-16, 21-25 |
| `0x90` | Read Electronic Manufacturer & Device ID | REMS | 1-1-1 | QPI: not documented; DPI/DTR: not documented | 16 clock cycles of dummy bytes (2 bytes) | None | Manufacturer ID `0xC2` and device ID `0x17`; address `0x00` outputs manufacturer first; address `0x01` outputs device first. | Pages: 15-16, 24-25 |
| `0xAF` | QPI ID Read | QPIID | 1-0-1 | QPI: explicitly the QPI-only ID read; DPI/DTR: not documented | 0 | None | Returns manufacturer ID `0xC2`, memory type `0x20`, and memory density `0x18`. | Pages: 15-16, 25 |
| `0x5A` | Read SFDP Mode | RDSFDP | 1-1-1 | QPI: supported after `0x35`; DPI/DTR: not documented | 1 dummy byte on SI | None | The command takes a 24-bit address and one dummy byte before data output. | Pages: 15-16, 70 |
| `0x05` | Read Status Register | RDSR | 1-0-1 | QPI: supported; DPI/DTR: not documented | 0 | None | Read at any time; status bits reflect program/erase status. | Pages: 15-17, 26-30 |
| `0x15` | Read Configuration Register | RDCR | 1-0-1 | QPI: supported; DPI/DTR: not documented | 0 | None | Read at any time; configuration bits reflect dummy-cycle drive-strength and protection mode defaults. | Pages: 15-17, 27-31 |
| `0x01` | Write Status Register / Configuration Register | WRSR | 1-0-1 | QPI: supported; DPI/DTR: not documented | 0 | None | WREN required before execution; WIP polls while the status register cycle is in progress. | Pages: 15-17, 33-35 |
| `0x2B` | Read Security Register | RDSCUR | 1-0-1 | QPI: supported; DPI/DTR: not documented | 0 | None | Reads the security register bits; can be read continuously while a write is in progress. | Pages: 15-17, 56-57 |
| `0x2F` | Write Security Register | WRSCUR | 1-0-1 | QPI: supported; DPI/DTR: not documented | 0 | None | Requires WREN; can set the LDSO bit to lock the first secured OTP area. | Pages: 15-17, 56-57 |
| `0xC0` | Set Burst Length | SBL | 1-0-1 | QPI: supported; DPI/DTR: not documented | 0 | None | Burst-read length setting is supported by the command set; exact length semantics are outside the supplied summary table. | Pages: 15-16 |
| `0xB1` | Enter Secured OTP | ENSO | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Accesses the additional 8K-bit secured OTP region; after lock-down, only read-related commands remain valid. | Pages: 15-16, 56 |
| `0xC1` | Exit Secured OTP | EXSO | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Returns the device to normal array access after secured-OTP mode. | Pages: 15-16, 56 |
| `0x2C` | Write Lock Register | WRLR | 1-0-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | Programs the 16-bit lock register; requires WREN before execution. | Pages: 15-16, 61-62 |
| `0x2D` | Read Lock Register | RDLR | 1-0-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | Reads the lock register. | Pages: 15-16, 61-62 |
| `0xE3` | SPB Bit Program | WRSPB | 1-4-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | Programs the solid-protection bit for a selected 4 KB sector or 64 KB block; requires WREN. | Pages: 15-16, 62-63 |
| `0xE4` | All SPB Bit Erase | ESSPB | 1-0-0 | QPI: not documented; DPI/DTR: not documented | 0 | None | Clears all SPB bits to `0`; requires WREN. | Pages: 15-16, 62-63 |
| `0xE2` | Read SPB Status | RDSPB | 1-4-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | Returns the SPB status for the selected address range. | Pages: 15-16, 62-63 |
| `0xE1` | Write DPB Register | WRDPB | 1-4-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | Writes the dynamic protection bit for a selected sector/block; requires WREN. | Pages: 15-16, 64-65 |
| `0xE0` | Read DPB Register | RDDPB | 1-4-1 | QPI: not documented; DPI/DTR: not documented | 0 | None | Returns the DPB status for the selected address range. | Pages: 15-16, 64-65 |
| `0x7E` | Gang Block Lock | GBLK | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Globally sets all DPB bits to `1` when `WPSEL = 1`; requires WREN. | Pages: 15-16, 65-66 |
| `0x98` | Gang Block Unlock | GBULK | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Globally clears all DPB bits to `0` when `WPSEL = 1`; requires WREN. | Pages: 15-16, 65-66 |
| `0x66` | Reset Enable | RSTEN | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Must precede `0x99` (`RST`). | Pages: 15-16, 68-71 |
| `0x99` | Software Reset | RST | 1-0-0 | QPI: supported; DPI/DTR: not documented | 0 | None | Must follow `0x66`; if another command is issued between them, reset is ignored. | Pages: 15-16, 68-71 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x35` | QPI mode is enabled with the `EQIO` command; the datasheet explicitly states the QPI mode is a 4-I/O interface and that `0xF5` (`RSTQIO`) returns the device to SPI mode. |
| `0x9F` | `RDID` is the manufacturer-preferred identification path; the datasheet notes the older `RES` command (`0xAB`) is not recommended for new designs. |
| `0x90` | `REMS` requires two dummy bytes and one address byte; `A7-A0 = 0x00` outputs manufacturer ID first, while `A7-A0 = 0x01` outputs device ID first. |
| `0x05`, `0x15` | `RDSR`/`RDCR` may be read at any time, including while writes are in progress; the WIP bit should be checked before issuing a new data-changing instruction. |
| `0x01` | The datasheet calls the command `WRSR` and explicitly states that the CS# must go high exactly on the 8-bit or 16-bit data boundary; otherwise the instruction is rejected. |
| `0x0B`, `0x3B`, `0x6B`, `0xBB`, `0xEB` | These read commands use the datasheet's dummy-cycle table and can be configured as SPI or QPI reads depending on mode; the part does not document DTR mode. |
| `0x66`/`0x99` | The reset sequence is `RSTEN` followed by `RST`; any other command between them causes the reset to be ignored. |

## Extraction Notes

- The supplied PDF included searchable text and page-number metadata in the extracted output; the page citations above match the document's numbered pages.
- The datasheet explicitly states that the part supports single, dual, and quad I/O, as well as QPI mode; the document does not document DPI or DTR support.
- The default `JEDEC` response is `C2 20 18` for `0x9F`; the legacy `RES` response is `0x17`, and `REMS` with address `0x00` returns `C2 17` in manufacturer/device order.
- A searchable text conversion was saved alongside the PDF at [Macronix_MX25L12833F, 3V, 128Mb, v1.0.txt](../references/Macronix_MX25L12833F, 3V, 128Mb, v1.0.txt).
