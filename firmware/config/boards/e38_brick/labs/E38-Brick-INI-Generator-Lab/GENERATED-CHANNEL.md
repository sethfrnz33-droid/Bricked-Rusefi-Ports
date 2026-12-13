# Generated E38 schema / upstream CAN channel cross-build (offline)

2026-12-12: updated the previous upstream channel lab to use the actual generated offline E38 signature, 1024-byte blocking factor and response sizes 0 through 2248 (generated output block size). Host ASan/UBSan: 6751 checks passed. Compatibility endian helpers select identity on big endian and byte swap on little endian.

PowerPC relocatable link: ELF32 big endian; text 7028 bytes, data 36, BSS 3772 (a byte array measuring sizeof(E38TsChannel), not an initialized channel). Remaining undefined symbols: memcpy and __cxa_pure_virtual. Includes test shim Timer and stub HAL. Not a full executable or executed target test; no physical CAN, ECU writes or flash image.

Reproducer delivered separately: E38-Brick-Generated-Channel-Lab.zip (SHA256 469bc0a24c70db2c3ac3a342cab1d278c3e6e1874fd1c3e9713dbebf57245eef). Run bash reproduce.sh and bash build_ppc.sh in the extracted directory. Only this report is committed in this change, not the full archive.
