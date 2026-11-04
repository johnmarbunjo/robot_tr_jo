/*
 * pneumatic.h
 *
 * Driver kontrol pneumatic / solenoid valve via modul relay untuk STM32F407.
 * Konfigurasi 4 Pneumatic:
 *  - PNEU1: PC0
 *  - PNEU2: PC1
 *  - PNEU3: PC2
 *  - PNEU4: PC3
 */

#ifndef INC_PNEUMATIC_H_
#define INC_PNEUMATIC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* ====================================================================
 * DEFINISI PIN PNEUMATIC (Modul Relay)
 * ==================================================================== */

#define PNEU1_Pin                GPIO_PIN_0
#define PNEU1_GPIO_Port          GPIOC
#define PNEU2_Pin                GPIO_PIN_1
#define PNEU2_GPIO_Port          GPIOC
#define PNEU3_Pin                GPIO_PIN_2
#define PNEU3_GPIO_Port          GPIOC
#define PNEU4_Pin                GPIO_PIN_3
#define PNEU4_GPIO_Port          GPIOC

/* Makro Kontrol Langsung (Sesuai format project Robot 1) */
#define PNEU1_ON                 HAL_GPIO_WritePin(PNEU1_GPIO_Port, PNEU1_Pin, GPIO_PIN_SET)
#define PNEU1_OFF                HAL_GPIO_WritePin(PNEU1_GPIO_Port, PNEU1_Pin, GPIO_PIN_RESET)
#define PNEU1_TOGGLE             HAL_GPIO_TogglePin(PNEU1_GPIO_Port, PNEU1_Pin)

#define PNEU2_ON                 HAL_GPIO_WritePin(PNEU2_GPIO_Port, PNEU2_Pin, GPIO_PIN_SET)
#define PNEU2_OFF                HAL_GPIO_WritePin(PNEU2_GPIO_Port, PNEU2_Pin, GPIO_PIN_RESET)
#define PNEU2_TOGGLE             HAL_GPIO_TogglePin(PNEU2_GPIO_Port, PNEU2_Pin)

#define PNEU3_ON                 HAL_GPIO_WritePin(PNEU3_GPIO_Port, PNEU3_Pin, GPIO_PIN_SET)
#define PNEU3_OFF                HAL_GPIO_WritePin(PNEU3_GPIO_Port, PNEU3_Pin, GPIO_PIN_RESET)
#define PNEU3_TOGGLE             HAL_GPIO_TogglePin(PNEU3_GPIO_Port, PNEU3_Pin)

#define PNEU4_ON                 HAL_GPIO_WritePin(PNEU4_GPIO_Port, PNEU4_Pin, GPIO_PIN_SET)
#define PNEU4_OFF                HAL_GPIO_WritePin(PNEU4_GPIO_Port, PNEU4_Pin, GPIO_PIN_RESET)
#define PNEU4_TOGGLE             HAL_GPIO_TogglePin(PNEU4_GPIO_Port, PNEU4_Pin)

/* ====================================================================
 * INISIALISASI
 * ==================================================================== */
void Pneumatic_Init(void);

/* ====================================================================
 * FUNGSI KONTROL INDIVIDUAL (MUDAH DIPANGGIL DI SWITCH CASE)
 * ==================================================================== */
void pneu1_On(void);
void pneu1_Off(void);
void pneu1_Toggle(void);

void pneu2_On(void);
void pneu2_Off(void);
void pneu2_Toggle(void);

void pneu3_On(void);
void pneu3_Off(void);
void pneu3_Toggle(void);

void pneu4_On(void);
void pneu4_Off(void);
void pneu4_Toggle(void);

/* ====================================================================
 * FUNGSI KONTROL GENERIK & GRUP
 * ==================================================================== */
void Pneumatic_Set(uint8_t pneuNumber, uint8_t state); // pneuNumber: 1-4, state: 1 (ON) / 0 (OFF)
void Pneumatic_Toggle(uint8_t pneuNumber);
void Pneumatic_AllOff(void);
void Pneumatic_AllOn(void);

/* Menyalakan pneumatic selama durasi tertentu (ms) lalu mematikannya */
void Pneumatic_Pulse(uint8_t pneuNumber, uint32_t duration_ms);

#ifdef __cplusplus
}
#endif

#endif /* INC_PNEUMATIC_H_ */

