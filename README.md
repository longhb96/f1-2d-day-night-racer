# F1 2D Day-Night Arcade Racer (STM32F429I-DISC1)

Dự án cuối kỳ môn **IT4210E — Hệ thống nhúng (Embedded Systems, SoICT — HUST)**.

Game đua xe F1 góc nhìn từ trên xuống (2D Top-Down) viết bằng **C thuần + FreeRTOS** trên kit **STM32F429I-DISC1**, hiển thị trực tiếp qua màn hình TFT 2.4" `ILI9341` (SPI5), điều khiển bằng Joystick 2 trục + tương tác ánh sáng môi trường Ngày/Đêm bằng quang trở LDR (`ADC1 + DMA Circular`), nút `PA0` (`EXTI0`) bật DRS, âm thanh Buzzer `TIM PWM`, `Hardware RNG`, `UART` Telemetry và `RTC Backup Registers + Standby Mode`.

## Tài liệu dự án
- **Đặc tả kỹ thuật, Pinout, Kế hoạch 2 Sprint & Checklist:** [`docs/SPEC.md`](docs/SPEC.md)
- **Danh sách phần cứng cần mượn từ giảng viên:** [`docs/HARDWARE_BOM.md`](docs/HARDWARE_BOM.md)
- **Hợp đồng kiểu dữ liệu dùng chung (khóa Ngày 1):** [`Core/Inc/f1_types.h`](Core/Inc/f1_types.h)

## Quy ước làm việc nhóm 2 người (Git & STM32CubeIDE)
1. **Quyền sửa `.ioc`:** Chỉ **Người 2** sửa file `.ioc` và generate code từ CubeMX rồi push lên `main` để tránh xung đột.
2. **Tách nhánh:**
   - `feat/graphics-game` (**Người 1**): `ili9341.c/.h`, `f1_render.c/.h`, `f1_game.c/.h`
   - `feat/drivers-rtos` (**Người 2**): `f1_input.c/.h`, `f1_audio_sys.c/.h`, `main.c`
3. **Mốc Sprint:**
   - **Sprint 1 (`v1.0-sprint1-release`):** MVP đủ 100% yêu cầu môn học & sẵn sàng nộp bài.
   - **Sprint 2:** Nâng cấp `SPI5 DMA` + sprite xe F1 + pha xuất phát 5 đèn đỏ `Lights-Out` (đo phản xạ 1 ms) + vật phẩm DRS / vệt dầu.
