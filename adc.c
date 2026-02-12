/*
 * Copyright (c) 2022, IMMORTA Inc.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * - Redistributions of source code must retain the above copyright notice, this list
 *   of conditions and the following disclaimer.
 *
 * - Redistributions in binary form must reproduce the above copyright notice, this
 *   list of conditions and the following disclaimer in the documentation and/or
 *   other materials provided with the distribution.
 *
 * - Neither the name of IMMORTA Inc. nor the names of its
 *   contributors may be used to endorse or promote products derived from this
 *   software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "adc.h"

uint32_t adc0_value_save_buffer[ADC0_CHANNEL_NUM] = {0U};

/* ADC0 channel config buffer */
static adc_normal_ch_config_t s_adc0_normal_channel_config[ADC0_CHANNEL_NUM] = {
    {
        .channel = ADC_EXTERNAL_CHANNEL12,
        .sampleTime = ADC_SAMPLE_10_CYCLES,
        .neocIntEn = false,
        .awdIntEn = false,
        .awdTrigEn = false,
        .awdEn = false,
        .awdSel = ADC_ANALOG_WATCHDOG0,
    },
    {
        .channel = ADC_EXTERNAL_CHANNEL13,
        .sampleTime = ADC_SAMPLE_10_CYCLES,
        .neocIntEn = false,
        .awdIntEn = false,
        .awdTrigEn = false,
        .awdEn = false,
        .awdSel = ADC_ANALOG_WATCHDOG0,
    },
    {
        .channel = ADC_EXTERNAL_CHANNEL14,
        .sampleTime = ADC_SAMPLE_10_CYCLES,
        .neocIntEn = false,
        .awdIntEn = false,
        .awdTrigEn = false,
        .awdEn = false,
        .awdSel = ADC_ANALOG_WATCHDOG0,
    },
    {
        .channel = ADC_EXTERNAL_CHANNEL16,
        .sampleTime = ADC_SAMPLE_10_CYCLES,
        .neocIntEn = false,
        .awdIntEn = false,
        .awdTrigEn = false,
        .awdEn = false,
        .awdSel = ADC_ANALOG_WATCHDOG0,
    },
    {
        .channel = ADC_EXTERNAL_CHANNEL17,
        .sampleTime = ADC_SAMPLE_10_CYCLES,
        .neocIntEn = false,
        .awdIntEn = false,
        .awdTrigEn = false,
        .awdEn = false,
        .awdSel = ADC_ANALOG_WATCHDOG0,
    },
    {
        .channel = ADC_INTERNAL_BANDGAP_TSENSOR,
        .sampleTime = ADC_SAMPLE_10_CYCLES,
        .neocIntEn = false,
        .awdIntEn = false,
        .awdTrigEn = false,
        .awdEn = false,
        .awdSel = ADC_ANALOG_WATCHDOG0,
    }
};

/* ADC0 sequence config struct */
static adc_normal_sequence_config_t s_adc0_normal_sequence_config = {
    .triggerType = ADC_SOFTWARE_TRIGGER,
    .mode = ADC_SCAN_MODE,
    .neosIntEn = false,
    .sequenceLen = ADC0_CHANNEL_NUM - 1U,
    .chConfig = s_adc0_normal_channel_config
};

/* ADC0 config struct */
static adc_conversion_config_t s_adc0_config = {
    .srcClk = ADC_CLK_SRC_PERI1,
    .adcEn = true,
    .intEn = false,
    .resolution = ADC_RESOLUTION_8BIT,
    .averageTimes = ADC_AVERAGE_8,
    .averageEn = true,
    .dmaMode = ADC_NORMAL_CHANNEL_DMA_ENABLE,
    .vrefpSel = ADC_VDDA,
    .normalSequence = &s_adc0_normal_sequence_config,
    .prioritySequence = NULL,
    .bufferSel = ADC_BUFFER_TSENSOR,
    .callback = NULL,
};

void ADC_user_Init(void)
{
    ADC_Init(ADC0_CHOOSE_NUM, &s_adc0_config);
}

void ADC_DeInit(void)
{
    /* Deinitial ADC */
    ADC_Deinit(ADC0_CHOOSE_NUM);

    /* Clear NVIC pending mask */
    NVIC_ClearPendingIRQ(ADC0_IRQn);

    /* Close NVIC interrupt */
    NVIC_DisableIRQ(ADC0_IRQn);
}

/* Get all adc channel value */
void ADC_GetChannelVol(uint8_t* receive_buffer)
{
    uint8_t* rec_buff = receive_buffer;

    for (uint8_t i = 0; i < ADC0_CHANNEL_NUM; i++) {
        *rec_buff = adc0_value_save_buffer[i];
        rec_buff ++;
    }
}

/* Start conversion */
void ADC_Start_Conv(void)
{
    ADC_SetNormalChSoftwareTrigger(ADC0_CHOOSE_NUM);
}

/*******EOF********************************************************************/
