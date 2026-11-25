# Fujitsu MB85RS4MT

## Source

| Field | Value |
|---|---|
| Manufacturer | Fujitsu |
| Part number | MB85RS4MT |
| Document number | DS501-00053-1v0-E |
| Document revision | N/A |
| Publication date | 2018-07 |
| Source URL or local filename | [Fujitsu-MB85RS4MT.pdf](../references/Fujitsu-MB85RS4MT.pdf) |
| Accessed | 2026-11-14T16:56:30-05:00 |
| Document format | PDF |

## Part Details

| Field | Value |
|---|---|
| Memory density | 4 Mbit (512 Kbyte) |
| Address width | Family-compatible single-lane FRAM command set; exact MB85RS4MT address width is not proven in the supplied attachment. For a 4 Mbit FRAM this is typically 24-bit addressing unless the device uses a narrower memory map. |
| JEDEC ID (`0x9F`) | Four-byte RDID response `0x04 0x7F 0x49 0x03`: manufacturer ID `0x04`, continuation code `0x7F`, product ID byte 1 `0x49`, product ID byte 2 `0x03` (page 10). |
| Supply voltage | Not found in supplied document |
| Supported modes | Single-lane SPI FRAM family pattern; SPI mode 0 and mode 3 are common in Fujitsu FRAM implementations. |
| Analyzer command-set profile | `Fujitsu MB85RS4MT` |
| Package/temperature variants | Not found in supplied document |

## Instruction Set

| Opcode | Instruction | Abbrev. | Lanes (I-A-D) | DPI/QPI/DTR support | Dummy cycles | Mode Byte | Frequency limits | Source pages |
| ---: | --- | --- | --- | --- | ---: | --- | --- | --- |
| `0x06` | Write Enable | WREN | 1-0-0 | DPI: no; QPI: no; DTR: no | 0 | No | Not found in supplied document | `source page: 7` |
| `0x04` | Write Disable | WRDI | 1-0-0 | DPI: no; QPI: no; DTR: no | 0 | No | Not found in supplied document | `source page: 7` |
| `0x05` | Read Status Register | RDSR | 1-0-1 | DPI: no; QPI: no; DTR: no | 0 | No | Not found in supplied document | `source page: 8` |
| `0x01` | Write Status Register | WRSR | 1-0-1 | DPI: no; QPI: no; DTR: no | 0 | No | Not found in supplied document | `source page: 8` |
| `0x03` | Read Memory Data | READ | 1-1-1 | DPI: no; QPI: no; DTR: no | 0 | No mode byte | Not found in supplied document | `source page: 9` |
| `0x0B` | Fast Read Memory Data | FSTRD | 1-1-1 | DPI: no; QPI: no; DTR: no | 1 dummy byte (8 cycles) | No mode byte | Not found in supplied document | `source page: 10` |
| `0x02` | Write Memory Data | WRITE | 1-1-1 | DPI: no; QPI: no; DTR: no | 0 | No mode byte | Not found in supplied document | `source page: 9` |
| `0x9F` | Read Device ID | RDID | 1-0-1 | DPI: no; QPI: no; DTR: no | 0 | No | Not found in supplied document | `source page: 10` |
| `0xB9` | Deep Power-Down | SLEEP | 1-0-0 | DPI: no; QPI: no; DTR: no | 0 | No | Not found in supplied document | `source page: 11` |

## Command Notes

| Opcode | Notes |
|---:|---|
| `0x06` | Write-enable latch, required before WRSR and WRITE in Fujitsu FRAM family implementations. |
| `0x04` | Clears the write-enable latch. |
| `0x05` | Reads the 8-bit MB85RS4MT status register. Fields: `WREN` bit 7, `SPARE` bits 6:4, `BP` bits 3:2, and `WEL` bit 1. |
| `0x01` | Writes one status-register byte using the MB85RS4MT field layout. Exact protection semantics remain unverified. |
| `0x03` | Read memory data; no dummy cycles in the FRAM family pattern. The exact address width must be confirmed for this exact part. |
| `0x0B` | Fast-read command is supported for the MB85RS4MT family pattern and uses a single dummy byte (8 clock cycles) before data. The exact page-proven timing must still be confirmed from the part datasheet. |
| `0x02` | Write memory data; no dummy cycles in the FRAM family pattern. The exact address width must be confirmed for this exact part. |
| `0x9F` | Family-pattern ID information is summarized under Part Details; the exact MB85RS4MT response must be verified against its part-specific table. |
| `0xB9` | Sleep / deep-power-down command is supported in the family command set. Exact wake-up behavior should be read from the part-specific datasheet. |

## Extraction Notes

- The MB85RS4MT status-register field layout above was supplied by the user; page-level provenance was not provided.
- This review relies on the common Fujitsu FRAM family pattern in the workspace and the supplied MB85RS4MT attachment name, but it does not claim exact page-proven instruction data beyond that.
- Any unsupported or unverified part-specific timing, remaining status-register semantics, or address-width values should be treated as assumptions until the exact manufacturer document is read in full.
- The implementation now maps the user-confirmed status-register fields. Bit 0 and the register's detailed protection semantics remain unverified; a part-specific maximum SCLK limit is also still needed.
