# E38 Brick — stock bench baseline

Operator-reported PCM Hammer CLI build 2026-12-11 20:45:37, OpenDIAG J2534, CAN 500 kbit/s, stock OS 12614088. Test performed December 12, 2026 local time.

- Stock Kernel-E38.bin (3204 bytes, MD5 DE3626DE41B76F872CFFE7C248B904C7) uploaded and reported running.
- Six firmware checksums and six CVNs passed.
- All 46 reported flash sector CRC comparisons matched, covering the complete 2 MiB main image, including boot and parameter sectors.
- Kernel exit initially reported an unexpected response. A subsequent independent stock identification command succeeded, establishing normal diagnostic responsiveness.
- Flash chip reported AMD 29BDD160G.
- Stock identification returned SWMI 09 = 12605899 and SWMI 10 = 12605912, consistent with the original package references.
- No erase or programming operation was requested.

This is evidence for the upstream stock RAM kernel and the main flash baseline only. It is not a hardware test of our callable routine, proof of the TAC SPI protocol, a complete secondary flash backup, or proof of throttle safety compatibility. The exact secondary calibration binary remains missing. No customer identifiers, access credentials or raw kernel bytes are retained here.

## Stock diagnostic sweep

Operator-supplied log: 256 identifiers requested, 43 positive responses, 213 unsupported. Independent parsing counted 43 unique positive identifiers. C9 and CA repeat the expected companion part numbers 12605899 and 12605912. C0 returned 12605900 and CC returned 12579969; their meanings are unverified. D9 returned NB and DA returned AB; revision interpretation is unverified. No internal SPI traffic or calibration binary was exposed. No customer identifiers or raw diagnostic trace retained. This does not validate a custom kernel or companion compatibility.
