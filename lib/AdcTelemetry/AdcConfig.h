#pragma once
#ifndef POWER_ADC_CHANNELS
#define POWER_ADC_CHANNELS 0
#endif
#ifndef POWER_ADC_STATS
#define POWER_ADC_STATS 0
#endif
#ifndef POWER_ADC_SAMPLE_MS
#define POWER_ADC_SAMPLE_MS 1
#endif
#ifndef POWER_ADC_PUBLISH_MS
#define POWER_ADC_PUBLISH_MS 1000
#endif
#if POWER_ADC_CHANNELS < 0 || POWER_ADC_CHANNELS > 8
#error POWER_ADC_CHANNELS must be 0..8
#endif
#if POWER_ADC_STATS != 0 && POWER_ADC_STATS != 1
#error POWER_ADC_STATS must be 0 or 1
#endif
#if POWER_ADC_SAMPLE_MS < 1 || POWER_ADC_PUBLISH_MS < POWER_ADC_SAMPLE_MS || POWER_ADC_PUBLISH_MS > 60000
#error ADC intervals must satisfy 1 <= sample <= publish <= 60000 ms
#endif
