# E38 Brick — offline configuration generator lab
The supplied config_definition-all.jar executed successfully with Java 21 and the recovered rusEFI-master source snapshot. This is generated schema data, not an ECU-ready INI or firmware. The board uses deliberately unassigned GPIO and ADC options, generic upstream configuration and existing generated live-data fragments; no E38 connector assignments, compiled structure ABI, RAM fit, physical I/O, or actual running signature are established.

The original JAR generated little-endian page identifier bytes even with TS_INI_ENDIANNESS=big. The included Java source patch makes the identifiers follow the selected endianness. The actual patched class was compiled against the supplied JAR, using a local compile-only NotNull annotation shim because that annotation is excluded from the fat JAR. The shim was not added to the patched JAR. The patched JAR successfully generated both big- and little-endian INIs and their matching headers, and ran the upstream generator's built-in INI parser/MSQ self-test. The independent verifier passed 16 checks. The generated INI retains the generator's original encoding; the independent verifier reads cp1252 because upstream's UTF-8-only quote checker fails on the original bytes.

## Reproduce
Use the recovered rusEFI-master archive and the original uploaded JAR (SHA256 f2ff5c4e53baab16ddfd5350adcb3bbb0028538f960f990d67364c5dc4ce60ee). The included patch is relative to the original TSProjectConsumer.java in java_tools/configuration_definition/src/main/java/com/rusefi/output. Apply it in a disposable source checkout and rebuild :config_definition:shadowJar. Place the built JAR in java_tools/configuration_definition/build/libs/config_definition-all.jar. Copy board/prepend.txt, board/meta-info.env and the two enum headers into firmware/config/boards/e38_brick_lab/; copy board/signature_e38_brick_lab.txt into firmware/tunerstudio/generated/. From firmware run:

```
HW_PIN_ENUMS_FILE=hw_pin_enums.h HW_ADC_ENUMS_FILE=hw_adc_enums.h bash gen_config_board.sh config/boards/e38_brick_lab e38_brick_lab
```

Use existing generated live-data metadata in the snapshot. The little-endian regression is only a generator test, not a separate firmware target. The big-endian signature includes an explicit be1 marker for the experimental patch; neither signature is a production release.

## Publication scope
2026-12-12: generator patch and board inputs published separately from the complete local lab package. The generated output files and full transport test packages are not included in this initial commit. Local reruns: 16 INI checks, 6151 upstream channel checks, 6341 transport checks passed. No physical CAN or flash validation.
