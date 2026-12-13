#pragma once
typedef enum __attribute__ ((__packed__)) {
    EFI_ADC_NONE = 0,
    EFI_ADC_TOTAL_CHANNELS = 1,
    EFI_ADC_ERROR = 2,
} adc_channel_e;
