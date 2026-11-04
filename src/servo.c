/*
 * servo.c
 *
 * Driver kontrol motor servo DS3225 (50 Hz PWM) untuk STM32F407.
 * Konfigurasi 3 Motor Servo:
 *  - Servo 1: PE5  -> TIM9_CH1
 *  - Servo 2: PE6  -> TIM9_CH2
 *  - Servo 3: PB8  -> TIM10_CH1
 */

#include "servo.h"

TIM_HandleTypeDef htim9;
TIM_HandleTypeDef htim10;

/* Status sudut saat ini untuk setiap servo (default 0 derajat) */
static uint8_t currentAngle[3] = {0, 0, 0};

/**
  * @brief  Inisialisasi Hardware Timer TIM9, TIM10 dan GPIO (PE5, PE6, PB8)
  *         dengan frekuensi kerja PWM 50 Hz (periode 20 ms).
  */
void Servo_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    TIM_OC_InitTypeDef sConfigOC = {0};

    /* 1. Aktifkan Clock GPIO */
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* 2. Konfigurasi GPIO PE5 (TIM9_CH1) & PE6 (TIM9_CH2) */
    GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF3_TIM9;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    /* 3. Konfigurasi GPIO PB8 (TIM10_CH1) */
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF3_TIM10;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* 4. Aktifkan Clock Timer TIM9 & TIM10 */
    __HAL_RCC_TIM9_CLK_ENABLE();
    __HAL_RCC_TIM10_CLK_ENABLE();

    /* 5. Konfigurasi Basis Waktu TIM9 (168 MHz APB2 timer clock -> Prescaler 168 = 1 MHz, ARR 20000 = 50 Hz) */
    htim9.Instance = TIM9;
    htim9.Init.Prescaler = SERVO_TIMER_PRESCALER - 1;
    htim9.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim9.Init.Period = SERVO_TIMER_PERIOD - 1;
    htim9.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim9.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_PWM_Init(&htim9);

    /* 6. Konfigurasi Basis Waktu TIM10 (168 MHz APB2 timer clock -> Prescaler 168 = 1 MHz, ARR 20000 = 50 Hz) */
    htim10.Instance = TIM10;
    htim10.Init.Prescaler = SERVO_TIMER_PRESCALER - 1;
    htim10.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim10.Init.Period = SERVO_TIMER_PERIOD - 1;
    htim10.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim10.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_PWM_Init(&htim10);

    /* 7. Konfigurasi Kanal PWM dengan posisi awal 0 derajat (500 us) */
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = SERVO_PULSE_0_DEG;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

    /* TIM9 Channel 1 & Channel 2 */
    HAL_TIM_PWM_ConfigChannel(&htim9, &sConfigOC, TIM_CHANNEL_1);
    HAL_TIM_PWM_ConfigChannel(&htim9, &sConfigOC, TIM_CHANNEL_2);

    /* TIM10 Channel 1 */
    HAL_TIM_PWM_ConfigChannel(&htim10, &sConfigOC, TIM_CHANNEL_1);

    /* 8. Mulai Output Sinyal PWM */
    HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim10, TIM_CHANNEL_1);

    currentAngle[0] = 0;
    currentAngle[1] = 0;
    currentAngle[2] = 0;
}

/**
  * @brief  Mengatur durasi pulsa PWM dalam mikrodetik (us).
  * @param  servoNum: 1, 2, atau 3
  * @param  pulseUs: Durasi pulsa (500 - 2500 us)
  */
void Servo_SetPulse(uint8_t servoNum, uint16_t pulseUs)
{
    if (pulseUs < SERVO_PULSE_0_DEG) pulseUs = SERVO_PULSE_0_DEG;
    if (pulseUs > SERVO_PULSE_180_DEG) pulseUs = SERVO_PULSE_180_DEG;

    switch (servoNum) {
        case 1:
            __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_1, pulseUs);
            break;
        case 2:
            __HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, pulseUs);
            break;
        case 3:
            __HAL_TIM_SET_COMPARE(&htim10, TIM_CHANNEL_1, pulseUs);
            break;
        default:
            break;
    }
}

/**
  * @brief  Mengatur sudut servo (0 derajat atau 180 derajat).
  * @param  servoNum: 1, 2, atau 3
  * @param  angle: Sudut target (0 - 180)
  */
void Servo_SetAngle(uint8_t servoNum, uint8_t angle)
{
    if (servoNum < 1 || servoNum > 3) return;

    if (angle > 180) angle = 180;

    /* Konversi sudut 0-180 derajat ke pulsa 500-2500 us */
    uint16_t pulse = SERVO_PULSE_0_DEG + ((uint32_t)angle * (SERVO_PULSE_180_DEG - SERVO_PULSE_0_DEG)) / 180;

    Servo_SetPulse(servoNum, pulse);
    currentAngle[servoNum - 1] = angle;
}

/**
  * @brief  Mendapatkan posisi sudut terakhir servo.
  */
uint8_t Servo_GetAngle(uint8_t servoNum)
{
    if (servoNum >= 1 && servoNum <= 3) {
        return currentAngle[servoNum - 1];
    }
    return 0;
}

/* ====================================================================
 * FUNGSI KONTROL INDIVIDUAL (0 <-> 180 DERAJAT)
 * ==================================================================== */

/* --- SERVO 1 (PE5) --- */
void servo1_Forward(void)   { Servo_SetAngle(1, 180); }
void servo1_Backward(void)  { Servo_SetAngle(1, 0); }
void servo1_Toggle(void)
{
    if (currentAngle[0] == 0) {
        servo1_Forward();
    } else {
        servo1_Backward();
    }
}

/* --- SERVO 2 (PE6) --- */
void servo2_Forward(void)   { Servo_SetAngle(2, 180); }
void servo2_Backward(void)  { Servo_SetAngle(2, 0); }
void servo2_Toggle(void)
{
    if (currentAngle[1] == 0) {
        servo2_Forward();
    } else {
        servo2_Backward();
    }
}

/* --- SERVO 3 (PB8) --- */
void servo3_Forward(void)   { Servo_SetAngle(3, 180); }
void servo3_Backward(void)  { Servo_SetAngle(3, 0); }
void servo3_Toggle(void)
{
    if (currentAngle[2] == 0) {
        servo3_Forward();
    } else {
        servo3_Backward();
    }
}

/* ====================================================================
 * FUNGSI KONTROL UTAMA & SEMUA SERVO
 * ==================================================================== */

void forwardServo(void)
{
    servo1_Forward();
}

void backwardServo(void)
{
    servo1_Backward();
}

void reverseServo(void)
{
    backwardServo();
}

void toggleServo(void)
{
    servo1_Toggle();
}

void forwardAllServos(void)
{
    servo1_Forward();
    servo2_Forward();
    servo3_Forward();
}

void backwardAllServos(void)
{
    servo1_Backward();
    servo2_Backward();
    servo3_Backward();
}

void toggleAllServos(void)
{
    servo1_Toggle();
    servo2_Toggle();
    servo3_Toggle();
}

/* Alias Tambahan */
void forwardServo1(void)   { servo1_Forward(); }
void backwardServo1(void)  { servo1_Backward(); }
void forwardServo2(void)   { servo2_Forward(); }
void backwardServo2(void)  { servo2_Backward(); }
void forwardServo3(void)   { servo3_Forward(); }
void backwardServo3(void)  { servo3_Backward(); }

