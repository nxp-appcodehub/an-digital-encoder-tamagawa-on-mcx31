/*
 * Copyright 2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "app.h"

#include "fsl_debug_console.h"
#include "fsl_clock.h"
#include <math.h>
#include "t-format.h"

#include "fsl_flexio_t-format.h"

/*******************************************************************************
 * Variables
 ******************************************************************************/
encoder_t_format_t encoder;
status_t status;



#define BOARD_FLEXIO_BASE      FLEXIO

#define FLEXIO_T_FORMAT_TX_PIN    7
#define FLEXIO_T_FORMAT_RX_PIN    6
#define FLEXIO_T_FORMAT_DR_PIN    8
#define T_FORMAT_TX_SHIFTER_INDEX 0U
#define T_FORMAT_RX_SHIFTER_INDEX 1U
#define T_FORMAT_DR_TIMER_INDEX   0U
#define T_FORMAT_TX_TIMER_INDEX   1U
#define T_FORMAT_RX_TIMER_INDEX   2U

static t_format_all_info_t enc_abs;

/*!
 * @brief Main function
 */
int main(void)
{
    /* Structure of initialize T-format encoder */
    flexio_t_format_config_t devConfig;
    FLEXIO_T_FORMAT_Type encDev;

    uint8_t enc_id;
    int8_t temp = 0;
    uint32_t clock;

    BOARD_InitHardware();

//    flexio_config_t fxioUserConfig;
//    FLEXIO_GetDefaultConfig(&fxioUserConfig);
//    FLEXIO_Init(BOARD_FLEXIO_BASE, &fxioUserConfig);

    clock = CLOCK_GetFreq(kCLOCK_CoreSysClk);

    PRINTF("T format example!\r\n");

    PRINTF("kCLOCK_CoreSysClk:%dHz\r\n", clock);

    clock = CLOCK_GetFreq(kCLOCK_FlexioClk);

    PRINTF("kCLOCK_FlexioClk:%dHz\r\n", clock);

    PRINTF("Encoder T-format example\r\n");
    PRINTF("FlexIO Root Clock is %d MHz\r\n", CLOCK_GetFreq(kCLOCK_FlexioClk) / 1000000);

    /*
     * Config->enableT_Format   = true;
     * Config->enableInDoze     = false;
     * Config->enableInDebug    = true;
     * Config->enableFastAccess = false;
     * Config->baudRate_bps     = kFLEXIO_A_FORMAT_2_5MHZ;
     * Config->userMode         = kFLEXIO_A_FORMAT_USERMODE_ONESHOT;
     */
    FLEXIO_T_Format_GetDefaultConfig(&devConfig);

    encDev.flexioBase      = BOARD_FLEXIO_BASE;
    encDev.TxPinIndex      = FLEXIO_T_FORMAT_TX_PIN;
    encDev.RxPinIndex      = FLEXIO_T_FORMAT_RX_PIN;
    encDev.DRPinIndex      = FLEXIO_T_FORMAT_DR_PIN;
    encDev.shifterIndex[0] = T_FORMAT_TX_SHIFTER_INDEX;
    encDev.shifterIndex[1] = T_FORMAT_RX_SHIFTER_INDEX;
    encDev.timerIndex[0]   = T_FORMAT_TX_TIMER_INDEX;
    encDev.timerIndex[1]   = T_FORMAT_RX_TIMER_INDEX;
    encDev.timerIndex[2]   = T_FORMAT_DR_TIMER_INDEX;

    encoder.controller = &encDev;
    encoder.singleTurnRevolution  = 17;
    encoder.multiTunrRevolution   = 16;
    encoder.single_turn_sign_mask = 0x0001FFFF;
    encoder.multi_turn_sign_mask  = 0x0000FFFF;

    status = FLEXIO_T_Format_Init(&encDev, &devConfig, CLOCK_GetFreq(kCLOCK_FlexioClk)*1.00);
    if (status != kStatus_Success)
    {
        return -1;
    }

    status = T_Format_Get_Encoder_ID(&encoder, &enc_id);
    if (status == kStatus_FLEXIO_T_FORMAT_FrameErr)
    {
        PRINTF("[T-format] The frame of getting encoder ID is error!\r\n");
    }
    else
    {
        PRINTF("[T-format] Encoder ID: 0x%02X\r\n\t%s\r\n", enc_id, T_Format_GetStatusFlag(status));
    }


    while (1)
    {
        SDK_DelayAtLeastUs(10*1000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY);

        status = T_Format_Readout_ABS_ABM(&encoder, &enc_abs);
        enc_abs.deg = (((float)enc_abs.singleTurn)*360)  / 131072;

        SDK_DelayAtLeastUs(10000, SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY);

        if (status == kStatus_FLEXIO_T_FORMAT_FrameErr)
        {
            PRINTF("The frame of getting ABS and ABM is error!\r\n");
        }

        T_Format_Get_Temperature(&encoder, &temp);
        enc_abs.temperature = temp;
        PRINTF("Multi-turn data: %d, single-turn data: %.4f, Temperature: %d\r\n", enc_abs.multiTurn, enc_abs.deg, temp);


    }
}
