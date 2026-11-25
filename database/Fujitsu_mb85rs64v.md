# Fujitsu MB85RS64V

## Source

| Field | Value |
|---|---|
| Manufacturer | Fujitsu Semiconductor |
| Part number | MB85RS64V |
| Document number | DS501-00015-4v0-E |
| Document revision | 4v0 |
| Publication date | 2013-09 |
| Source URL or local filename | [Fujitsu-MB85RS64V-DS501-00015-4v0-E.pdf](../references/Fujitsu-MB85RS64V-DS501-00015-4v0-E.pdf) |
| Accessed | 2026-10-31T15:30:15-04:00 |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 64 Kbit |
| Address width | 16 bits; 8192 bytes = addresses `0x0000` through `0x1FFF` |
| JEDEC ID (`0x9F`) | Four-byte RDID response `0x04 0x7F 0x03 0x02`: manufacturer ID `0x04`, continuation code `0x7F`, product ID byte 1 `0x03`, product ID byte 2 `0x02` (page 10). |
| Supply voltage | 3.0-5.5 V |
| Supported modes | SPI mode 0 and mode 3; Hold; single-lane SPI only |
| Package/temperature variants | Datasheet variants not extracted in the supplied review context |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
| ---: | --- | --- | --- | --- | ---: | --- | --- | --- |
| `0x06` | Write Enable | WREN | 1-0-0 | DPI: no; QPI: no; DTR: no | 0 | No | 0-20 MHz | Pages: 6-7 |
| `0x04` | Write Disable | WRDI | 1-0-0 | DPI: no; QPI: no; DTR: no | 0 | No | 0-20 MHz | Pages: 6-7 |
| `0x05` | Read Status Register | RDSR | 1-0-1 | DPI: no; QPI: no; DTR: no | 0 | No | 0-20 MHz | Pages: 7-8 |
| `0x01` | Write Status Register | WRSR | 1-0-1 | DPI: no; QPI: no; DTR: no | 0 | No | 0-20 MHz | Pages: 7-8 |
| `0x03` | Read Memory Data | READ | 1-1-1 | DPI: no; QPI: no; DTR: no | 0 | No mode byte | 0-20 MHz | Pages: 8-9 |
| `0x02` | Write Memory Data | WRITE | 1-1-1 | DPI: no; QPI: no; DTR: no | 0 | No mode byte | 0-20 MHz | Pages: 8-9 |
| `0x9F` | Read Device ID | RDID | 1-0-1 | DPI: no; QPI: no; DTR: no | 0 | No | 0-20 MHz | Pages: 9-10 |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x06` | Sets the write-enable latch (WEL). Required before WRSR and WRITE. No address or data phase. |
| `0x04` | Clears the write-enable latch. No address or data phase. |
| `0x05` | Status register is read continuously while CS remains asserted. WPEN is bit 7, SPARE is bits 6:4, BP1/BP0 are bits 3:2, and WEL is bit 1. |
| `0x01` | Requires WREN. WPEN, WP, and WEL determine status-register protection behavior. WEL is cleared when CS rises after WRSR. |
| `0x03` | Address bits 15-13 are invalid; bits 12-0 are significant. The address increments automatically and rolls over after `0x1FFF`. CS rising terminates the command. |
| `0x02` | Requires WREN. Address bits 15-13 are invalid; bits 12-0 are significant. The address increments automatically and rolls over after `0x1FFF`. CS rising terminates the command and clears WEL. |
| `0x9F` | Returns the four-byte ID response detailed under Part Details. |

## Timing and Interface Notes

| Field | Value |
|---|---|
| Clock polarity and phase | SPI mode 0 (`CPOL=0`, `CPHA=0`) and SPI mode 3 (`CPOL=1`, `CPHA=1`) |
| Maximum SCLK | 20 MHz |
| SCK high time | Minimum 25 ns |
| SCK low time | Minimum 25 ns |
| CS setup/hold | Minimum 10 ns |
| Data setup/hold | Minimum 5 ns |
| CS deselect time | Minimum 60 ns |
| SI sampling | Rising SCK edges |
| SO changes | Falling SCK edges |
| Hold behavior | HOLD can interrupt a command while CS remains low. In HOLD, SI/SCK are ignored and SO is high impedance for reads. CS rising while HOLD is active aborts the command. |
| Power sequencing | Datasheet specifies power-up/down timing, including minimum 400 ns CS hold on power-off and voltage-dependent values. |

## Protection Notes

- WPEN, BP1, and BP0 define status-register and memory-block protection behavior.
- WP is an external pin signal and, together with WPEN and WEL, controls protection.
- WEL is cleared on power-up, WRDI, CS rising after WRSR, and CS rising after WRITE.
- Bits 15-13 of each 16-bit READ or WRITE address are not valid address bits.
- The datasheet does not document erase, page-program, dual-SPI, quad-SPI, or continuous-read commands for this part.

## Extraction Notes

- This entry is based on the supplied MB85RS64V datasheet and the prior workspace review summary; page references list the PDF/displayed pages identified by that supplied context.
- Exact status-register tables and timing-page values should be treated as implementation inputs that require direct PDF verification when a database entry is expanded beyond the review summary.
- No database entry existed before this file was created.
- No assumption is made that opcode or common flash tables from another part apply to the MB85RS64V.
- The complete exact list of package and temperature variants was not provided in the current extraction context and is therefore marked as not extracted.
