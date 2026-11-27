# SPI Flash Analyzer Plugin

A SPI Flash Analyzer Plugin for Saleae Logic software. This plugin primarily
focuses on the 25-series interface of memories; though other similar interfaces
may be supported.

> [!NOTE]
> The lookup tables are undergoing a complete review and rework to help improve
> compatibility and future extension. During this time some instructions may
> not function/decode correctly. Some possible areas that may not work as
> intended are: dummy byte/cycle handling on a per vendor/config basis,
> determination of which commands are supported by QPI and/or SPI mode.

## Features

- [X] Supports single, dual, and quad-line SPI mode
- [X] Supports QPI mode (command sent over 4-lanes)
- [X] Supports DPI mode (command sent over 2-lanes)
- [X] Supports DTR/DDR sampling (for select command sets)
- [ ] Supports 4-byte addressing command-sets (for ICs supporting more than 128Mb of storage)
- [X] Supports a common-names setting to reduce friction in debugging a common driver supporting multiple manufacturers
- [X] Supports dynamic changing between SPI and QPI mode based on commands
- [ ] Supports full flexibility of dummy-cycle (currently, only partial supported, via run-time monitoring)
- [X] Supports status register bit field decoding
- [X] Supports SPI0 and SPI3 mode
- [X] Supports continuous read mode
- [X] Supports FrameV2 format, allowing for HLA (High Level Analyzer) support
- [X] Supports raw read/write data dump to tabular text

The following manufacturers command sets are supported:

- `AS25 (Alliance Memory)` (ex. AS25F1128MQ)
- `MB85 (Fujitsu FRAM)` (ex. MB85RS64V/MB85RS4MT)
- `GD25 (GigaDevice)` (ex. GD25R128E)
- `S25 (Infineon/Spansion)` (ex. S25FL128S)
- `IS25 (ISSI)` (ex. IS25WJ128F)
- `MX25 (Macronix)` (ex. MX25L12833F)
- `MC25 (Microchip/STMicro)` (ex. MC25VF128)
- `MT25 (Micron/STMicro)` (ex. MT25QL128ABB)
- `AT25 (Renesas/Atmel)` (ex. AT25SF128A)
- `W25 (Winbond/Nexcom)` (ex. W25Q128JV)

Capture showing JEDEC ID

![JEDEC ID](./img/jedec_id.png)

Manufacturer names are looked up from the first byte for the IDs represented
by the command-set constants. Labels may include flash-vendor aliases as well
as JEP106AJ first-bank names, and do not depend on the selected command set.
Continuation codes and unlisted IDs are shown as unknown.

Capture showing Quad Read I/O

![Quad Read IO](./img/quad_read_io.png)

Capture showing simplified raw-data terminal output

![Terminal Output](./img/terminal_output.png)

Capture showing the decoded protocol table

![Terminal Output](./img/protocol_table.png)

Settings

![Settings](./img/settings.png)

## Known Issues

- The Saleae Logic framework does not officially support multiple bubble-text
  entires that overlap in time. The current chip select behavior breaks this rule
  and as a result causes some graphical anomalies in the rendering of the
  bubble-text. The primary observable issue is that some bubble text may not
  expand out to their more detailed representations. To resolve this, a setting
  is added to enable/disable the command-summary feature that uses the
  chip-select line to provide a basic overview of the transaction. This feature
  is disabled by default.
- Rerunning the analyzer seems to (on occasion) generate an extra terminal
  output row for the final line. This may manifest itself in other locations.
  This issue has not been investigated in great detail yet to know if this is an
  issue of the Logic software itself or the plugin.
- While dummy cycles are now handled with some measure of runtime monitoring of
  related parameters. The plugin still lacks generic settings for defining the
  startup state to assume at the beginning of a capture.

## Bug Reporting & Feature Requests

If you see a problem with how the plugin decodes data, is missing information,
or you would like to see support for another type of serial flash memory please
create a GitHub issue.

## Attribution

Much of this work was originally based on the `saleae_spi_flash` originally authored
Jerzy Kasenberg at https://github.com/kasjer/saleae_spiflash. The work done
in this project is very much appreciated and is deserving of recognition.
Additional contributors include: Jonathan Zentgraf and Ian Rees.

## License

Copyright © Jon Carrier

This project is licensed under the MIT license. For more details please refer to
[LICENSE](./LICENSE).
