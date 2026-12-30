# F1 Day-Night Arcade Racer (STM32F429I-DISC1)

Dự án cuối kỳ môn **IT4210E — Hệ thống nhúng (Embedded Systems, SoICT — HUST)** — Nhóm **3 thành viên**.

Game đua xe F1 **góc nhìn thứ 3 đằng sau xe (segment-based pseudo-3D)** chạy trên kit **STM32F429I-DISC1** bằng **TouchGFX (LTDC + FMC SDRAM + DMA2D) + FreeRTOS**, điều khiển bằng Joystick 2 trục (`ADC1 + DMA Circular`), tương tác ánh sáng môi trường Ngày/Đêm bằng quang trở LDR (`PF6` — `ADC3`), nút `PA0` (`EXTI0`) bật DRS, âm thanh Buzzer `TIM9_CH2 PWM` (`PE6`), `Hardware RNG`, `USART1` Telemetry và `RTC Backup Registers + Standby Mode`.

## Tài liệu dự án
- **Đặc tả: yêu cầu, pinout, kiến trúc, kế hoạch 2 Sprint & nghiệm thu:** [`docs/SPEC.md`](docs/SPEC.md) *(phần đặc tả chi tiết đồ họa góc nhìn thứ 3 do TV1 tự điền)*
- **Danh sách phần cứng cần mượn từ giảng viên:** [`docs/HARDWARE_BOM.md`](docs/HARDWARE_BOM.md)
- **Hợp đồng kiểu dữ liệu dùng chung:** [`Core/Inc/f1_types.h`](Core/Inc/f1_types.h)

## Quy ước làm việc nhóm 3 người (Git, TouchGFX & STM32CubeIDE)
1. **Quyền sửa `.ioc` và `main.c`:** Chỉ **Thành viên 3** sửa `.ioc`, `main.c`, `stm32f4xx_it.c` và generate code từ CubeMX rồi push lên `main`, kể cả lúc tích hợp. Cả nhóm dùng cùng bộ phiên bản STM32CubeIDE / CubeMX / TouchGFX Designer.
2. **Tách 3 nhánh độc lập (hạn chế tối đa trùng file):**
   - `feat/graphics` (**Thành viên 1**): `TouchGFX/` (`assets/`, `gui/`, `*.touchgfx`, `generated/`) + tự hoàn thiện đặc tả hiển thị góc nhìn thứ 3 (segment-based pseudo-3D) trong `docs/SPEC.md`
   - `feat/game-logic` (**Thành viên 2**): `Core/Src/f1_game.c`, `Core/Inc/f1_game.h` (+ phụ trách kiểm thử tích hợp & hợp đồng `f1_types.h` phối hợp với TV1)
   - `feat/drivers-rtos` (**Thành viên 3**): `*.ioc`, `Core/Src/main.c`, `Core/Src/stm32f4xx_it.c`, `Core/Src/f1_input.c/.h`, `Core/Src/f1_audio_sys.c/.h`
3. **Code đơn giản để bảo vệ được:** Cả 3 người phải đọc hiểu và giải thích được mọi hàm. Làm theo cách slide và bài lab đã dạy (Mục 2.3–2.4 của spec), theo quy tắc code ở Mục 4.1, và đọc chéo trước khi merge vào `main`.
4. **Mốc Sprint:**
   - **Sprint 1 (`v1.0-sprint1-release`):** Bản nộp, đạt toàn bộ bài nghiệm thu `AT` ở Mục 6 của spec.
   - **Sprint 2:** Nâng cấp hiệu ứng đồ họa TouchGFX + pha xuất phát 5 đèn đỏ `Lights-Out` (đo phản xạ 1 ms) + vật phẩm DRS / vệt dầu.
