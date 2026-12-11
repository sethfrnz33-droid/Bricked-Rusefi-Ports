# N54 R8 — firmware-side GPIO evidence cross-check

2026-12-10 local. Cross-reviewed the parallel internal N54 research receipts R6–R9 at revision 4221c3d0e9d446ea59040977078fb649164cf957. Those receipts describe read-only analysis of two supplied images (production-candidate I8A0S and provisional engineering PAF reconstruction). This pass did not reopen the underlying binary files, execute them or establish their provenance independently. No private files or raw firmware fragments are reproduced here.

## Candidate GPIO observations

The reviewed receipts identify four GPIO input reads in corresponding selector routines. Infineon's official [TC1796 datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-ds-en.pdf), Table 2 pp.19,21,25, was visually checked against all four ball coordinates and alternate functions.

| GPIO | BGA416 ball | Silicon GPTA I/O line | Production-candidate selector | Engineering-candidate selector |
|---|---|---|---|---|
| P2.10 | B3 | 2 | 0 | 1 |
| P4.8 | AC13 | 32 | 1 | 0 |
| P8.0 | H2 | 40 | 2 | 2 |
| P8.2 | J3 | 42 | 3 | 3 |

The reversed first two selector indices demonstrate why software revision must remain part of the evidence key. They do not prove a change in board wiring. Parallel research also reports two candidate timer descriptor associations for the first two production-candidate selections. Exact register naming, active runtime table, timer mux and external signal identity remain unresolved; this pass does not independently validate those associations.

These are firmware-derived GPIO candidates, not verified physical board nets. The existing physical routing CSV remains unchanged; the separate firmware-candidate CSV keeps external functions deliberately unknown.

## Additional board comparison source

BMW's [2007 Engine Management training manual](https://www.e90post.com/forums/attachment.php?attachmentid=50388&d=1165592709), printed p.5, visually inspected, describes both MSV80 and MSD80 as developments of the MSV70 platform for different engines. This makes MSV80 a useful comparator for common low-voltage electronics, but it does not prove interchangeable boards, processor architecture or pin assignments. The MSV70 processor is distinct from TC1796. The N54 injector stages cannot be inferred from MSV80.

The available MSD80 and MSD81 board photos were re-inspected. They still do not expose a traceable multilayer netlist or establish the secondary MCU marking. No complete new schematic found. Next acceptance gate: identify named external signals from independent evidence and corroborate them on a matching unpowered donor. No configuration or release stage changed.
