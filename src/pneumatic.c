/*
 * pneumatic.c
 *
 * Driver kontrol pneumatic / solenoid valve via modul relay untuk STM32F407.
 * Konfigurasi 4 Pneumatic:
 *  - PNEU1: PC0
 *  - PNEU2: PC1
 *  - PNEU3: PC2
 *  - PNEU4: PC3
 */

#include "pneumatic.h"

/**
  * @brief  Inisialisasi pin-pin pneumatic (PC0, PC1, PC2, PC3) sebagai GPIO_OUTPUT (Push-Pull).
  */
void Pneumatic_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Aktifkan clock Port C */
    __HAL_RCC_GPIOC_CLK_ENABLE();

    /* Kondisi awal relay OFF (LOW) */
    HAL_GPIO_WritePin(GPIOC, PNEU1_Pin | PNEU2_Pin | PNEU3_Pin | PNEU4_Pin, GPIO_PIN_RESET);

    /* Konfigurasi Pin PC0, PC1, PC2, PC3 sebagai Digital Output Push-Pull */
    GPIO_InitStruct.Pin = PNEU1_Pin | PNEU2_Pin | PNEU3_Pin | PNEU4_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

/* --- Pneumatic 1 (PC0) --- */
void pneu1_On(void)      { PNEU1_ON; }
void pneu1_Off(void)     { PNEU1_OFF; }
void pneu1_Toggle(void)  { PNEU1_TOGGLE; }

/* --- Pneumatic 2 (PC1) --- */
void pneu2_On(void)      { PNEU2_ON; }
void pneu2_Off(void)     { PNEU2_OFF; }
void pneu2_Toggle(void)  { PNEU2_TOGGLE; }

/* --- Pneumatic 3 (PC2) --- */
void pneu3_On(void)      { PNEU3_ON; }
void pneu3_Off(void)     { PNEU3_OFF; }
void pneu3_Toggle(void)  { PNEU3_TOGGLE; }

/* --- Pneumatic 4 (PC3) --- */
void pneu4_On(void)      { PNEU4_ON; }
void pneu4_Off(void)     { PNEU4_OFF; }
void pneu4_Toggle(void)  { PNEU4_TOGGLE; }

/**
  * @brief  Mengatur status pneumatic (1 - 4).
  * @param  pneuNumber: 1, 2, 3, atau 4
  * @param  state: 1 = ON, 0 = OFF
  */
void Pneumatic_Set(uint8_t pneuNumber, uint8_t state)
{
    GPIO_PinState pinState = (state != 0) ? GPIO_PIN_SET : GPIO_PIN_RESET;
    switch (pneuNumber) {
        case 1: HAL_GPIO_WritePin(PNEU1_GPIO_Port, PNEU1_Pin, pinState); break;
        case 2: HAL_GPIO_WritePin(PNEU2_GPIO_Port, PNEU2_Pin, pinState); break;
        case 3: HAL_GPIO_WritePin(PNEU3_GPIO_Port, PNEU3_Pin, pinState); break;
        case 4: HAL_GPIO_WritePin(PNEU4_GPIO_Port, PNEU4_Pin, pinState); break;
        default: break;
    }
}

/**
  * @brief  Toggle status pneumatic (1 - 4).
  */
void Pneumatic_Toggle(uint8_t pneuNumber)
{
    switch (pneuNumber) {
        case 1: PNEU1_TOGGLE; break;
        case 2: PNEU2_TOGGLE; break;
        case 3: PNEU3_TOGGLE; break;
        case 4: PNEU4_TOGGLE; break;
        default: break;
    }
}

/**
  * @brief  Mematikan semua pneumatic.
  */
void Pneumatic_AllOff(void)
{
    PNEU1_OFF;
    PNEU2_OFF;
    PNEU3_OFF;
    PNEU4_OFF;
}

/**
  * @brief  Menyalakan semua pneumatic.
  */
void Pneumatic_AllOn(void)
{
    PNEU1_ON;
    PNEU2_ON;
    PNEU3_ON;
    PNEU4_ON;
}

/**
  * @brief  Menyalakan pneumatic selama durasi tertentu (ms) lalu mematikannya kembali.
  * @param  pneuNumber: 1, 2, 3, atau 4
  * @param  duration_ms: Durasi aktif dalam milidetik
  */
void Pneumatic_Pulse(uint8_t pneuNumber, uint32_t duration_ms)
{
    Pneumatic_Set(pneuNumber, 1);
    HAL_Delay(duration_ms);
    Pneumatic_Set(pneuNumber, 0);
}

