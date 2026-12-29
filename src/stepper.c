/*
 * stepper.c
 *
 * Logika pergerakan motor stepper untuk STM32F407 (TB6560 3A Stepper Driver)
 * Konfigurasi pin tetap dikelola oleh gpio.c / stepper.h:
 *  - Stepper 1: CLK = PC15, CW (DIR) = PC13
 *  - Stepper 2: CLK = PB13, CW (DIR) = PC5
 *  - Stepper 3: CLK = PD6,  CW (DIR) = PD4
 */

#include "stepper.h"
#include "utils.h"

/* Kecepatan default delay pulsa (microsecond) */
static uint32_t stepperDelayUs = DEFAULT_STEP_DELAY_US;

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

void stopStepper(void)
{
    stopAllSteppers();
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
