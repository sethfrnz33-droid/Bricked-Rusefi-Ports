# N54 R28 — photographic source provenance correction

2026-12-10 local. Re-inspected cover and internal PCB photographs (PDF pages 1 and 3) in both Dimsport references. This resolves an important qualification missing from prior photo-based records.

| Document | Exact cover label | Engine evidence | PCB photo status |
|---|---|---|---|
| [MSD80](https://ecu.design/files/ecu_pinout/siemens_msd80_irom_tc1796_ssm_bmw.pdf#page=1) | Siemens 5WK93614 / BMW 7573863, MSD80 Index 01, 23.11.06 | E92 on secondary label; N54 application corroborated by repair supplier | Same document, exact cover-to-PCB association unproven |
| [MSD81](https://ecu.design/files/ecu_pinout/siemens_msd81_irom_tc1796_ssm_bmw.pdf#page=1) | Continental 5WK93727 / BMW 7595179, MSD81.2 Index 04, 05.09.08 | N43 explicitly printed on upper label | Same document; comparator only, not N54-specific |

The latter PDF's page 3 clearly shows TC1796 BC and two TLE7209-2R packages. All prior TJA1050, AHCT244 and ATIC71 observations from this document retain their original confidence levels, but are relabeled as MSD81.2 N43 cover-reference observations. No inference of N54 presence, stepping or routing is warranted. The MSD80 photo is also not proof of the selected Index 02 donor.

Independent [N54 repair application list](https://www.precisionecu.com/products/2007-2016-bmw-135i-335i-335xi-535i-535xi-z4-x6-e82-e88-e90-e91-e92-e93-e60-e89-e71-e72-msd81-n54-corrupt-software-bricked-dme-repair-service-plug-n-drive) lists 5WK93724 and 5WK93748 among N54 MSD81 hardware. Two N54 stock-file listings explicitly associate [5WK93724 with IGD0S](https://origbin.com/item/177062-bmw-3-335i-n54-msd81-igd0s) and [5WK93748 with IJE0S](https://origbin.com/item/19015-bmw-3er-335i-msd81-ije0s). These are new donor-reference leads, not acquired or authenticated firmware. No exact N54 MSD81 internal photo acquired.

Corrected both component CSVs and added warnings to five historical reports. Existing 31 MCU candidate balls are independent of the photo scope and remain unchanged, 19 supported by production-candidate firmware evidence, zero physically verified. No executable or board configuration changes. Next gate: exact N54 donor PCB photographs and physical continuity.
