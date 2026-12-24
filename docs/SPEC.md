# Đặc Tả Kỹ Thuật (SPEC) & Kế Hoạch 2 Sprint
## Dự án: F1 2D Day-Night Arcade Racer (STM32F429I-DISC1 — C thuần + FreeRTOS)

- **Môn học:** IT4210E — Hệ thống nhúng (SoICT — HUST), nhóm 3 thành viên
- **Phiên bản spec:** 2.0 (24/12/2026), thay cho bản 3 thành viên ngày 23/12/2026. Thay đổi: xem [Mục 9](#9-lịch-sử-thay-đổi)
- **Cách đọc:** mỗi yêu cầu có mã `FR`/`NFR` (Mục 2), mỗi mã có ít nhất một bài nghiệm thu `AT` (Mục 6). Việc nào không gắn với mã nào thì không thuộc Sprint 1.

| Vai trò | Nhánh Git | Phụ trách |
|---|---|---|
| **TV1 — Đồ họa** | `feat/graphics` | Driver màn hình `ili9341`, bộ vẽ `f1_render` |
| **TV2 — Logic game & Tích hợp** | `feat/game-logic` | `f1_game`, hợp đồng `f1_types.h`, nghiệm thu, tổng hợp báo cáo & video |
| **TV3 — Phần cứng, Driver & RTOS** | `feat/drivers-rtos` | `.ioc`, `main.c`, `f1_input`, `f1_audio_sys`, đấu mạch |

---

## 1. Phạm vi & sản phẩm bàn giao

**Sprint 1** là bản nộp. **Sprint 2** là phần nâng cấp, chỉ bắt đầu sau khi Sprint 1 đạt đủ `AT` và đã gắn tag. Dự án không dùng TouchGFX, LTDC hay SDRAM, đúng theo bản mô tả dự án đã chốt.

| Mã | Sản phẩm | Điều kiện "xong" | Phụ trách |
|---|---|---|---|
| **D1** | Mã nguồn + `.ioc` trên `main`, tag `v1.0-sprint1-release` | Clone mới, build ra 0 lỗi; không cảnh báo trong file nhóm tự viết | TV2 (tag), cả nhóm |
| **D2** | Mạch chạy thật trên kit | Đạt toàn bộ `AT` ở Mục 6 | TV3 |
| **D3** | Biên bản nghiệm thu | Bảng Mục 6 điền đủ kết quả, ngày, người đo | TV2 |
| **D4** | Báo cáo phần cứng + phần mềm | Có sơ đồ đấu nối, sơ đồ task/queue, máy trạng thái, kết quả `AT`; mỗi người viết phần mình | TV2 tổng hợp |
| **D5** | Video demo dự phòng 60 giây | Quay trên bản đã gắn tag, thấy đủ Ngày/Đêm, DRS, va chạm, UART, Standby | TV2 |

---

## 2. Yêu cầu

Cột **Nguồn**: *Đề* = yêu cầu chung hoặc nhóm đề tài game của giảng viên; *MT* = bản mô tả dự án đã chốt; *Ch.n* = kiến thức chương n.

### 2.1 Chức năng

| Mã | Yêu cầu | Nguồn | Phụ trách | Nghiệm thu |
|---|---|---|---|---|
| **FR-01** | Lái trái/phải và tăng/giảm tốc bằng joystick, có vùng chết | Đề, MT, Ch.5 | TV3, TV2 | AT-01 |
| **FR-02** | Đường cuộn theo tốc độ, lề đỏ-trắng, khúc cua ngẫu nhiên từ RNG phần cứng | MT | TV1, TV2 | AT-04, AT-08 |
| **FR-03** | Chạm lề cỏ thì bị giảm tốc | MT | TV2 | AT-05 |
| **FR-04** | Xe đối thủ sinh ngẫu nhiên từ RNG phần cứng; va chạm AABB trừ 1 trong 3 mạng | Đề, MT | TV2 | AT-04, AT-05 |
| **FR-05** | Bấm `PA0` khi năng lượng DRS đầy thì tăng tốc trong thời gian ngắn | MT, Ch.3 | TV2, TV3 | AT-03 |
| **FR-06** | Che quang trở thì chuyển Đua Đêm có đèn pha, bỏ che thì về Ngày, không chớp tắt | Đề, MT, Ch.5 | TV3, TV1 | AT-02 |
| **FR-07** | Buzzer đổi cao độ theo tốc độ, có âm riêng cho DRS và va chạm | Đề, MT, Ch.3 | TV3 | AT-03, AT-05 |
| **FR-08** | `PG13` báo DRS sẵn sàng/đang bật, `PG14` báo va chạm | MT, Ch.3 | TV3 | AT-03, AT-05 |
| **FR-09** | HUD hiện tốc độ, điểm, kỷ lục, mạng, DRS | MT | TV1 | AT-05, AT-08 |
| **FR-10** | Mỗi lượt đua gửi 1 dòng thống kê qua UART: tốc độ tối đa, quãng đường, Ngày/Đêm, điểm, kỷ lục | MT, Ch.4 | TV3 | AT-06 |
| **FR-11** | Giữ kỷ lục qua Reset và Standby bằng RTC Backup Registers. **Không** bảo đảm giữ khi rút cáp USB (C1) | MT, Ch.6 | TV3 | AT-07 |
| **FR-12** | Tắt máy từ Menu vào Standby, bấm `PA0` thì khởi động lại sạch | MT, Ch.6 | TV3, TV1 | AT-07 |

### 2.2 Phi chức năng

| Mã | Yêu cầu | Nghiệm thu |
|---|---|---|
| **NFR-01** | Vẽ trung bình ≥ 25 khung/giây khi đang đua | AT-08 |
| **NFR-02** | Chạy liên tục ≥ 10 phút không treo, không HardFault; mỗi task còn dư ≥ 20% stack | AT-09 |
| **NFR-03** | Task không gọi `HAL_Delay()`; ISR không vẽ LCD, không gửi UART | AT-10 |
| **NFR-04** | `f1_game.c` không include HAL/FreeRTOS, biên dịch và test được trên PC | AT-11 |

### 2.3 Kiến thức môn học được dùng

| Chương | Thể hiện trong dự án | Người trình bày chính |
|---|---|---|
| Ch. 1–2 | Tương tác thời gian thực với người và môi trường; phân áp LDR, chống dội phím, hạn dòng buzzer | TV3 |
| Ch. 3 | GPIO, `EXTI0`, `TIM6` (HAL timebase), `TIM2` (đếm 1 µs), `TIM9` PWM | TV3 |
| Ch. 4 | Driver `ILI9341` qua `SPI5` (TV1); `USART1` 115200 8N1 (TV3) | TV1, TV3 |
| Ch. 5 | `ADC1` quét 3 kênh + DMA vòng | TV3 |
| Ch. 6 | Standby, `WKUP`, RTC Backup Registers | TV3 |
| Ch. 7 | FreeRTOS qua CMSIS-OS2: 3 task, 1 queue | TV3, cả nhóm |
| Riêng F429 | RNG phần cứng | TV2 |

---

## 3. Phần cứng (khóa cuối Ngày 1)

### 3.1 Công cụ & cây xung nhịp

- Cả nhóm dùng **cùng một bản CubeMX** và **STM32Cube FW_F4 V1.28.3** (bản mà các bài lab đang dùng), để `.ioc` không bị đổi phiên bản qua lại.
- **HSE = 8 MHz.** CubeMX mặc định 25 MHz và phần lớn `.ioc` của bài lab còn để 25, nên phải sửa tay.

| Thông số | Giá trị | Kết quả |
|---|---|---|
| PLL | `M=4, N=180, P=2, Q=8`, bật Over-Drive | `SYSCLK = 180 MHz`, `PLL48CLK = 45 MHz` (đủ cho RNG; không dùng USB) |
| APB1 | `/4` | 45 MHz, timer 90 MHz |
| APB2 | `/2` | 90 MHz, timer 180 MHz |

### 3.2 Bảng chân

| Ngoại vi | Chân | Cấu hình CubeMX | Ghi chú |
|---|---|---|---|
| LCD ILI9341 | `PF7` SCK, `PF8` MISO, `PF9` MOSI | `SPI5` Master Full-Duplex, Mode 0, 8-bit, MSB trước | Có sẵn trên kit. Tốc độ: Mục 3.5 |
| LCD điều khiển | `PC2` CSX, `PD13` WRX/DCX, `PD12` RDX | `GPIO_Output`, mặc định High | Giữ `PD12 = 1` |
| Khóa Gyro | `PC1` NCS_MEMS_SPI | `GPIO_Output`, mặc định **High** | **Bắt buộc**, vì gyro dùng chung bus `SPI5` |
| Joystick X (lái) | `PA5` | `ADC1_IN5`, Rank 1 | Cùng 2 chân với bài lab nhưng **đảo trục**: slide Ch.5 nối X→`PC3`, Y→`PA5` |
| Joystick Y (ga/phanh) | `PC3` | `ADC1_IN13`, Rank 2 | Như trên |
| Quang trở LDR | `PA3` | `ADC1_IN3`, Rank 3 | `3V → LDR → PA3 → 10 kΩ → GND` (sáng → áp cao). `PA3` cũng là đường `LCD_B5`, trống vì không dùng LTDC |
| Nút DRS / Wake-up | `PA0` | `GPIO_EXTI0`, cạnh lên, No pull | Kit có sẵn pull-down; cũng là `WKUP` |
| LED | `PG13` xanh, `PG14` đỏ | `GPIO_Output` | |
| Buzzer thụ động | `PE5` | `TIM9_CH1` PWM | Nối tiếp điện trở **330 Ω** |
| UART | `PA9` TX, `PA10` RX | `USART1` 115200-8-N-1 | Xem quy tắc 3 bên dưới |
| Backup / ngẫu nhiên | — | `RTC` nguồn `LSI`, `RNG` | |

**Quy tắc đấu nối**
1. **Cấp joystick và module LDR bằng chân `3V` của kit, không dùng `5V`** (kể cả khi chân module in chữ `+5V`). Chân đang ở chế độ analog không chịu được 5 V.
2. **Buzzer phải có điện trở 330 Ω nối tiếp**: dòng tối đa khoảng 10 mA, dưới giới hạn tuyệt đối 25 mA của một chân.
3. **UART ưu tiên cổng COM ảo của ST-LINK** qua chính cáp USB của kit, vì trên DISC1 `PA9/PA10` đã nối sẵn vào ST-LINK. Nếu phải dùng USB-TTL thì chỉ nối `PA9 → RX` và `GND`; không nối vào `PA10` vì ST-LINK đang lái chân đó.

### 3.3 ADC1 + DMA

- `ADC1`: 12-bit, **clock `PCLK2/4` = 22,5 MHz** (`/2` cho 45 MHz, vượt mức 30 MHz trong slide Ch.5), `Scan`, `Continuous` và `DMA Continuous Requests` = Enable, 3 kênh, 144 cycles mỗi kênh.
- `DMA2_Stream0` Channel 0: Peripheral→Memory, Circular, Memory Increment, Half Word → `uint16_t g_adc_dma_buf[3]`.
- **Tắt ngắt `DMA2_Stream0`**: trong NVIC bỏ chọn *Force DMA channels Interrupts* rồi tắt dòng này. Một vòng quét chỉ mất 20,8 µs, nên nếu để mặc định như bài lab, CPU phải xử lý khoảng 96.000 ngắt/giây. `InputTask` chỉ cần đọc bộ đệm.

### 3.4 Timer

| Timer | Cấu hình | Dùng cho |
|---|---|---|
| `TIM6` | HAL Timebase | `HAL_GetTick()`; SysTick dành cho FreeRTOS |
| `TIM2` (bộ đếm 32-bit) | `PSC = 90-1`, `ARR = 0xFFFFFFFF` → **1 µs/tick** | Đo phản xạ Sprint 2: `reaction_ms = (t2 - t1) / 1000` |
| `TIM9_CH1` | `PSC = 180-1` → 1 µs/tick; `ARR = 1000000/f - 1`; `CCR1 = (ARR + 1)/2`; bật Auto-reload preload | Buzzer |

- Prescaler của mọi timer chỉ có 16 bit (tối đa 65535), kể cả `TIM2`. Vì vậy **không thể** đặt `PSC = 90000-1` để có tick 1 ms.
- `now_ms` truyền vào `F1_Game_Step()` lấy từ `HAL_GetTick()`, không lấy `TIM2->CNT / 1000`, vì giá trị này nhảy về 0 sau khoảng 71 phút.

### 3.5 SPI5 & ngân sách điểm ảnh

Datasheet ILI9341 ghi tốc độ ghi tối đa 10 MHz (theo ghi chú trong BSP của ST; BSP chạy 5,6 MHz). Các mức cao hơn là ép xung, phải thử trên kit thật.

| Prescaler | SCK | Vẽ cả màn hình 240×320 | Vẽ 12.000 px |
|---|---|---:|---:|
| `/16` | 5,625 MHz (đúng datasheet) | 218 ms | 34 ms |
| **`/8`** (mức khởi đầu) | 11,25 MHz | 109 ms | 17 ms |
| `/4` | 22,5 MHz | 55 ms | 8,5 ms |

Số trên là thời gian truyền lý thuyết, chưa tính phần xử lý của HAL. Hệ quả:
- **Không vẽ lại cả màn hình khi đang đua.** Mỗi khung chỉ vẽ phần thay đổi, **tối đa 12.000 px**. Ước tính lề, vạch, dịch đường và 4 vật thể cần khoảng 9.500 px.
- Chỉ vẽ toàn màn hình khi đổi trạng thái game hoặc đổi Ngày/Đêm (khựng khoảng 0,1 giây, chấp nhận được).
- `HAL_SPI_Transmit()` nhận tối đa 65.535 byte mỗi lần, còn cả màn hình là 153.600 byte, nên phải chia nhỏ.

---

## 4. Phần mềm

### 4.1 Sở hữu file & API

Kiểu dữ liệu chung nằm ở [`Core/Inc/f1_types.h`](../Core/Inc/f1_types.h). Muốn đổi file này sau Ngày 1 phải có TV2 sửa và cả nhóm đồng ý.

```c
/* TV1 — ili9341.h, f1_render.h */
void     ILI9341_Init(void);
void     ILI9341_FillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t rgb565); /* tự cắt biên */
void     ILI9341_DrawString(int16_t x, int16_t y, const char *s, uint16_t fg, uint16_t bg);
void     ILI9341_Sleep(void);                              /* Display OFF + Sleep IN, gọi trước Standby */
void     F1_Render_Init(void);
void     F1_Render_Draw(const F1_FrameState_t *frame);

/* TV2 — f1_game.h (không include HAL/FreeRTOS) */
void     F1_Game_Init(F1_FrameState_t *st, uint32_t best_score);
void     F1_Game_Step(F1_FrameState_t *st, const F1_Input_t *in, uint32_t rng_val, uint32_t now_ms);

/* TV3 — f1_input.h, f1_audio_sys.h */
void     F1_Input_Init(void);
void     F1_Input_Sample(void);                            /* InputTask gọi mỗi 15 ms */
void     F1_Input_Consume(F1_Input_t *out);                /* GameTask gọi; đọc xong thì xóa cờ bấm */
void     F1_Input_OnExtiButton(void);                      /* gọi từ callback EXTI0 */
void     F1_Audio_Update(const F1_FrameState_t *frame);    /* buzzer + PG13/PG14 */
void     F1_Sys_SendTelemetryUART(const F1_FrameState_t *frame);
uint32_t F1_Sys_LoadBestScore(void);
void     F1_Sys_SaveBestScore(uint32_t best_score);
void     F1_Sys_EnterStandby(void);                        /* không quay về */
```

**Quy tắc Git:** chỉ TV3 sửa `.ioc` và `main.c` (kể cả lúc tích hợp Ngày 5; người khác gửi yêu cầu cho TV3). Code tự viết trong file do CubeMX sinh phải nằm giữa cặp `USER CODE BEGIN/END`.

### 4.2 Task & queue (CMSIS-OS2)

| Task | Ưu tiên | Stack | Nhịp | Việc |
|---|---|---:|---|---|
| `InputTask` | `osPriorityAboveNormal` | 256 word | `osDelay(15)` | `F1_Input_Sample()` |
| `GameTask` | `osPriorityNormal` | 512 word | `osDelayUntil()`, chu kỳ 33 ms | `Consume` → RNG → `F1_Game_Step()` → đẩy queue; khi vừa vào `GAME_OVER` thì lưu kỷ lục và gửi UART **một lần** |
| `RenderAudioTask` | `osPriorityBelowNormal` | 512 word | Chờ queue `osWaitForever` | `F1_Render_Draw()` → `F1_Audio_Update()`; xử lý tắt máy |

- `frameQueueHandle`: **1 phần tử**, kiểu `F1_FrameState_t` (68 byte).
- Dùng `osDelayUntil()` cho `GameTask` vì `osDelay(33)` cộng thêm thời gian tính toán nên không giữ được 30 Hz.
- Bật `configCHECK_FOR_STACK_OVERFLOW = 2` và `configUSE_NEWLIB_REENTRANT = 1` (có 2 task dùng `snprintf`). Không in số thực `%f`.
- Ngắt nào gọi API FreeRTOS phải có mức ưu tiên số ≥ 5. `EXTI0` đặt mức 5.

### 4.3 Quy tắc dữ liệu giữa các task

Đây là các lỗi khó tái hiện khi demo, nên quy định trước:

1. **Không mất lần bấm nút.** `InputTask` chạy nhanh gấp đôi `GameTask`. Nếu ghi đè `btn_drs_pressed` ở mỗi lần lấy mẫu, khoảng một nửa số lần bấm sẽ mất. Cờ này được **giữ đến khi `F1_Input_Consume()` đọc** rồi mới xóa.
2. **Không đọc dữ liệu dở dang.** `F1_Input_Consume()` sao chép 8 byte `F1_Input_t` trong `taskENTER_CRITICAL()`.
3. **Chống dội phím.** ISR chỉ ghi cờ và thời điểm. `InputTask` xác nhận sau ≥ 20 ms rằng `PA0` còn ở mức cao, nhờ đó loại được cả nhiễu lúc nhả nút.
4. **Không mất âm thanh.** `GameTask` đẩy queue với timeout 0. Nếu queue đầy thì bỏ khung đó nhưng **giữ `sound_evt`** cho khung sau; chỉ đặt về `SFX_NONE` khi đẩy thành công. `SFX_CRASH` được ghi đè sự kiện khác, không có chiều ngược lại.
5. **Vẽ đúng khi có khung bị bỏ.** `f1_render.c` tự lưu khung **đã vẽ gần nhất** và xóa vùng cũ theo khung đó.
6. **Chỉ `RenderAudioTask` dùng `SPI5`** sau khi scheduler chạy. `ILI9341_Init()` gọi ở đầu task này.

### 4.4 Máy trạng thái

| Từ | Sự kiện | Sang |
|---|---|---|
| `STATE_MENU` | Đẩy joystick lên (`throttle` vượt +50 sau khi đã về giữa) | `STATE_RACING` |
| `STATE_MENU` | Giữ `PA0` ≥ 2 giây (`btn_long_press`) | `STATE_POWER_OFF` |
| `STATE_RACING` | `lives == 0` | `STATE_GAME_OVER` |
| `STATE_GAME_OVER` | Bấm `PA0` | `STATE_MENU` |

Ở Menu, `PA0` chỉ dùng để tắt máy. Nếu dùng nó cho cả "bắt đầu" thì vừa chạm nút đã vào đua, không bao giờ giữ đủ 2 giây. `STATE_LIGHTS_OUT` để dành cho Sprint 2.

### 4.5 Thông số gameplay khởi điểm

TV2 được tự chỉnh khi cân bằng game, miễn vẫn đạt `AT`.

| Thông số | Giá trị |
|---|---|
| Mặt đường | Rộng 160 px, 3 làn, lề 8 px mỗi bên; `road_center_x` trong 88–152, đổi tối đa 2 px/khung |
| Khúc cua | Cả dải đường dịch ngang theo một giá trị `road_center_x` (đúng với hợp đồng hiện tại, không uốn theo từng dòng) |
| Xe | 20×36 px, tâm xe người chơi cố định ở y = 280 |
| Tốc độ | 80–280 km/h, DRS lên tới 340; trên cỏ giảm dần về 120 |
| DRS | Nạp 0→100% trong 10 giây, mỗi lần dùng 3 giây |
| Va chạm | Trừ 1 mạng, tốc độ về 80, bất tử 1,5 giây |
| Điểm | 1 điểm/mét + 50 điểm mỗi xe vượt qua |
| LDR (12-bit) | Đêm khi `< 1200`, Ngày khi `> 1600` |

Hai ngưỡng LDR ứng với điện trở khoảng 24 kΩ và 16 kΩ. Phòng sáng thì che bằng tay có thể chưa xuống dưới 1200, nên phải **đo và chỉnh lại tại phòng bảo vệ**. Đặt thành `#define` trong `f1_input.h`.

### 4.6 Telemetry, lưu kỷ lục, tắt máy

**UART:** 1 dòng ASCII mỗi lượt đua, dài tối đa 100 ký tự:
```text
[F1] SCORE=1234 BEST=2345 DIST_M=1520 VMAX=325 MODE=NIGHT
```

**RTC Backup Registers:** `DR0` = mã nhận dạng `0xF1A52026`, `DR1` = kỷ lục, `DR2` = `~DR1`. Nếu mã sai hoặc `DR2` không khớp thì coi như chưa có kỷ lục (0). Gọi `HAL_PWR_EnableBkUpAccess()` trước khi ghi; không đổi nguồn xung RTC vì HAL sẽ xóa sạch Backup Domain.

**Trình tự tắt máy** (đi qua `RenderAudioTask` để không cắt ngang lúc đang truyền SPI):
1. `GameTask` đẩy khung `STATE_POWER_OFF` với `osWaitForever`, rồi thôi cập nhật game.
2. `RenderAudioTask` vẽ thông báo "Thả nút để tắt", tắt PWM và LED, gọi `ILI9341_Sleep()`.
3. `F1_Sys_EnterStandby()`: chờ nhả `PA0` → `HAL_PWR_DisableWakeUpPin()` → `__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU)` → `HAL_PWR_EnableWakeUpPin()` → `HAL_PWR_EnterSTANDBYMode()`.
4. Thức dậy là chạy lại từ `main()`: kiểm tra rồi xóa `PWR_FLAG_SB`, đọc kỷ lục, vào Menu.

Đèn nền LCD và ST-LINK **vẫn sáng** khi MCU ở Standby (slide Ch.6). Đây là hành vi đúng, cần nói rõ lúc bảo vệ.

---

## 5. Kế hoạch

### 5.1 Sprint 1 — tổng 9,5 giờ/người (28,5 giờ cả nhóm)

Con số này là tổng các dòng bên dưới, thay cho mức "4–5 giờ/người" ở bản trước (C3). Cả nhóm có 1 kit.

| Ngày | TV1 | TV2 | TV3 | Kit | Xong khi |
|---|---|---|---|---|---|
| **1** *(1,5h)* | Khung `ili9341.c`: `Init`, `FillRect`, `DrawString` | Khóa `f1_types.h`; viết khung test trên PC cho `f1_game.c` | Tạo project, cấu hình `.ioc` theo Mục 3, dựng 3 task + queue rỗng, đẩy lên `main` | TV3 | Build 0 lỗi; khóa `.ioc` và `f1_types.h` |
| **2** *(2h)* | `f1_render.c`: đường, lề, xe, bảng màu Ngày/Đêm, đèn pha, HUD | `f1_game.c`: máy trạng thái, khúc cua, xe đối thủ, lề cỏ, DRS, điểm | Đấu mạch; `f1_input.c`; thử UART, buzzer và **Standby + Backup ngay khi còn giữ kit** | TV3 | AT-01, AT-11 đạt; Standby thức dậy được bằng chương trình thử |
| **3** *(1,5h)* | **Thử LCD trên kit**, chọn prescaler `SPI5`, đo FPS | Test biên trên PC: va chạm, DRS, lề cỏ, hết mạng | Hoàn thiện `f1_audio_sys.c` | TV1 | Màn hình chạy với dữ liệu giả, AT-08 đạt |
| **4** *(1h)* | Sửa nhấp nháy, giao kit cho TV3 | Chuẩn bị biên bản nghiệm thu; bắt đầu khung báo cáo | Nhận kit, thử lại `f1_audio_sys.c` | TV1 → TV3 | AT-07 đạt trên chương trình thử |
| **5** *(2,5h)* | **Tích hợp:** chỉnh vùng vẽ, màu | **Tích hợp:** điều phối merge, cân bằng game | **Tích hợp:** nối task trong `main.c`, chỉnh ngưỡng LDR | Cả nhóm | Chạy hết AT-01 → AT-11 |
| **6** *(1h)* | Viết phần báo cáo đồ họa | Gắn tag, quay video, ghép báo cáo | Viết phần báo cáo phần cứng; cố định dây | Cả nhóm | D1–D5 xong; mỗi người giải thích được code của người khác |

**Khi trễ tiến độ, cắt theo thứ tự:** dải đèn pha (chỉ đổi bảng màu) → điểm vượt xe → số xe đối thủ từ 3 xuống 2. **Không cắt:** RNG, âm thanh, LDR Ngày/Đêm, UART, Standby + Backup, 3 task + queue.

### 5.2 Sprint 2 — chỉ sau tag `v1.0-sprint1-release`

- **TV1 (~2,5h):** `SPI5_TX` qua DMA (`DMA2_Stream6` Channel 7, không trùng `Stream0` của ADC); sprite xe RGB565 20×36; vẽ 5 đèn đỏ.
- **TV2 (~2,5h):** `STATE_LIGHTS_OUT` đo phản xạ 1 ms bằng `TIM2`, phạt xuất phát sớm; vật phẩm nạp DRS `ENTITY_DRS_PICKUP` (làm trước, vì có trong bản mô tả đã chốt); vệt dầu `ENTITY_OIL_SLICK`.
- **TV3 (~2h):** cấu hình DMA cho `SPI5_TX`; `SFX_LIGHT_BEEP`; *(tùy chọn)* dải LED Shift-Light, nút bấm rời.

---

## 6. Nghiệm thu Sprint 1

Làm trên kit thật, đúng bản sẽ gắn tag. Điền kết quả, ngày và người đo vào hai cột cuối.

| Mã | Cách làm | Đạt khi | Kết quả | Ngày / Người |
|---|---|---|---|---|
| **AT-01** | Để yên joystick 30 giây, sau đó đẩy hết 4 hướng | Để yên: `steer = throttle = 0`; đẩy hết: trị tuyệt đối ≥ 95 | | |
| **AT-02** | Che LDR, bỏ ra, lặp 10 lần; rồi che nửa chừng 10 giây | Mỗi lần đổi trong ≤ 0,5 giây; khi che nửa chừng đổi không quá 1 lần | | |
| **AT-03** | Bấm `PA0` 10 lần, mỗi lần khi DRS đầy; sau đó bấm loạn 10 giây | 10/10 lần tăng tốc, `PG13` sáng, âm đổi; không treo | | |
| **AT-04** | Chơi 3 ván liên tiếp, ghi lại 5 vật thể đầu và hướng cua | Ba ván khác nhau | | |
| **AT-05** | Đi vào cỏ; đâm xe 3 lần | Trên cỏ tốc độ giảm; mỗi lần đâm trừ đúng 1 mạng, `PG14` sáng, có còi; lần 3 vào Game Over | | |
| **AT-06** | Chơi 3 ván, xem Hercules (115200 8N1) | Đúng 3 dòng, số liệu khớp màn hình | | |
| **AT-07** | Lập kỷ lục → tắt máy → `PA0`, lặp 5 lần; thêm 1 lần nhấn Reset. Không rút cáp USB trong lúc thử | 6/6 lần về Menu và đúng kỷ lục | | |
| **AT-08** | Đếm số khung đã vẽ trong 30 giây khi đang đua, in qua UART ở bản debug | ≥ 750 khung; mắt thường không thấy nháy toàn màn hình | | |
| **AT-09** | Chạy đủ luồng Menu → Đua → Game Over liên tục 10 phút, in `uxTaskGetStackHighWaterMark()` | Không treo; mỗi task còn dư ≥ 20% stack | | |
| **AT-10** | Tìm `HAL_Delay`, `ILI9341_`, `HAL_UART_Transmit` trong mã nguồn | Không có trong thân task / trong ISR theo NFR-03 | | |
| **AT-11** | Chạy bộ test `f1_game.c` trên PC | Tất cả test đạt | | |

---

## 7. Quyết định đã chốt & điểm còn mở

| Mã | Quyết định (24/12/2026) | Hệ quả |
|---|---|---|
| **C1** | Lưu kỷ lục chỉ bằng RTC Backup Registers, không ghi Flash | Rút cáp USB có thể mất kỷ lục, vì `VBAT` không có pin. Bản mô tả dự án đã sửa theo; khi demo không rút cáp USB |
| **C2** | Vật phẩm nạp DRS thuộc Sprint 2 | Sprint 1 chỉ nạp DRS theo thời gian. Bản mô tả dự án đã ghi vật phẩm là phần mở rộng |
| **C3** | Sprint 1 tính 9,5 giờ/người | Cả nhóm đã xác nhận; lịch chi tiết ở Mục 5.1 |

| Mã | Còn mở | Ảnh hưởng tới |
|---|---|---|
| **Q1** | Ngày nộp/bảo vệ | Lịch thật cho Ngày 1–6 |
| **Q2** | Báo cáo có bắt buộc không, theo mẫu nào | D4 |

---

## 8. Rủi ro & giả định chưa kiểm chứng

| Rủi ro / giả định | Kiểm tra lúc nào | Phương án |
|---|---|---|
| LCD chạy ổn ở 11,25 MHz (vượt nhẹ mức 10 MHz của datasheet) | Ngày 3 | Lùi về `/16` và giảm vùng vẽ mỗi khung |
| Đạt 25 khung/giây khi truyền SPI kiểu chờ | Ngày 3 (AT-08) | Đưa `SPI5` DMA từ Sprint 2 lên |
| Kit mượn được có cổng COM ảo hoạt động | Ngày 1 | Dùng USB-TTL theo Mục 3.2 |
| Ngưỡng LDR hợp với ánh sáng phòng bảo vệ | Ngày 2 và trước buổi bảo vệ | Sửa 2 `#define`, nạp lại |
| Chỉ có 1 kit: hỏng hoặc mượn trễ là dừng cả nhóm | Trước Ngày 1 | Test game trên PC (NFR-04), video dự phòng D5 |

---

## 9. Lịch sử thay đổi

**2.0 — 24/12/2026**
- *Sửa lỗi kỹ thuật:* `TIM2` prescaler vượt 16 bit; ngắt DMA của ADC; clock ADC; mất lần bấm nút và mất âm thanh giữa các task; xung đột chức năng `PA0` ở Menu; giới hạn tốc độ `SPI5`; trình tự vào Standby; điện trở cho buzzer; nguồn 3V cho joystick; ghi chú sai về trục joystick so với bài lab.
- *Bổ sung theo bản mô tả đã chốt:* lề cỏ giảm tốc, tốc độ tối đa trong báo cáo UART (`max_speed` trong `f1_types.h`).
- *Chuẩn hóa:* mã yêu cầu, sản phẩm bàn giao, tiêu chí nghiệm thu đo được, chữ ký hàm đầy đủ, kế hoạch khớp tổng giờ, Standby được thử sớm khi TV3 còn giữ kit.
- *Chốt phạm vi:* C1, C2, C3 ở Mục 7.

**1.1 — 23/12/2026:** chia lại cho nhóm 3 thành viên. **1.0 — 22/12/2026:** bản đầu.
