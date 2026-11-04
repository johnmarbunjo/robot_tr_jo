/*
 * stepper.c
 *
 * Driver motor stepper untuk STM32F407 (TB6560 3A Stepper Driver)
 * Konfigurasi 3 Motor Stepper:
 *  - Stepper 1: CLK = PC15, CW (DIR) = PC13
 *  - Stepper 2: CLK = PB13, CW (DIR) = PC5
 *  - Stepper 3: CLK = PD6,  CW (DIR) = PD4
 */

#include "stepper.h"
#include "utils.h"

/* Kecepatan default delay pulsa (microsecond) */
static uint32_t stepperDelayUs = DEFAULT_STEP_DELAY_US;

/**
  * @brief  Inisialisasi GPIO pin untuk 3 motor stepper sebagai GPIO_OUTPUT (Push-Pull).
  *         Driver TB6560 3A membutuhkan sinyal CLK (Pulse) dan CW/DIR (Arah).
  */
void Stepper_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Aktifkan Clock GPIO yang digunakan */
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();

    /* Set level awal LOW pada semua pin stepper */
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13 | GPIO_PIN_15 | GPIO_PIN_5, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4 | GPIO_PIN_6, GPIO_PIN_RESET);

    /* Konfigurasi Pin Port C: PC13 (CW1), PC15 (CLK1), PC5 (CW2) */
    GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_15 | GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* Konfigurasi Pin Port B: PB13 (CLK2) */
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* Konfigurasi Pin Port D: PD4 (CW3), PD6 (CLK3) */
    GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

/**
  * @brief  Mengatur delay pulsa CLK dalam mikrodetik (mengatur kecepatan rotasi).
  * @param  delay_us: Durasi delay setengah periode pulsa CLK (us).
  */
void Stepper_SetDelay(uint32_t delay_us)
{
    if (delay_us > 0) {
        stepperDelayUs = delay_us;
    }
}

/**
  * @brief  Mendapatkan nilai delay pulsa CLK saat ini.
  */
uint32_t Stepper_GetDelay(void)
{
    return stepperDelayUs;
}

/* ====================================================================
 * FUNGSI PERGERAKAN STEPPER 1 (PC15: CLK, PC13: CW)
 * ==================================================================== */

void moveStepperUp(void)
{
    DIR1_ON;
    CLK1_ON;
    delayMicroseconds(stepperDelayUs);
    CLK1_OFF;
    delayMicroseconds(stepperDelayUs);
}

void moveStepperDown(void)
{
    DIR1_OFF;
    CLK1_ON;
    delayMicroseconds(stepperDelayUs);
    CLK1_OFF;
    delayMicroseconds(stepperDelayUs);
}

void stepper1_CW(void)       { moveStepperUp(); }
void stepper1_CCW(void)      { moveStepperDown(); }
void forwardStepper1(void)   { moveStepperUp(); }
void backwardStepper1(void)  { moveStepperDown(); }

/* ====================================================================
 * FUNGSI PERGERAKAN STEPPER 2 (PB13: CLK, PC5: CW)
 * ==================================================================== */

void moveStepperRight(void)
{
    DIR2_ON;
    CLK2_ON;
    delayMicroseconds(stepperDelayUs);
    CLK2_OFF;
    delayMicroseconds(stepperDelayUs);
}

void moveStepperLeft(void)
{
    DIR2_OFF;
    CLK2_ON;
    delayMicroseconds(stepperDelayUs);
    CLK2_OFF;
    delayMicroseconds(stepperDelayUs);
}

void stepper2_CW(void)       { moveStepperRight(); }
void stepper2_CCW(void)      { moveStepperLeft(); }
void forwardStepper2(void)   { moveStepperRight(); }
void backwardStepper2(void)  { moveStepperLeft(); }

/* ====================================================================
 * FUNGSI PERGERAKAN STEPPER 3 (PD6: CLK, PD4: CW)
 * ==================================================================== */

void forwardStepper(void)
{
    DIR3_ON;
    CLK3_ON;
    delayMicroseconds(stepperDelayUs);
    CLK3_OFF;
    delayMicroseconds(stepperDelayUs);
}

void backwardStepper(void)
{
    DIR3_OFF;
    CLK3_ON;
    delayMicroseconds(stepperDelayUs);
    CLK3_OFF;
    delayMicroseconds(stepperDelayUs);
}

void moveStepperForward(void)  { forwardStepper(); }
void moveStepperBackward(void) { backwardStepper(); }
void stepper3_CW(void)         { forwardStepper(); }
void stepper3_CCW(void)        { backwardStepper(); }
void forwardStepper3(void)     { forwardStepper(); }
void backwardStepper3(void)    { backwardStepper(); }

/* ====================================================================
 * FUNGSI PERGERAKAN BERSAMAAN (3 STEPPER SERENTAK)
 * ==================================================================== */

void forwardAllSteppers(void)
{
    DIR1_ON;
    DIR2_ON;
    DIR3_ON;

    CLK1_ON;
    CLK2_ON;
    CLK3_ON;
    delayMicroseconds(stepperDelayUs);

    CLK1_OFF;
    CLK2_OFF;
    CLK3_OFF;
    delayMicroseconds(stepperDelayUs);
}

void backwardAllSteppers(void)
{
    DIR1_OFF;
    DIR2_OFF;
    DIR3_OFF;

    CLK1_ON;
    CLK2_ON;
    CLK3_ON;
    delayMicroseconds(stepperDelayUs);

    CLK1_OFF;
    CLK2_OFF;
    CLK3_OFF;
    delayMicroseconds(stepperDelayUs);
}

void stopAllSteppers(void)
{
    CLK1_OFF;
    CLK2_OFF;
    CLK3_OFF;
}

/* ====================================================================
 * FUNGSI BERGERAK BERDASARKAN JUMLAH STEP TERTENTU (BLOCKING)
 * ==================================================================== */

void stepper1_Step(int32_t steps, uint32_t delay_us)
{
    if (steps > 0) {
        DIR1_ON;
    } else {
        DIR1_OFF;
        steps = -steps;
    }

    uint32_t d = (delay_us > 0) ? delay_us : stepperDelayUs;
    for (int32_t i = 0; i < steps; i++) {
        CLK1_ON;
        delayMicroseconds(d);
        CLK1_OFF;
        delayMicroseconds(d);
    }
}

void stepper2_Step(int32_t steps, uint32_t delay_us)
{
    if (steps > 0) {
        DIR2_ON;
    } else {
        DIR2_OFF;
        steps = -steps;
    }

    uint32_t d = (delay_us > 0) ? delay_us : stepperDelayUs;
    for (int32_t i = 0; i < steps; i++) {
        CLK2_ON;
        delayMicroseconds(d);
        CLK2_OFF;
        delayMicroseconds(d);
    }
}

void stepper3_Step(int32_t steps, uint32_t delay_us)
{
    if (steps > 0) {
        DIR3_ON;
    } else {
        DIR3_OFF;
        steps = -steps;
    }

    uint32_t d = (delay_us > 0) ? delay_us : stepperDelayUs;
    for (int32_t i = 0; i < steps; i++) {
        CLK3_ON;
        delayMicroseconds(d);
        CLK3_OFF;
        delayMicroseconds(d);
    }
}

