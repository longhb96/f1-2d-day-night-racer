# Đặc Tả Kỹ Thuật (SPEC) & Kế Hoạch 2 Sprint
## Dự án: F1 2D Day-Night Arcade Racer (STM32F429I-DISC1 — C thuần + FreeRTOS)

- **Môn học:** IT4210E — Hệ thống nhúng (Embedded Systems, SoICT — HUST)
- **Nhóm thực hiện:** 2 thành viên
  - **Người 1:** Đồ họa C thuần (`ili9341.c`, `f1_render.c`) & Logic game (`f1_game.c`)
  - **Người 2:** CubeMX `.ioc`, Driver ngoại vi (`f1_input.c`), Audio/UART/RTC/Standby (`f1_audio_sys.c`) & FreeRTOS (`main.c`)
- **Mô hình phát triển:** 2 Sprint
  - **Sprint 1 (5–7 ngày, ~12–15 giờ công):** MVP hoàn chỉnh phủ 100% yêu cầu môn học (Chương 1–7), gắn tag `v1.0-sprint1-release`.
  - **Sprint 2 (tùy chọn khi còn dư thời gian):** Nâng cấp đồ họa (`SPI5 DMA`, sprite xe F1, hiệu ứng đèn pha mượt) + cơ chế gameplay F1 (`Lights-Out` 5 đèn đỏ đo phản xạ 1 ms, vật phẩm DRS / vệt dầu).

---

## 1. Kiến thức IT4210E bao phủ

| Chương / Chủ đề | Ứng dụng cụ thể trong dự án |
|---|---|
| **Ch. 1 & 2 — Tổng quan & Phần cứng** | Hệ thống nhúng tương tác thời gian thực với môi trường & người dùng; mạch phân áp quang trở LDR, chống dội nút nhấn, LED & Buzzer. |
| **Ch. 3 — GPIO, NVIC/EXTI, Timer & PWM** | LED `PG13/PG14`; `EXTI0` (`PA0`) kích hoạt DRS / đánh thức Standby (ISR gọn, không `HAL_Delay`); `TIM6` làm HAL Timebase cho FreeRTOS; `TIM2` (1 ms) đo thời gian & sẵn sàng cho Lights-Out; `TIM9_CH1` PWM xuất tiếng động cơ & va chạm ra Buzzer thụ động. |
| **Ch. 4 — Truyền thông nối tiếp (SPI, UART)** | `SPI5` điều khiển màn hình TFT `ILI9341` bằng driver C thuần; `USART1` (`115200 8N1`) gửi bảng Telemetry lượt đua lên PC (`Hercules`). |
| **Ch. 5 — Ghép nối thế giới thực (ADC & DMA)** | `ADC1` 12-bit Scan Mode + `DMA2_Stream0` Circular đọc đồng thời 3 kênh: Joystick X (`PA5`), Joystick Y (`PC3`) và Quang trở LDR (`PA3`). |
| **Ch. 6 — Low-Power & Backup Domain** | Lưu `best_score` bền vững vào `RTC_BKP_DR0..DR2`; chế độ `Standby Mode` khi chọn Power Off ở Menu, đánh thức sạch bằng `PA0 (WKUP)` (xử lý chờ nhả nút, xóa `PWR_FLAG_WU`, kiểm tra `PWR_FLAG_SB`). |
| **Ch. 7 — Hệ điều hành nhúng FreeRTOS** | 3 Task (`InputTask`, `GameTask`, `RenderAudioTask`) bằng CMSIS-OS2 với mức ưu tiên rõ ràng, đồng bộ qua 1 `osMessageQueue`, định thời bằng `osDelay()`. |
| **Ngoại vi STM32F429** | `Hardware RNG` sinh vị trí xe đối thủ, khúc cua, vật phẩm DRS và độ trễ đèn xuất phát ngẫu nhiên. |

---

## 2. Đặc tả phần cứng & Sơ đồ chân (Pinout — Khóa cứng Ngày 1)

| Ngoại vi | Chân trên STM32F429 | Cấu hình CubeMX | Ghi chú đấu nối |
|---|---|---|---|
| **LCD ILI9341 (SPI5 — sẵn trên kit)** | `PF7` (SCK), `PF8` (MISO), `PF9` (MOSI) | `SPI5` Full-Duplex Master (`SCK ≤ 22.5 MHz`) | Đã nối sẵn trên bo mạch DISC1 |
| **LCD Control (sẵn trên kit)** | `PC2` (`CSX`), `PD13` (`WRX/DCX`), `PD12` (`RDX`) | `GPIO_Output` (Initial High) | Giữ `PD12 = 1` cố định |
| **Khóa Gyro on-board (BẮT BUỘC)** | `PC1` (`NCS_MEMS_SPI`) | `GPIO_Output`, Initial = **High** | **Bắt buộc kéo `PC1 = 1`** để `I3G4250D` không gây nhiễu bus `SPI5` chung với LCD |
| **Joystick VRx** | `PA5` | `ADC1_IN5` (Rank 1, `144 Cycles`) | Trùng chân bài Lab `Project/joystick` |
| **Joystick VRy** | `PC3` | `ADC1_IN13` (Rank 2, `144 Cycles`) | Trùng chân bài Lab `Project/joystick` |
| **Quang trở LDR** | `PA3` | `ADC1_IN3` (Rank 3, `144 Cycles`) | `3.3V — [LDR] — PA3 — [10kΩ] — GND` (sáng → áp cao, tối → áp thấp) |
| **Nút DRS / Wake-up** | `PA0` | `GPIO_EXTI0` (Rising Edge, No pull) | Kit đã có pull-down ngoài; dùng chung làm `WKUP1` |
| **LED trạng thái trên kit** | `PG13` (Xanh), `PG14` (Đỏ) | `GPIO_Output` | `PG13`: DRS Ready/Active; `PG14`: Va chạm / Cảnh báo |
| **Buzzer thụ động** | `PE5` | `TIM9_CH1` (PWM Generation CH1) | APB2 Timer = 180 MHz → `PSC = 180 - 1` (tick 1 MHz); `ARR = 1000000/f - 1`, `CCR1 = ARR/2` |
| **UART Telemetry** | `PA9` (`TX`), `PA10` (`RX`) | `USART1` Async `115200-8-N-1` | Nối chéo `PA9→RX`, `PA10→TX`, chung `GND` với USB-TTL |
| **Timer hệ thống & 1 ms** | `TIM6`, `TIM2` | `SYS Timebase = TIM6`; `TIM2` tick 1 ms (`PSC = 90000-1`) | `TIM2` đo thời gian đua & phản xạ 1 ms ở Sprint 2 |
| **Random & Backup** | `RNG`, `RTC` | Bật `RNG` (`PLL48CLK = 45/48 MHz`), `RTC` (`LSI 32 kHz`) | Lưu kỷ lục vào `RTC_BKP_DR0..DR2` |

### Cấu hình ADC1 + DMA Circular
- `ADC1`: `12-bit`, `Scan = ENABLE`, `Continuous = ENABLE`, `DMAContinuousRequests = ENABLE`, `NbrOfConversion = 3`, `SamplingTime = 144 Cycles` cho cả 3 kênh (chống nhiễu chéo kênh từ LDR trở kháng cao).
- `DMA2_Stream0` (Channel 0): `Peripheral to Memory`, `Circular`, `MemInc = ENABLE`, `HalfWord (16-bit)` → `uint16_t g_adc_dma_buf[3]`.

---

## 3. Kiến trúc phần mềm & Hợp đồng Module

Hợp đồng struct/enum chung nằm tại [`Core/Inc/f1_types.h`](../Core/Inc/f1_types.h).

### 4 Module C độc lập
- `ili9341.c/.h` *(Người 1)*: Driver SPI5 C thuần cho màn 240×320 (`ILI9341_Init`, `ILI9341_FillRect`, `ILI9341_DrawString`, Sprint 2 nâng cấp `SPI5 DMA`).
- `f1_render.c/.h` *(Người 1)*: `F1_Render_Init()`, `F1_Render_Draw(const F1_FrameState_t *frame)` — vẽ đường cuộn, lề đỏ-trắng, xe F1, bảng màu Ngày/Đêm + đèn pha, HUD 1 dòng (chỉ vẽ lại vùng thay đổi để không nhấp nháy).
- `f1_game.c/.h` *(Người 1)*: `F1_Game_Init(F1_FrameState_t *st, uint32_t best_score)`, `F1_Game_Step(F1_FrameState_t *st, const F1_Input_t *in, uint32_t rng_val, uint32_t now_ms)`.
- `f1_input.c/.h` *(Người 2)*: `F1_Input_Init(ADC_HandleTypeDef *hadc)`, `F1_Input_Sample(F1_Input_t *out)` (lọc deadzone Joystick + hysteresis LDR `< 1200` Đêm / `> 1600` Ngày), `F1_Input_OnExtiButton(void)`.
- `f1_audio_sys.c/.h` *(Người 2)*: `F1_Audio_Update(const F1_FrameState_t *frame)`, `F1_Sys_SendTelemetryUART(const F1_FrameState_t *frame)`, `F1_Sys_LoadBestScore(void)`, `F1_Sys_SaveBestScore(uint32_t score)`, `F1_Sys_EnterStandby(void)`.

### 3 FreeRTOS Task + 1 Queue (CMSIS-OS2)
1. **`InputTask`** *(Priority: `osPriorityAboveNormal`, `osDelay(15)` ~ 66 Hz)*: Cập nhật `g_latest_input` từ `ADC1 DMA` + cờ `EXTI0`.
2. **`GameTask`** *(Priority: `osPriorityNormal`, `osDelay(33)` ~ 30 FPS)*: Gọi `F1_Game_Step()`, đọc `HAL_RNG_GenerateRandomNumber()`, ghi `RTC_BKP` & gọi `UART` khi `STATE_GAME_OVER`, đẩy `F1_FrameState_t` vào `frameQueueHandle`.
3. **`RenderAudioTask`** *(Priority: `osPriorityBelowNormal`, `osMessageQueueGet(..., osWaitForever)`)*: Gọi `F1_Render_Draw()` và `F1_Audio_Update()`.

---

## 4. Kế hoạch thực hiện 2 Sprint & Luân chuyển 1 kit

### Sprint 1 — MVP Đủ Yêu Cầu Môn Học (Ngày 1 → Ngày 6, ~12–15 giờ)

| Ngày | Người 1 (`feat/graphics-game`) | Người 2 (`feat/drivers-rtos`) | Kit F429 | Tiêu chí hoàn thành (DoD) |
|---|---|---|---|---|
| **Ngày 1** *(2h)* | Chốt `f1_types.h`; chuẩn bị `ili9341.c` SPI5 (`Init`, `FillRect`, `DrawString`). | Tạo project CubeIDE, cấu hình `.ioc` theo Mục 2, bật FreeRTOS (`TIM6`), push lên `main`. | Người 2 | Build 0 lỗi, khóa `.ioc` và `f1_types.h`. |
| **Ngày 2** *(2.5h)* | Code `f1_game.c` (đường cong RNG, 3 xe cản AABB, DRS, state machine Menu/Racing/GameOver). | Test thật trên breadboard: `ADC1+DMA` 3 kênh in `USART1`, `EXTI0 PA0`, `TIM9` Buzzer đổi tần số; push `f1_input.c` & `f1_audio_sys.c`. | Người 2 | Hercules nhận đủ X, Y, LDR; Buzzer & PA0 chạy chuẩn. |
| **Ngày 3–4** *(4h)* | Nạp & chạy `ili9341.c` (`PC1=1`); hoàn thiện `f1_render.c` (đường cuộn, xe F1, Ngày/Đêm + đèn pha, HUD). | Hoàn thiện `RTC Backup Registers`, `Standby Mode` (chờ nhả `PA0`, xóa `PWR_FLAG_WU`, check `PWR_FLAG_SB`), format `UART Telemetry`. | **Chuyển sang Người 1** | Màn hình vẽ mượt không nhấp nháy; che LDR đổi sang Night Mode + bật đèn pha. |
| **Ngày 5** *(3h)* | **Tích hợp Sprint 1 (ngồi cùng nhau):** Merge 2 nhánh, ghép 3 Task + Queue, chạy full luồng Menu → Đua → DRS → Đêm → Va chạm → GameOver → UART → Standby/Wake-up. | Tinh chỉnh hysteresis LDR, `osDelay`, âm thanh động cơ theo tốc độ. | Cả hai | Chạy liên tục ≥ 10 phút không treo, không HardFault. |
| **Ngày 6** *(1.5h)* | Gắn tag Git `v1.0-sprint1-release`, quay video demo dự phòng 60s. | Ôn chéo code & câu hỏi vấn đáp Ch. 1–7 cho cả hai thành viên. | Cả hai | **Đóng băng bản nộp an toàn.** |

### Sprint 2 — Nâng Cấp Đồ Họa & Gameplay (Chỉ làm sau khi có tag `v1.0-sprint1-release`)
1. **Đồ họa mượt & đẹp hơn (Người 1, ~3–4h):**
   - Bật `DMA` cho `SPI5_TX` (`HAL_SPI_Transmit_DMA`) cho hàm tô vùng / line buffer.
   - Nâng cấp xe F1 từ 4 hình chữ nhật lên sprite bitmap RGB565 (`20×36 px` trong Flash) + chùm đèn pha hình thang ở Night Mode.
2. **Cơ chế gameplay F1 nâng cao (Người 1 + Người 2, ~3–4h):**
   - Bật trạng thái `STATE_LIGHTS_OUT` trong `f1_types.h`: 5 đèn đỏ sáng tuần tự + tiếng *bíp*, độ trễ tắt từ `RNG`, đo phản xạ **1 ms** bằng `TIM2` (phát hiện *Jump Start*, cộng tốc độ đề-pa).
   - Dùng `entity.type` thêm vật phẩm nạp DRS (`type = 1`) và vệt dầu trơn trượt (`type = 2`).
   - *(Tùy chọn)* Gắn dải 3–5 LED + trở 330 Ω làm Shift-Light.

---

## 5. Checklist nghiệm thu Sprint 1 trước bảo vệ
- [ ] **ADC + DMA 3 kênh:** Joystick mượt không trôi; che LDR → Đêm ngay, thả tay → Ngày không chớp tắt.
- [ ] **EXTI0 & DRS:** Bấm `PA0` khi đủ DRS → tăng tốc + bật `PG13` + đổi âm Buzzer; bấm liên tục không treo.
- [ ] **RNG & Va chạm:** Mỗi ván khúc cua và xe đối thủ khác nhau; va chạm bật `PG14`, kêu còi và trừ mạng.
- [ ] **UART Telemetry:** Hercules (`115200 8N1`) in đầy đủ thống kê mỗi cuối lượt đua.
- [ ] **RTC Backup & Standby:** Chọn Power Off → vào Standby → bấm `PA0` thức dậy sạch từ `main()` vẫn giữ đúng `best_score`.
- [ ] **An toàn FreeRTOS:** Không dùng `HAL_Delay()` trong Task; không gọi hàm vẽ LCD hay `HAL_UART_Transmit()` trong ISR.
