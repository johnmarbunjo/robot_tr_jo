/*
 * servo.h
 *
 * Driver kontrol motor servo DS3225 (50 Hz PWM) untuk STM32F407.
 * Konfigurasi 3 Motor Servo:
 *  - Servo 1: PE5  -> TIM9_CH1
 *  - Servo 2: PE6  -> TIM9_CH2
 *  - Servo 3: PB8  -> TIM10_CH1
 */

#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* Parameter Frekuensi & Pulsa DS3225 (50 Hz, Periode 20 ms) */
#define SERVO_TIMER_PRESCALER   168     // 168 MHz / 168 = 1 MHz (1 us per tick)
#define SERVO_TIMER_PERIOD      20000   // 20000 us = 20 ms -> 50 Hz
#define SERVO_PULSE_0_DEG       500     // Pulse width 0 derajat: 500 us (0.5 ms)
#define SERVO_PULSE_180_DEG     2500    // Pulse width 180 derajat: 2500 us (2.5 ms)

/* Definisi Pin & Timer Servo */
#define SERVO1_PIN              GPIO_PIN_5
#define SERVO1_PORT             GPIOE
#define SERVO1_CHANNEL          TIM_CHANNEL_1

#define SERVO2_PIN              GPIO_PIN_6
#define SERVO2_PORT             GPIOE
#define SERVO2_CHANNEL          TIM_CHANNEL_2

#define SERVO3_PIN              GPIO_PIN_8
#define SERVO3_PORT             GPIOB
#define SERVO3_CHANNEL          TIM_CHANNEL_1

extern TIM_HandleTypeDef htim9;
extern TIM_HandleTypeDef htim10;

/* ====================================================================
 * INISIALISASI
 * ==================================================================== */
void Servo_Init(void);

/* ====================================================================
 * FUNGSI KONTROL UTAMA (UNTUK DIPANGGIL DI MAIN.C SWITCH CASE)
 * ==================================================================== */
void forwardServo(void);       // Gerak ke 180 derajat (Servo 1)
void backwardServo(void);      // Gerak kembali ke 0 derajat (Servo 1)
void reverseServo(void);       // Alias backwardServo (0 derajat)
void toggleServo(void);        // Beralih antara 0 dan 180 derajat

/* Kontrol Khusus Servo 1 (PE5 - TIM9_CH1) */
void servo1_Forward(void);     // 180 derajat
void servo1_Backward(void);    // 0 derajat
void servo1_Toggle(void);

/* Kontrol Khusus Servo 2 (PE6 - TIM9_CH2) */
void servo2_Forward(void);     // 180 derajat
void servo2_Backward(void);    // 0 derajat
void servo2_Toggle(void);

/* Kontrol Khusus Servo 3 (PB8 - TIM10_CH1) */
void servo3_Forward(void);     // 180 derajat
void servo3_Backward(void);    // 0 derajat
void servo3_Toggle(void);

/* Kontrol Bersamaan (Semua Servo 1, 2, 3) */
void forwardAllServos(void);   // Semua servo ke 180 derajat
void backwardAllServos(void);  // Semua servo ke 0 derajat
void toggleAllServos(void);

/* Alias Tambahan */
void forwardServo1(void);
void backwardServo1(void);
void forwardServo2(void);
void backwardServo2(void);
void forwardServo3(void);
void backwardServo3(void);

/* ====================================================================
 * FUNGSI GENERIK & PARAMETER
 * ==================================================================== */
void Servo_SetAngle(uint8_t servoNum, uint8_t angle);      // servoNum: 1-3, angle: 0 atau 180
void Servo_SetPulse(uint8_t servoNum, uint16_t pulseUs);   // Set pulsa langsung dalam microsecond (500 - 2500 us)
uint8_t Servo_GetAngle(uint8_t servoNum);

#ifdef __cplusplus
}
#endif

#endif /* INC_SERVO_H_ */

