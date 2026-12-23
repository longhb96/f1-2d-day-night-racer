# F1 2D Day-Night Arcade Racer (STM32F429I-DISC1)

Dự án cuối kỳ môn **IT4210E — Hệ thống nhúng (Embedded Systems, SoICT — HUST)** — Nhóm **3 thành viên**.

Game đua xe F1 góc nhìn từ trên xuống (2D Top-Down) viết bằng **C thuần + FreeRTOS** trên kit **STM32F429I-DISC1**, hiển thị trực tiếp qua màn hình TFT 2.4" `ILI9341` (SPI5), điều khiển bằng Joystick 2 trục + tương tác ánh sáng môi trường Ngày/Đêm bằng quang trở LDR (`ADC1 + DMA Circular`), nút `PA0` (`EXTI0`) bật DRS, âm thanh Buzzer `TIM PWM`, `Hardware RNG`, `UART` Telemetry và `RTC Backup Registers + Standby Mode`.

## Tài liệu dự án
- **Đặc tả kỹ thuật, Pinout, Kế hoạch 2 Sprint & Checklist (3 thành viên):** [`docs/SPEC.md`](docs/SPEC.md)
- **Danh sách phần cứng cần mượn từ giảng viên:** [`docs/HARDWARE_BOM.md`](docs/HARDWARE_BOM.md)
- **Hợp đồng kiểu dữ liệu dùng chung (khóa Ngày 1):** [`Core/Inc/f1_types.h`](Core/Inc/f1_types.h)

## Quy ước làm việc nhóm 3 người (Git & STM32CubeIDE)
1. **Quyền sửa `.ioc`:** Chỉ **Thành viên 3** sửa file `.ioc` và generate code từ CubeMX rồi push lên `main` để tránh xung đột.
2. **Tách 3 nhánh độc lập (0 trùng file):**
   - `feat/graphics` (**Thành viên 1**): `ili9341.c/.h`, `f1_render.c/.h`
   - `feat/game-logic` (**Thành viên 2**): `f1_game.c/.h` (+ phụ trách kiểm thử tích hợp & hợp đồng `f1_types.h`)
   - `feat/drivers-rtos` (**Thành viên 3**): `.ioc`, `main.c`, `f1_input.c/.h`, `f1_audio_sys.c/.h`
3. **Mốc Sprint:**
   - **Sprint 1 (`v1.0-sprint1-release`):** MVP đủ 100% yêu cầu môn học & sẵn sàng nộp bài (~4–5 giờ/người).
   - **Sprint 2:** Nâng cấp `SPI5 DMA` + sprite xe F1 + pha xuất phát 5 đèn đỏ `Lights-Out` (đo phản xạ 1 ms) + vật phẩm DRS / vệt dầu.
