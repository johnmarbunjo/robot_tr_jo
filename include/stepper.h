/*
 * stepper.h
 *
 *  Created on: Nov 12, 2024
 *      Author: zakim
 */

#ifndef INC_STEPPER_H_
#define INC_STEPPER_H_

#include <stm32f4xx_hal.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#define STEPS_PER_REV 200
#define RPM 50
#define DEFAULT_STEP_DELAY_US 150

#define CLK1_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_SET)
#define CLK1_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET)
#define DIR1_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET)
#define DIR1_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET)

#define CLK2_ON HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET)
#define CLK2_OFF HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET)
#define DIR2_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET)
#define DIR2_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET)

#define CLK3_ON HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6, GPIO_PIN_SET)
#define CLK3_OFF HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6, GPIO_PIN_RESET)
#define DIR3_ON HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET)
#define DIR3_OFF HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET)

/* Pengaturan kecepatan (delay setengah periode pulsa CLK dalam us) */
void Stepper_SetDelay(uint32_t delay_us);
uint32_t Stepper_GetDelay(void);

/* Stepper 1 */
void moveStepperUp(void);
void moveStepperDown(void);
void stepper1_CW(void);
void stepper1_CCW(void);
void forwardStepper1(void);
void backwardStepper1(void);

/* Stepper 2 */
void moveStepperRight(void);
void moveStepperLeft(void);
void stepper2_CW(void);
void stepper2_CCW(void);
void forwardStepper2(void);
void backwardStepper2(void);

/* Stepper 3 */
void forwardStepper(void);
void backwardStepper(void);
void moveStepperForward(void);
void moveStepperBackward(void);
void stepper3_CW(void);
void stepper3_CCW(void);
void forwardStepper3(void);
void backwardStepper3(void);

/* Pergerakan serentak & stop */
void forwardAllSteppers(void);
void backwardAllSteppers(void);
void stopAllSteppers(void);
void stopStepper(void);

/* Pergerakan berdasarkan jumlah step (blocking) */
void stepper1_Step(int32_t steps, uint32_t delay_us);
void stepper2_Step(int32_t steps, uint32_t delay_us);
void stepper3_Step(int32_t steps, uint32_t delay_us);

///* Callback function type */
//typedef void (*StepperRun_T)(uint16_t step);
//
///* Stepper struct */
//typedef struct {
//    /* Stepper parameters */
//    uint16_t numberOfSteps;
//    uint32_t stepDelay;
//
//    /* Calculation parameters */
//    float angRatio;
//
//    /* GPIO pins */
//    GPIO_TypeDef *dirGPIO;
//    GPIO_TypeDef *clkGPIO;
//    uint16_t dirPIN;
//    uint16_t clkPIN;
//} Stepper;
//
///* Function prototypes */
//void Stepper_Init(Stepper *stepper, GPIO_TypeDef *dirGPIO, uint32_t dirPIN,
//                  GPIO_TypeDef *clkGPIO, uint32_t clkPIN,
//                  uint16_t numberOfSteps, uint16_t rpm);
//void Stepper_SetSpeed(Stepper *stepper, uint16_t rpm);
//void Stepper_Step(Stepper *stepper, int16_t step);
//void Stepper_StepWithCallback(Stepper *stepper, int16_t step, StepperRun_T func);
//void Stepper_StepAngle(Stepper *stepper, float ang);
//void Stepper_StepAngleWithCallback(Stepper *stepper, float ang, StepperRun_T func);
//void Stepper_Move(int32_t distanceData);


#endif /* INC_STEPPER_H_ */
