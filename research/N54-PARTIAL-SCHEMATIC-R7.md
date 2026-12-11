# N54 MSD80 partial circuit and PCB evidence — R7

2026-12-10 local. New actual simplified injector circuit drawing located and visually inspected; not a complete ECU schematic. Main MCU-to-driver nets remain unknown.

## New source

[QCWO technical article, 2026-01-03](https://qcwo.com/technicaldomain/injectors-problem-of-the-2007-bmw-335i-using-the-msd-80-dme/) covers the N54 335i MSD80. The following individual images were retrieved and visually inspected:

| Evidence | Finding / limitation |
| --- | --- |
| [Simplified injector circuit](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/simplified_msd80_dme_injector_circuit.jpg) | Shows separate bank and individual switching stages, plus current sensing; control inputs terminate without MCU/gate-driver assignments. Not a complete production circuit. |
| [Component assignment drawing](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/msd80_injection_mosfets_assignment.jpg) | Identifies individual injector switches and bank switches on an illustrated main PCB; orientation is connector at top. Not a traced netlist. |
| [Main PCB annotated photograph](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/msd80-mosfets2.jpg) | Shows marked groups and central MCU; not enough resolution for reliable package marking or multilayer tracing. |
| [Unfolded PCB photograph](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/both-msd80-circuits.jpg) | Main board underside, separate inverter board and visible inter-board ribbon connection. No ribbon pin assignment available. |
| [Inverter top photograph](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/msd80-inverter-interior-top.jpg) | Shows inverter board assembly and magnetics. |
| [Inverter underside photograph](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/msd80-inverter-interior-bottom.jpg) | Shows populated underside; traces only partly visible. |
| [ECU label photograph](https://qcwo.com/technicaldomain/wp-content/uploads/2026/01/msd80-ecm.jpg) | Siemens VDO 5WK93608, BMW 7568842, Index 01. Article does not establish that every pictured PCB came from this particular case. |

The article is a third-party repair reference, not an OEM drawing. It corroborates the previously reported banked architecture and provides a new independently inspectable partial circuit and PCB placement evidence. No operational circuit parameters or firmware configuration are being derived from this simplified illustration. High-voltage hardware remains unpowered during mapping.

## Other checks

[Repair Labz](https://home.repairlabz.com/bmw-msd80-ecu-repair) search index advertises component-level repair and microscope photographs but page retrieval failed. [Bimmer-service](https://www.bimmer-service.com/2025/11/20/dme-siemens-msd80-pinout-wiring-diagram/) provides vehicle-level documentation, not internal nets. [QNTUM21 article](https://shop.qntum21.com/en/blogs/news/msd80-msd81-bmw-n43-n53-n54) repeats previously identified topology; not independent tracing evidence.

## Remaining gate

Full schematic or exact donor revision with unpowered continuity and appropriate PCB inspection, including inter-board connector and secondary MCU identification. No internal MCU ball assignment verified, no firmware acquired, no board-stage promotion. External image links retained rather than copying third-party artwork.
