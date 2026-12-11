# Panduan Agen — Firmware Robot robot_tr_jo

Dokumen ini adalah acuan perubahan firmware. Ia menjelaskan keadaan kode **saat ini**, bukan konfigurasi yang direncanakan. Jangan mengubah pin, timer, atau arsitektur hanya berdasarkan dokumen ini tanpa memeriksa sumber dan dokumentasi resmi STM32F407VGT6.

## 1. Ringkasan Proyek

Firmware C ini berjalan pada STM32F407VGT6 dengan STM32Cube HAL, dibangun oleh PlatformIO. Robot mempunyai empat motor PG45 yang dikendalikan empat driver BTS7960, tiga servo DS3225, tiga stepper dengan TB6560, empat relay pneumatic, dan komunikasi dengan ESP32 melalui USART2.

Subsistemnya adalah aplikasi utama dan komunikasi (main.c), PWM/kinematika motor roda (invicto_motor.c), PWM servo (servo.c), GPIO stepper (stepper.c), relay pneumatic (pneumatic.c), serta inisialisasi Cube/HAL (tim.c, gpio.c, usart.c, dan file MSP/IRQ).

> Status penting: belum ada konfigurasi timer/GPIO encoder, pembacaan counter, perhitungan kecepatan roda, atau PID. Nilai yang keluar dari inverse kinematics saat ini langsung menjadi nilai compare PWM.

## 2. Struktur Direktori

| Lokasi | Tanggung jawab |
| --- | --- |
| src/ | Implementasi aplikasi, driver, inisialisasi Cube/HAL, dan ISR. |
| include/ | Header publik, handle peripheral, prototipe, dan definisi pin. |
| lib/ | Tempat library privat PlatformIO; saat ini hanya README. |
| test/ | Tempat unit test PlatformIO; saat ini hanya README, belum ada test. |
| platformio.ini | Environment genericSTM32F407VGT6, platform ststm32, framework stm32cube, ST-Link. |

Modul utama: invicto_motor memetakan roda dan menghitung kinematika; servo, stepper, dan pneumatic menangani aktuator non-roda; utils menyediakan utilitas umum termasuk delay mikrodetik berbasis DWT.

## 3. Arsitektur Firmware Saat Ini

### Startup dan loop utama

Urutan di src/main.c adalah:

1. HAL_Init(), SystemClock_Config() (HSE/PLL; SYSCLK 168 MHz; APB1 /4, APB2 /2).
2. MX_GPIO_Init(), MX_TIM2_Init(), MX_TIM4_Init(), MX_TIM12_Init(), kemudian MX_USART2_UART_Init().
3. Memulai delapan PWM BTS, lalu Stepper_Init(), Pneumatic_Init(), dan Servo_Init().
4. Mengirim perintah nol dengan Inverse_Kinematics_Mecanum(0,0,0,0), lalu mengaktifkan receive interrupt satu byte: HAL_UART_Receive_IT().

Loop yang **aktif** adalah uji motor: maju dengan nilai Vx=100 selama 5 s, mundur selama 6 s, lalu nol, dan berulang. Karena HAL_Delay() bersifat blocking, loop ini bukan loop kendali periodik dan respons aplikasi tertunda. Kode switch (receiveESP[0]) untuk perintah ESP32 (motor/stepper/pneumatic/servo) ada tetapi dikomentari seluruhnya; ia tidak dieksekusi pada build saat ini. Di dalam blok itu, kondisi default memberikan pulsa decay berlawanan arah berdasarkan Selection, menunggu 500 ms, kemudian mengirim nol.

setMotorSpeedBTS(..., 0) mematikan kedua kanal PWM, sehingga motor berhenti/coast. Jangan menyamakan ini dengan braking elektrik tanpa verifikasi driver dan wiring.

### USART dan interrupt

USART2 dikonfigurasi 115200, 8N1, TX/RX pada PA2/PA3 AF7 (src/usart.c, src/stm32f4xx_hal_msp.c). NVIC mengaktifkan USART2_IRQn prioritas 0. USART2_IRQHandler() meneruskan ke HAL; HAL_UART_RxCpltCallback() di main.c hanya melakukan re-arm receive satu byte ke receiveESP[0].

ISR lain yang ada hanyalah exception Cortex-M dan SysTick (HAL_IncTick()) di src/stm32f4xx_it.c. Jaga callback UART dan ISR timer kelak tetap singkat: jangan menjalankan kinematika, PID penuh, HAL_Delay(), atau operasi blocking di dalam ISR. Jika data bersama ISR dan main loop bertambah lebih dari satu byte, desain aksesnya dengan volatile bila tepat dan mekanisme atomik/snapshot agar tidak terjadi race condition.

### Aliran motor dan kinematika

Inverse_Kinematics_Mecanum(), Inverse_Kinematics_Omni(), dan varian _Decay() di src/invicto_motor.c menghitung empat nilai roda (dengan faktor kalibrasi yang sudah ada), mengonversinya ke int, lalu langsung memanggil setMotorSpeedBTS() empat kali. Fungsi itu memakai tanda nilai: positif mengisi RPWM/forward dan menolkan LPWM/backward; negatif sebaliknya; nol menolkan keduanya. Tidak ada normalisasi atau clamp terhadap ARR saat ini.

Untuk PID nanti, pertahankan pemisahan tanggung jawab berikut:

~~~text
perintah robot (Vx, Vy, W)
        -> inverse kinematics -> target tiap roda
        -> PID tiap motor <- actual speed <- counter encoder tiap motor
        -> PWM bertanda/dibatasi -> BTS7960 -> motor
~~~

Inverse kinematics hanya menghasilkan setpoint roda; ia tidak membaca encoder dan tidak menulis PWM saat arsitektur PID diterapkan. Modul encoder hanya mengambil counter/delta; modul estimasi speed melakukan konversi satuan; modul PID menghitung output; satu lapisan output motor tetap menangani tanda arah RPWM/LPWM, clamp nilai compare, dan stop aman.

## 4. Pemetaan Peripheral dan Pin

### Sudah dikonfigurasi/digunakan

| Peripheral / fungsi | GPIO dan channel | Konfigurasi / catatan | Sumber |
| --- | --- | --- | --- |
| Motor 1 BTS7960 | RPWM PB3 TIM2_CH2; LPWM PA15 TIM2_CH1 | PWM TIM2, PSC 83, ARR 999 | tim.c, invicto_motor.c |
| Motor 2 BTS7960 | RPWM PB7 TIM4_CH2; LPWM PB6 TIM4_CH1 | PWM TIM4, PSC 83, ARR 999 | idem |
| Motor 3 BTS7960 | RPWM PB10 TIM2_CH3; LPWM PB11 TIM2_CH4 | PWM TIM2, PSC 83, ARR 999 | idem |
| Motor 4 BTS7960 | RPWM PB15 TIM12_CH2; LPWM PB14 TIM12_CH1 | PWM TIM12, PSC 83, ARR 999 | idem |
| Servo 1 | PE5 TIM9_CH1 | PWM 50 Hz, 1 µs/tick, pulse 500–2500 µs | servo.c |
| Servo 2 | PE6 TIM9_CH2 | Sama seperti servo 1 | servo.c |
| Servo 3 | PB8 TIM10_CH1 | Sama seperti servo 1 | servo.c |
| Stepper 1 TB6560 | PC15 CLK, PC13 DIR | GPIO output; pulsa blocking DWT | stepper.c, stepper.h |
| Stepper 2 TB6560 | PB13 CLK, PC5 DIR | GPIO output; pulsa blocking DWT | idem |
| Stepper 3 TB6560 | PD6 CLK, PD4 DIR | GPIO output; pulsa blocking DWT | idem |
| Relay pneumatic 1–4 | PC0, PC1, PC2, PC3 | GPIO output push-pull | pneumatic.c, gpio.c |
| ESP32 | PA2 USART2_TX, PA3 USART2_RX | AF7; RX interrupt aktif | usart.c, stm32f4xx_hal_msp.c |

MX_GPIO_Init() mengaktifkan clock GPIO H/C/A/B/D; Servo_Init() mengaktifkan GPIO E dan timer servo secara mandiri. Konfigurasi GPIO timer motor di HAL_TIM_MspPostInit() memakai AF open-drain dengan pull-down; pertahankan hingga kebutuhan elektrik BTS7960 diverifikasi.

### Encoder — belum dikonfigurasi

Tidak ada handle, MX_TIMx_Init, pin AF, clock, start encoder, IRQ, atau modul encoder/PID. Kandidat yang harus diverifikasi dari permintaan hardware:

| Encoder | Kandidat yang diberikan | Status |
| --- | --- | --- |
| Motor 1 | PE9 TIM1_CH1 + PE11 TIM1_CH2 | Belum dikonfigurasi; perlu verifikasi AF/paket dan wiring. |
| Motor 2 | PA6 TIM3_CH1 + PA7 TIM3_CH2 | Belum dikonfigurasi; perlu verifikasi. |
| Motor 3 | PC6 TIM8_CH1 + PC7 TIM8_CH2 | Belum dikonfigurasi; perlu verifikasi. |
| Motor 4 | PA0 TIM5_CH1 + PA1 TIM5_CH2 | Belum dikonfigurasi; perlu verifikasi AF/paket dan wiring. |

Jangan menandai baris ini sebagai alokasi aktif dan jangan memakai pin timer motor, servo, stepper, pneumatic, atau USART di atas. Sebelum mengaktifkannya, cek datasheet pinout serta reference manual STM32: mode encoder timer memerlukan pasangan channel yang benar, empat timer independen, dan bebas konflik pada board/wiring nyata.

## 5. Pedoman PID dan Encoder PG45

Setiap motor wajib mempunyai state PID sendiri. Setpoint berasal dari hasil inverse kinematics; actual speed harus berasal dari encoder motor yang sama; output PID menjadi besar PWM bertanda. Batasi magnitudo output ke ARR timer yang dipakai (saat ini 999 untuk PWM BTS) sebelum menulis CCR. Tanda output tetap menentukan kanal RPWM atau LPWM, bukan sekadar mengubah duty satu kanal.

Sebelum implementasi, konfirmasi dan dokumentasikan:

- spesifikasi encoder PG45, level listrik dan wiring channel A/B;
- arti PPR/CPR, resolusi sesudah decoding quadrature, serta posisi encoder terhadap gearbox dan gear ratio menuju roda;
- satuan setpoint/actual speed. Jangan menganggap PPR datasheet sama dengan count per putaran roda;
- timer/pin AF mode encoder yang benar untuk STM32F407VGT6, empat pasangan independen, ukuran counter, serta strategi overflow/underflow dan arah;
- periode sampling terukur untuk delta count dan PID, serta metode timestamp;
- gain PID, limit integral/output, dan respons arah terbalik. Gain tidak boleh ditebak atau disalin tanpa uji hardware.

Gunakan counter bertipe lebar yang memadai (int32_t/uint32_t sesuai desain) dan hitung delta dengan aman terhadap wrap. Pilih scheduler kontrol periodik (non-blocking) dan ukur dt; jangan mengandalkan HAL_Delay() di jalur kontrol motor. ISR timer, jika dipakai sebagai pemicu, cukup memberi tick/mengambil snapshot singkat; pekerjaan yang lebih berat harus ditata agar tidak mengganggu USART dan interrupt lain.

## 6. Aturan Pengodean

- Gunakan C dan STM32 HAL dengan pemisahan .h/.c yang sudah berlaku.
- Baca modul terkait sebelum mengubahnya; hindari duplikasi API dan gunakan nama yang konsisten dengan modul yang ada.
- Pisahkan driver hardware, estimasi kecepatan, algoritma kontrol, dan kinematika. Jangan menyatukan pembacaan encoder/PID ke invicto_motor.c tanpa rancangan antarmuka yang jelas.
- Hindari delay blocking untuk control-loop; fungsi stepper dan Pneumatic_Pulse() saat ini memang blocking, sehingga jangan dipanggil dari jalur PID/ISR.
- Pertahankan fungsi/peripheral yang tidak terkait. Jangan mengalokasikan ulang timer, pin, DMA, atau IRQ tanpa audit konflik lengkap.
- Perlakukan data ISR/main-loop sebagai data bersama: dokumentasikan ownership, atomicity, dan kebutuhan volatile/critical section.
- File Cube-generated (main.c, tim.c, gpio.c, usart.c, MSP, ISR) berisi blok USER CODE; pertahankan struktur dan jangan menghapus isi blok tersebut sembarangan.
- Jangan membuat angka hardware, skala kecepatan, PPR, gear ratio, periode sampling, atau gain PID yang belum diverifikasi. Tandai sebagai parameter yang perlu konfirmasi.

## 7. Build dan Pengujian

Dari root proyek ini jalankan:

~~~sh
pio run -e genericSTM32F407VGT6
pio test -e genericSTM32F407VGT6
~~~

Environment yang benar adalah [env:genericSTM32F407VGT6] di platformio.ini. Tidak ada test yang diimplementasikan saat ini, sehingga perintah kedua terutama memeriksa konfigurasi test. Setelah menambah peripheral, periksa platformio.ini, header/handle terkait, init Cube/HAL, MSP clock dan GPIO AF, NVIC/IRQ bila dipakai, serta konflik dengan tabel pin di atas. Build sukses tidak menggantikan uji PWM, arah motor, encoder, dan keselamatan pada hardware.

## 8. Prosedur Wajib untuk Codex

Untuk setiap permintaan fitur:

1. Pelajari file yang berhubungan serta alur pemanggilannya terlebih dahulu.
2. Sebutkan file yang akan diubah, alasan, peripheral, dan konflik pin/timer/DMA/IRQ yang telah diperiksa sebelum perubahan besar.
3. Jelaskan rancangan (terutama batas modul, data bersama, dan waktu sampling) sebelum menulis implementasi besar.
4. Gunakan dokumentasi resmi STM32 untuk register, timer, dan alternate function; jangan menebak konfigurasi hardware yang belum ada.
5. Pertahankan perilaku lama yang tidak terkait; bila harus berubah, jelaskan alasan dan dampaknya.
6. Setelah perubahan, jalankan build PlatformIO dan laporkan file berubah, alasan, hasil build, serta pengujian hardware/parameter yang masih perlu diverifikasi.

## 9. Temuan yang Perlu Dijaga

- Kode aktif memblokir hingga 11 s per siklus uji motor; penerimaan UART tetap di-IRQ tetapi perintah tidak diproses karena switch dikomentari.
- setMotorSpeedBTS() belum melakukan clamp ke ARR 999; setpoint kinematika dapat menghasilkan compare di luar rentang yang dimaksudkan.
- HAL_TIM_PWM_MspInit() di src/stm32f4xx_hal_msp.c mengaktifkan TIM2 tetapi men-disable TIM4/TIM12 pada cabangnya. Jalur init saat ini juga memiliki HAL_TIM_Base_MspInit() yang mengaktifkan ketiganya, namun inkonsistensi ini perlu diaudit sebelum mengubah urutan inisialisasi atau meregenerasi Cube.
