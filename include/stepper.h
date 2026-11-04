/*
 * stepper.h
 *
 * Driver motor stepper untuk STM32F407 (TB6560 3A Stepper Driver)
 * Konfigurasi 3 Motor Stepper:
 *  - Stepper 1: CLK = PC15, CW (DIR) = PC13
 *  - Stepper 2: CLK = PB13, CW (DIR) = PC5
 *  - Stepper 3: CLK = PD6,  CW (DIR) = PD4
 */

#ifndef INC_STEPPER_H_
#define INC_STEPPER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* Parameter Default Motor Stepper */
#define STEPS_PER_REV           200     // 1.8 derajat per step (full step)
#define DEFAULT_STEP_DELAY_US   1000    // Delay pulsa CLK default (microsecond)

/* ====================================================================
 * DEFINISI PIN STEPPER (Driver TB6560 3A)
 * ==================================================================== */

/* Stepper 1: PC15 (CLK), PC13 (CW/DIR) */
#define STEPPER1_CLK_PORT       GPIOC
#define STEPPER1_CLK_PIN        GPIO_PIN_15
#define STEPPER1_CW_PORT        GPIOC
#define STEPPER1_CW_PIN         GPIO_PIN_13

#define CLK1_ON                 HAL_GPIO_WritePin(STEPPER1_CLK_PORT, STEPPER1_CLK_PIN, GPIO_PIN_SET)
#define CLK1_OFF                HAL_GPIO_WritePin(STEPPER1_CLK_PORT, STEPPER1_CLK_PIN, GPIO_PIN_RESET)
#define DIR1_ON                 HAL_GPIO_WritePin(STEPPER1_CW_PORT, STEPPER1_CW_PIN, GPIO_PIN_SET)
#define DIR1_OFF                HAL_GPIO_WritePin(STEPPER1_CW_PORT, STEPPER1_CW_PIN, GPIO_PIN_RESET)
#define CW1_ON                  DIR1_ON
#define CW1_OFF                 DIR1_OFF

/* Stepper 2: PB13 (CLK), PC5 (CW/DIR) */
#define STEPPER2_CLK_PORT       GPIOB
#define STEPPER2_CLK_PIN        GPIO_PIN_13
#define STEPPER2_CW_PORT        GPIOC
#define STEPPER2_CW_PIN         GPIO_PIN_5

#define CLK2_ON                 HAL_GPIO_WritePin(STEPPER2_CLK_PORT, STEPPER2_CLK_PIN, GPIO_PIN_SET)
#define CLK2_OFF                HAL_GPIO_WritePin(STEPPER2_CLK_PORT, STEPPER2_CLK_PIN, GPIO_PIN_RESET)
#define DIR2_ON                 HAL_GPIO_WritePin(STEPPER2_CW_PORT, STEPPER2_CW_PIN, GPIO_PIN_SET)
#define DIR2_OFF                HAL_GPIO_WritePin(STEPPER2_CW_PORT, STEPPER2_CW_PIN, GPIO_PIN_RESET)
#define CW2_ON                  DIR2_ON
#define CW2_OFF                 DIR2_OFF

/* Stepper 3: PD6 (CLK), PD4 (CW/DIR) */
#define STEPPER3_CLK_PORT       GPIOD
#define STEPPER3_CLK_PIN        GPIO_PIN_6
#define STEPPER3_CW_PORT        GPIOD
#define STEPPER3_CW_PIN         GPIO_PIN_4

#define CLK3_ON                 HAL_GPIO_WritePin(STEPPER3_CLK_PORT, STEPPER3_CLK_PIN, GPIO_PIN_SET)
#define CLK3_OFF                HAL_GPIO_WritePin(STEPPER3_CLK_PORT, STEPPER3_CLK_PIN, GPIO_PIN_RESET)
#define DIR3_ON                 HAL_GPIO_WritePin(STEPPER3_CW_PORT, STEPPER3_CW_PIN, GPIO_PIN_SET)
#define DIR3_OFF                HAL_GPIO_WritePin(STEPPER3_CW_PORT, STEPPER3_CW_PIN, GPIO_PIN_RESET)
#define CW3_ON                  DIR3_ON
#define CW3_OFF                 DIR3_OFF

/* ====================================================================
 * INISIALISASI & KONFIGURASI
 * ==================================================================== */
void Stepper_Init(void);
void Stepper_SetDelay(uint32_t delay_us);
uint32_t Stepper_GetDelay(void);

/* ====================================================================
 * FUNGSI GERAK STEPPER TUNGGAL (UNTUK DIPANGGIL DI WHILE / SWITCH CASE)
 * Setiap pemanggilan menghasilkan 1 pulsa step. Cocok dipanggil
 * berulang kali di switch(receiveESP[0]).
 * ==================================================================== */

/* Stepper 1 */
void moveStepperUp(void);           // Stepper 1 CW
void moveStepperDown(void);         // Stepper 1 CCW
void stepper1_CW(void);
void stepper1_CCW(void);
void forwardStepper1(void);
void backwardStepper1(void);

/* Stepper 2 */
void moveStepperRight(void);        // Stepper 2 CW
void moveStepperLeft(void);         // Stepper 2 CCW
void stepper2_CW(void);
void stepper2_CCW(void);
void forwardStepper2(void);
void backwardStepper2(void);

/* Stepper 3 */
void forwardStepper(void);          // Stepper 3 CW (Contoh request: case 11)
void backwardStepper(void);         // Stepper 3 CCW
void moveStepperForward(void);
void moveStepperBackward(void);
void stepper3_CW(void);
void stepper3_CCW(void);
void forwardStepper3(void);
void backwardStepper3(void);

/* ====================================================================
 * FUNGSI GERAK BERSAMAAN (3 STEPPER SERENTAK)
 * ==================================================================== */
void forwardAllSteppers(void);
void backwardAllSteppers(void);
void stopAllSteppers(void);

/* ====================================================================
 * FUNGSI GERAK DENGAN JUMLAH STEP TERTENTU (BLOCKING)
 * ==================================================================== */
void stepper1_Step(int32_t steps, uint32_t delay_us);
void stepper2_Step(int32_t steps, uint32_t delay_us);
void stepper3_Step(int32_t steps, uint32_t delay_us);

#ifdef __cplusplus
}
#endif

#endif /* INC_STEPPER_H_ */

