# N54 PCB evidence — R4

**R28 provenance correction:** the cover of the referenced Dimsport MSD81 PDF explicitly identifies MSD81.2, N43, 5WK93727 / 7595179 Index 04; the internal photographs are therefore comparator evidence only, not confirmed N54 MSD81 photographs. The MSD80 document cover identifies 5WK93614 / 7573863 Index 01, not the selected 5WK93642 Index 02 donor. Within-document association is plausible but not independently proven. See [R28 source audit](N54-PHOTO-PROVENANCE-R28.md).

2026-12-10 local. No full schematic or internal MCU net confirmed.

## Original N54 BGA tracing lead

[E90Post thread 734162, post 21, August 21 2012](https://www.e90post.com/forums/showthread.php?t=734162): owner Roy Cormier reports starting a TC1796 BGA tracing exercise on the MSD80 from his E92 335i. The next page, post 24, refers to the shared processor ball map. The original image links are:
- https://roycormier.net/i/images/projects/MSD80_INSIDE.jpg
- https://roycormier.net/images/projects/tc1796_pinout.jpg

Both direct retrievals and attempted Internet Archive snapshot retrieval failed. The image contents are unknown: do not treat this as a completed board netlist. A legally shareable copy from the author or an accessible archived copy would be useful.

## Visually inspected separate board photos

- [MSD80 PDF](https://ecu.design/files/ecu_pinout/siemens_msd80_irom_tc1796_ssm_bmw.pdf#page=3), page 3: populated PCB with central Infineon BGA, two lower large leaded ICs, connector solder rows and edge-mounted power components. Exact MCU suffix not confidently readable at inspected resolution.
- [MSD81 PDF](https://ecu.design/files/ecu_pinout/siemens_msd81_irom_tc1796_ssm_bmw.pdf#page=3), page 3: visibly different PCB; main package marking reads SAK-TC1796-256F150E, BC. Two left-edge ICs appear marked TLE7209-2R (one rotated 180 degrees); candidate identification pending higher-resolution confirmation. Silkscreen appears A2C5321963-02; treat as provisional transcription. No vehicle label in the photograph proving N54 application or exact production revision.
- [Infineon TLE7209-2R product page](https://www.infineon.com/part/TLE7209-2R) confirms the candidate part is a motor H-bridge with direct control and configurable diagnostic interface. Neither connected actuator nor MCU pins can be inferred from the marking.

The photographed MSD81 BC stepping is distinct from the CP14 BE reference. Confirm applicable BC datasheet/errata and package before pin mapping. The images are not full schematics; no security programming instructions are needed for this research.

## Next evidence gate

Recover original high-resolution images or obtain labeled donor PCB photographs of both sides, identify intermediate devices and PCB revisions, and trace unpowered board connectivity. Keep all unverified net fields blank. No board configuration or release status changed.
