# Host configuration ABI verification

The recovered upstream source snapshot's real rusefi_types.h, scaled_channel and enum definitions compiled with the generated E38 offline configuration headers and the sentinel-only E38 hardware enum inputs. No replacement type definitions were used. GCC on x86-64 passed all 33 existing structure-size static assertions, 1324 generated offsetof assertions, and 928 runtime one-bit storage checks. Every documented bitfield in the parsed generated structures was checked against its little-endian host byte representation. No firmware or hardware operation is performed.

Reproduce using the previously delivered E38-Brick-INI-Generator-Lab directory D (including generated headers) and recovered rusEFI source checkout U:

```sh
python3 check_layout.py "$D/generated/engine_configuration_generated_structures_e38_brick_lab.h" /tmp/e38-probe.cpp
g++ -std=c++20 -O0 -I"$D/generated" -I"$D/board" -I"$U/firmware" -I"$U/firmware/controllers" -I"$U/firmware/controllers/algo" -I"$U/firmware/util" -I"$U/firmware/libfirmware/util/include" -I"$U/unit_tests" -I"$U/firmware/controllers/generated" -DEFI_HW_PIN_ENUMS_FILE='"hw_pin_enums.h"' -DEFI_HW_ADC_ENUMS_FILE='"hw_adc_enums.h"' -DMETA_GENERATED_H_OVERRIDE='"rusefi_generated_e38_brick_lab.h"' /tmp/e38-probe.cpp -o /tmp/e38-probe
/tmp/e38-probe
```

Result: PASS 1324 field offsets and 928 little-endian host bitfield storage checks.

This establishes the host C++ layout only. It does not establish target PowerPC bitfield storage, compiler ABI, full application linkage, external RAM mapping, physical CAN behavior, or flash readiness. A target C++ standard-library/header environment is not present in this build container. No ECU firmware or board pin definitions changed.
