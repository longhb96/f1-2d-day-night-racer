# Danh Sách Phần Cứng Cần Mượn (Hardware BOM)
## Dự án: F1 Day-Night Arcade Racer — IT4210E

> Mượn trọn gói 1 lần đủ cho **Sprint 1 (bắt buộc)** và **Sprint 2 (dự phòng nâng cấp)**.
> *(Đã cập nhật chân nối cho cấu hình **TouchGFX**: LDR nối `PF6` để tránh `PA3 = LTDC_B5`; Buzzer nối `PE6` để tránh `PE5 = MCU_ACTIVE`.)*

| STT | Tên linh kiện / thiết bị | Số lượng | Mục đích sử dụng | Phân loại |
|---|---|---:|---|---|
| 1 | **Kit STM32F429I-DISC1** (kèm cáp Mini-USB) | 1 | MCU chính + màn hình TFT 2.4" (`LTDC` + `FMC SDRAM` + TouchGFX), nút `PA0`, LED `PG13/PG14`, `RNG`, `RTC` | **Sprint 1** |
| 2 | **Module Joystick 2 trục (KY-023)** | 1 | Lái trái/phải (`VRx → PC3`) & tăng/giảm tốc (`VRy → PA5`) qua `ADC1 + DMA`. **Cấp nguồn 3V, không dùng 5V** | **Sprint 1** |
| 3 | **Quang trở LDR (GL5528)** *(hoặc module cảm biến ánh sáng ra chân `AO`)* | 1–2 | Đo ánh sáng môi trường chuyển chế độ Đua Ngày / Đua Đêm (*Singapore Night Race*) qua `PF6` (`ADC3_IN4`) | **Sprint 1** |
| 4 | **Điện trở 10 kΩ** (1/4W) | 2–3 | Mạch phân áp cho quang trở LDR (`3V → LDR → PF6 → 10kΩ → GND`) | **Sprint 1** |
| 5 | **Buzzer thụ động (Passive Buzzer 3.3V/5V)** | 1 | Phát tiếng động cơ đổi cao độ theo tốc độ, tiếng DRS & va chạm bằng `TIM9_CH2 PWM` (`PE6`) | **Sprint 1** |
| 6 | **Mạch USB-to-TTL (CP2102 / CH340 / PL2303)** | 1 | Dự phòng cho UART Telemetry khi cổng COM ảo của ST-LINK không chạy; chỉ nối `PA9 → RX` và `GND` | Dự phòng S1 |
| 7 | **Breadboard mini (400 lỗ)** | 1 | Cắm mạch phân áp LDR, Buzzer và linh kiện mở rộng không cần hàn | **Sprint 1** |
| 8 | **Dây nối Jumper** (Đực–Đực, Đực–Cái, Cái–Cái) | Mỗi loại 10–15 sợi | Kết nối header `P1/P2` trên kit F429 với breadboard và các module | **Sprint 1** |
| 9 | **Đèn LED đơn 5mm** (Xanh lá / Vàng / Đỏ) | 5 | Dải đèn Shift-Light báo RPM/DRS ngoài | Dự phòng S2 |
| 10 | **Điện trở hạn dòng 330 Ω** (hoặc 220 Ω) | 6 | 1 cái nối tiếp Buzzer ở `PE6` (bắt buộc), 5 cái cho các đèn LED rời | **Sprint 1** (1 cái), dự phòng S2 (5 cái) |
| 11 | **Nút nhấn 4 chân (Tactile Push Button)** | 2 | Nút bấm DRS / phanh gắn rời trên breadboard | Dự phòng S2 |
| 12 | **Biến trở xoay 10 kΩ (Potentiometer)** | 1 | Chỉnh ngưỡng ánh sáng / độ khó hoặc dự phòng test ADC | Dự phòng S2 |

### Lưu ý khi kiểm tra đồ mượn
1. **Buzzer thụ động (Passive):** Mặt đáy thường lộ mạch PCB xanh (khác với Buzzer chủ động bọc nhựa kín chỉ kêu 1 tần số cố định).
2. **Quang trở LDR:** Nếu dùng module 3–4 chân có sẵn ngõ ra Analog `AO` thì nối thẳng `AO → PF6` (P2 pin 3, không cần lắp trở 10 kΩ rời), vẫn nên giữ 2 điện trở 10 kΩ dự phòng. Cấp nguồn module bằng 3V.
3. **Cổng COM ảo:** Cắm kit vào PC và kiểm tra Device Manager có hiện cổng COM của ST-LINK. Nếu không có thì mượn thêm USB-to-TTL (mục 6).
