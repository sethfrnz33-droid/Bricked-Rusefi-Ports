# N54 R26 — wideband application circuit and I8A0S donor qualification

Date: 2026-12-10 local. Parallel firmware research head remains aa1e5feb0842117d7a4dccb33e22cd4e45551c9e. No new binary analysis performed here.

## Actual component application circuit recovered

[Bosch CJ120/CJ125 product information, April 2006](https://www.ms4x.net/images/0/0e/CJ120_Product_Info.pdf#page=2), previously inaccessible in R25, was retrieved. Printed page 2 was visually inspected. It contains both the internal functional block diagram and an explicitly proposed application circuit. The circuit separates the sensor-side interface, SPI, two analog measurement outputs to MCU ADCs, reset and heater diagnostics. This is useful reference evidence if the IC marking is independently established on a matching N54 board. It is not a Siemens production PCB schematic and does not identify the N54 controller, component values, actual ADC assignments, or chip selects. The page 3 screenshot failed, so no package pin numbers have been promoted from this document. No third-party artwork copied.

## Donor qualification

Two independent commercial stock-file listings associate I8A0S-family software with Siemens 5WK93642:
- [OrigBin entry](https://origbin.com/item/54574-bmw-msd80-i8a0s): I8A0S, identifier 0044DC0I8A0SWBAVS, advertised size 2,228,224 bytes (0x220000). Explicitly not a full BDM backup and does not include EEPROM according to the supplier FAQ.
- [ECU Original Files entry](https://ecuoriginalfiles.co.uk/bmw/3er/msd80-hw-5wk93642-sw-0044dc0i8a0swfp3s): different I8A0S-family identifier, 0044DC0I8A0SWFP3S, with 335i application.

[ECU-RC repair record](https://www.ecu-rc.nl/control/9182/24/17/M/S0/e91) associates 5WK93642, BMW 7583332 and MSD80 Index 02. [Precision ECU N54 listing](https://www.precisionecu.com/collections/remanufactured-bmw-dmes/products/2007-2008-bmw-335i-335xi-e90-e91-e92-e93-msd80-rmfd-dme-plug-n-drive) independently lists both part numbers for the N54 application, without establishing their one-to-one correspondence.

The recommended research donor is therefore a labeled 5WK93642 / 7583332 Index 02, subject to actual software identifier and PCB label checks. Existing supplied I8A0S candidate is 2,097,152 bytes per prior receipt; the commercial 0x220000 file is 131,072 bytes larger. Region composition and authenticity are unverified; the files cannot be treated as interchangeable. No purchase, download, binary comparison or hardware test was performed. No security data acquired.

## Acceptance status

31 unique MCU candidate balls, 19 production-candidate evidence entries, zero verified physical routes. No full N54 schematic found. No board configuration changed. Keep CJ120/CJ125 as component-level comparators and obtain a labeled donor before promoting any route.
