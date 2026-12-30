# Đặc Tả Kỹ Thuật (SPEC) & Kế Hoạch 2 Sprint
## Dự án: F1 Day-Night Arcade Racer (STM32F429I-DISC1 — TouchGFX + FreeRTOS)

- **Môn học:** IT4210E — Hệ thống nhúng (SoICT — HUST), nhóm 3 thành viên
- **Phiên bản spec:** 2.2 (30/12/2026). Thay đổi: xem [Mục 9](#9-lịch-sử-thay-đổi)
- **Cách đọc:** mỗi yêu cầu có mã `FR`/`NFR` (Mục 2), mỗi mã có ít nhất một bài nghiệm thu `AT` (Mục 6). Việc nào không gắn với mã nào thì không thuộc Sprint 1.

| Vai trò | Nhánh Git | Phụ trách |
|---|---|---|
| **TV1 — Đồ họa (TouchGFX & Góc nhìn thứ 3)** | `feat/graphics` | `TouchGFX/` (`assets/`, `gui/`, `*.touchgfx`, `generated/`), tự thiết kế & cập nhật đặc tả hiển thị **góc nhìn thứ 3 đằng sau xe (segment-based pseudo-3D)** ([Mục 3.5](#35-hiển-thị-touchgfx--góc-nhìn-thứ-3-segment-based-pseudo-3d-tv1-tự-cập-nhật), [Mục 4.6](#46-thông-số-gameplay-khởi-điểm)) |
| **TV2 — Logic game & Tích hợp** | `feat/game-logic` | `f1_game.c/.h`, hợp đồng `f1_types.h` (chốt phần tọa độ góc nhìn thứ 3 cùng TV1), nghiệm thu, tổng hợp báo cáo & video |
| **TV3 — Phần cứng, Driver & RTOS** | `feat/drivers-rtos` | `.ioc`, `main.c`, `stm32f4xx_it.c`, `f1_input.c/.h`, `f1_audio_sys.c/.h`, đấu mạch |

> **Nguyên tắc xuyên suốt: code phải đủ đơn giản để cả 3 người đọc hiểu và giải thích được khi bảo vệ trên lớp.**
> Khi phải chọn giữa cách chạy nhanh hơn hoặc ngắn hơn và cách dễ hiểu hơn, chọn cách dễ hiểu, miễn vẫn đạt `AT`. Đoạn code nào còn có người trong nhóm không giải thích được thì không được vào `main`, kể cả khi nó chạy đúng. Quy tắc cụ thể ở [Mục 4.1](#41-quy-tắc-code-dễ-đọc), kiểm tra bằng AT-10 và AT-12.
>
> **Làm theo cách giáo trình dạy.** Kỹ thuật nào giáo trình đã có thì cấu hình và viết code giống slide và bài lab. Phần vượt giáo trình phải nằm trong danh sách ở [Mục 2.4](#24-phần-vượt-giáo-trình).

---

## 1. Phạm vi & sản phẩm bàn giao

**Sprint 1** là bản nộp. **Sprint 2** là phần nâng cấp, chỉ bắt đầu sau khi Sprint 1 đạt đủ `AT` và đã gắn tag. Dự án dùng **TouchGFX** (`STM32F429I-DISCO` Board Setup: `LTDC` + `FMC SDRAM` + `DMA2D` + `FreeRTOS`) và hiển thị theo **góc nhìn thứ 3 đằng sau xe kiểu segment-based pseudo-3D** (phần đặc tả đồ họa chi tiết để mở cho **TV1** tự hoàn thiện và cài đặt).

| Mã | Sản phẩm | Điều kiện "xong" | Phụ trách |
|---|---|---|---|
| **D1** | Mã nguồn + `.ioc` + `TouchGFX/` trên `main`, tag `v1.0-sprint1-release` | Clone mới, mở `STM32CubeIDE/` build ra 0 lỗi; không cảnh báo trong file nhóm tự viết; code theo Mục 4.1 | TV2 (tag), cả nhóm |
| **D2** | Mạch chạy thật trên kit | Đạt toàn bộ `AT` ở Mục 6 | TV3 |
| **D3** | Biên bản nghiệm thu | Bảng Mục 6 điền đủ kết quả, ngày, người đo | TV2 |
| **D4** | Báo cáo phần cứng + phần mềm | Có sơ đồ đấu nối, sơ đồ task/queue, máy trạng thái, kiến trúc TouchGFX MVP, kết quả `AT`; mỗi người viết phần mình, dùng đúng tên hàm và tên biến trong code | TV2 tổng hợp |
| **D5** | Video demo dự phòng 60 giây | Quay trên bản đã gắn tag, thấy đủ Ngày/Đêm, DRS, va chạm, UART, Standby | TV2 |

---

## 2. Yêu cầu

Cột **Nguồn**: *Đề* = yêu cầu chung hoặc nhóm đề tài game của giảng viên; *MT* = bản mô tả dự án; *Ch.n* = kiến thức chương n.

### 2.1 Chức năng

| Mã | Yêu cầu | Nguồn | Phụ trách | Nghiệm thu |
|---|---|---|---|---|
| **FR-01** | Lái trái/phải và tăng/giảm tốc bằng joystick, có vùng chết | Đề, MT, Ch.5 | TV3, TV2 | AT-01 |
| **FR-02** | Hiển thị đường đua **góc nhìn thứ 3 đằng sau xe (segment-based pseudo-3D)** trên TouchGFX, cuộn theo tốc độ, có khúc cua sinh ngẫu nhiên từ RNG phần cứng *(chi tiết segment/phối cảnh do TV1 tự chốt tại Mục 3.5)* | MT, Ch.7 | TV1, TV2 | AT-04, AT-08 |
| **FR-03** | Chạm lề cỏ thì bị giảm tốc | MT | TV2 | AT-05 |
| **FR-04** | Xe đối thủ sinh ngẫu nhiên từ RNG phần cứng; va chạm trừ 1 trong 3 mạng | Đề, MT | TV2, TV1 | AT-04, AT-05 |
| **FR-05** | Bấm `PA0` khi năng lượng DRS đầy thì tăng tốc trong thời gian ngắn | MT, Ch.3 | TV2, TV3 | AT-03 |
| **FR-06** | Che quang trở thì chuyển Đua Đêm (có hiệu ứng ban đêm/đèn pha), bỏ che thì về Ngày, không chớp tắt | Đề, MT, Ch.5 | TV3, TV1 | AT-02 |
| **FR-07** | Buzzer đổi cao độ theo tốc độ, có âm riêng cho DRS và va chạm | Đề, MT, Ch.3 | TV3 | AT-03, AT-05 |
| **FR-08** | `PG13` báo DRS sẵn sàng/đang bật, `PG14` báo va chạm | MT, Ch.3 | TV3 | AT-03, AT-05 |
| **FR-09** | HUD trên TouchGFX hiện tốc độ, điểm, kỷ lục, mạng, DRS | MT, Ch.7 | TV1 | AT-05, AT-08 |
| **FR-10** | Mỗi lượt đua gửi 1 dòng thống kê qua UART: tốc độ tối đa, quãng đường, Ngày/Đêm, điểm, kỷ lục | MT, Ch.4 | TV3 | AT-06 |
| **FR-11** | Giữ kỷ lục qua Reset và Standby bằng RTC Backup Registers. **Không** bảo đảm giữ khi rút cáp USB (C1) | MT, Ch.6 | TV3 | AT-07 |
| **FR-12** | Tắt máy từ Menu vào Standby, bấm `PA0` thì khởi động lại sạch | MT, Ch.6 | TV3, TV1 | AT-07 |

### 2.2 Phi chức năng

| Mã | Yêu cầu | Nghiệm thu |
|---|---|---|
| **NFR-01** | Hiển thị mượt trên TouchGFX (Double Buffering qua `LTDC` + `SDRAM`), không nhấp nháy hay xé hình khi đang đua *(chỉ tiêu FPS/hiệu năng cụ thể do TV1 bổ sung ở Mục 3.5)* | AT-08 |
| **NFR-02** | Chạy liên tục ≥ 10 phút không treo, không HardFault; mỗi task còn dư ≥ 20% stack | AT-09 |
| **NFR-03** | Task không gọi `HAL_Delay()`; ISR không gọi hàm UI TouchGFX, không gửi UART | AT-10 |
| **NFR-04** | `f1_game.c` không include HAL/FreeRTOS/TouchGFX, biên dịch và test được trên PC | AT-11 |
| **NFR-05** | Code nhóm tự viết theo Mục 4.1 và chỉ dùng kỹ thuật có trong Mục 2.3 hoặc 2.4; **mọi thành viên** giải thích được mọi hàm, kể cả hàm do người khác viết | AT-10, AT-12 |

### 2.3 Kiến thức môn học được dùng

Số trang là số in ở góc dưới slide 2026.1. Trước khi viết phần nào, đọc lại đúng các trang đó.

| Chương | Thể hiện trong dự án | Trang slide / bài lab | Người trình bày chính |
|---|---|---|---|
| Ch. 1 | Phản hồi đúng hạn thời gian thực; polling, ngắt, DMA | 25, 32 | Cả nhóm |
| Ch. 2 | Mạch phân áp và đo ánh sáng bằng ADC; dội phím | 7, 35, 44–45 | TV3 |
| Ch. 3 | Cây xung nhịp 180 MHz; GPIO `PG13`/`PG14`; điện trở 330 Ω; ngắt `EXTI0`; công thức chia tần timer; PWM | 37–44, 55–57, 59–60, 64–66; lab `interupt_handling`, `clock_interupt` | TV3 |
| Ch. 4 | `USART1` 115200 8N1 lên Hercules (TV3); `SPI5` do BSP dùng để khởi tạo LCD `ILI9341`; không làm việc chậm trong ngắt | 19–22, 32, 36–39 | TV3, TV1 |
| Ch. 5 | Joystick; ADC + DMA vòng; lấy trung bình nhiều mẫu; đọc LDR | 17–19, 24, 26–28; lab `joystick` | TV3 |
| Ch. 6 | Standby, `WKUP`, RTC Backup Registers | 5–6 | TV3 |
| Ch. 7 | `TIM6` làm timebase; FreeRTOS (`GUI_Task`, `InputTask`, `GameTask`), mức ưu tiên, `osDelay()`; vùng găng; message queue; **TouchGFX (MVP: `Model–Presenter–View`)** | 18, 20–29, 33–55; bài mẫu `SimpleRacingNew` | TV1, TV3, cả nhóm |

Người trình bày chính nói trước, nhưng thầy có thể hỏi bất kỳ ai về bất kỳ phần nào.

### 2.4 Phần vượt giáo trình

Chỉ những phần dưới đây. Muốn thêm kỹ thuật khác thì cả nhóm đồng ý rồi ghi vào bảng trước khi code.

| Phần | Giáo trình có tới đâu | Vì sao vẫn cần | Phải giải thích được |
|---|---|---|---|
| RNG phần cứng (TV2) | Ch. 3 trang 12 chỉ nêu tên | Thầy yêu cầu cho nhóm đề tài game | Vì sao `Q=8`: xung của RNG phải ≤ 48 MHz. Gọi `HAL_RNG_GenerateRandomNumber()` |
| `ADC1` quét 2 kênh + `ADC3` đọc LDR (TV3) | Ch. 5 trang 27 dùng DMA cho 1 kênh | Có 3 tín hiệu analog; `PA3` bị `LTDC_B5` chiếm nên LDR dời sang `PF6` (`ADC3_IN4`) | Thứ tự `Rank` trong bộ đệm DMA của `ADC1`, và cách đọc `ADC3` cho LDR |
| PWM cho buzzer (TV3) | Ch. 3 trang 59–60 nêu PWM, không có bài mẫu | Đề tài game cần âm thanh | `ARR` quyết định cao độ, `CCR2` quyết định độ rộng xung (`TIM9_CH2` trên `PE6`) |
| Queue chứa cả `struct` (TV3) | Ch. 7 trang 33, 36 gửi số nguyên hoặc con trỏ | Mỗi khung có nhiều số liệu gửi sang TouchGFX `Model::tick()` | Queue sao chép nguyên `F1_FrameState_t`, tránh dùng chung biến không đồng bộ giữa `GameTask` và `GUI_Task` |
| Kiểm tra stack: `configCHECK_FOR_STACK_OVERFLOW`, `uxTaskGetStackHighWaterMark()`; `configUSE_NEWLIB_REENTRANT` (TV3) | Không có | Tràn stack làm treo máy mà không báo lỗi | Mỗi task có stack riêng (Ch. 7 trang 13–14) |
| Hai ngưỡng Ngày/Đêm, va chạm, phối cảnh góc nhìn thứ 3 (TV1, TV2) | Không có, đây là thuật toán phần mềm | Lõi của game *(TV1 bổ sung kỹ thuật vẽ góc nhìn thứ 3 nếu cần)* | Vẽ được cơ chế ra giấy |
| Test `f1_game.c` trên PC (TV2) | Không có | Cả nhóm chỉ có 1 kit | `f1_game.c` là C thuần nên chạy được trên PC |

---

## 3. Phần cứng (khóa cuối Ngày 1)

Code do CubeMX và TouchGFX Designer sinh không cần thuộc từng dòng, nhưng phải chỉ ra được hàm `MX_..._Init()` nào cấu hình ngoại vi nào và **vì sao chọn giá trị đó**.

### 3.1 Công cụ & cây xung nhịp

- Cả nhóm dùng thống nhất **TouchGFX Designer** (khởi tạo từ Board Setup **`STM32F429I-DISCO`**) + **STM32CubeMX** + **STM32CubeIDE** (dùng chung đúng phiên bản của bản `.ioc` đầu tiên đẩy lên `main`).
- Cây xung nhịp giữ nền mặc định của TouchGFX Board Setup (`SYSCLK = 180 MHz`, `LCD-TFT = 6 MHz`), **chỉ sửa `PLLQ` từ `4` → `8`** để đạt điều kiện `≤ 48 MHz` cho `RNG` và chọn `RTC = LSI`:

| Thông số | Giá trị | Kết quả |
|---|---|---|
| HSE | `8 MHz` | Thạch anh ngoài trên kit DISC1 |
| Main PLL | `M=8, N=360, P=2, Q=8`, bật Over-Drive | `SYSCLK = 180 MHz`; **`48MHz Clocks = 45 MHz`** (đạt ≤ 48 MHz cho `RNG`; mặc định TBS `Q=4` cho 90 MHz sẽ báo đỏ) |
| PLLSAI | Giữ mặc định TBS (`N=192, R=4, DivR=/8`) | `LCD-TFT = 6 MHz` cho `LTDC` |
| APB1 | `/4` | 45 MHz, timer 90 MHz |
| APB2 | `/2` *(giữ mặc định TBS)* | **90 MHz, timer 180 MHz** *(không đổi về `/4` để giữ nguyên cấu hình `SPI5` của TouchGFX BSP)* |

### 3.2 Bảng chân

#### Khối on-board do TouchGFX Board Setup quản lý (KHÔNG sửa)
- **`LTDC` (RGB565):** `PA3 (B5)`, `PA4`, `PA6`, `PA11`, `PA12`, `PB0`, `PB1`, `PB8..PB11`, `PC6`, `PC7`, `PD3`, `PF10`, `PG6`, `PG7`, `PG10..PG12`.
- **`FMC` (SDRAM 64-Mbit):** `PB5`, `PB6`, `PC0`, `PD0`, `PD1`, `PD8..PD10`, `PD14`, `PD15`, `PE0`, `PE1`, `PE7..PE15`, `PF0..PF5`, `PF11..PF15`, `PG0`, `PG1`, `PG4`, `PG5`, `PG8`, `PG15`.
- **`SPI5` + điều khiển LCD & khóa Gyro:** `PF7` SCK, `PF8` MISO, `PF9` MOSI, `PC2` CSX, `PD12` RDX, `PD13` WRX, **`PC1` (`SPI5_NCS` = High)**; **`I2C3` (cảm ứng):** `PA8`, `PC9`; chân đo hiệu năng TouchGFX: `PE2..PE5` (`VSYNC_FREQ`, `RENDER_TIME`, `FRAME_RATE`, `MCU_ACTIVE`).

#### Ngoại vi nhóm thêm vào (100% Free I/O theo UM1670, không đụng khối trên)

| Ngoại vi | Chân | Header | Cấu hình CubeMX | Ghi chú |
|---|---|---|---|---|
| Joystick X (lái) | `PC3` | P2 pin 15 | `ADC1_IN13`, Rank 1 | Nối dây như slide Ch. 5 trang 18 |
| Joystick Y (ga/phanh) | `PA5` | P2 pin 21 | `ADC1_IN5`, Rank 2 | Gộp chung `ADC1 + DMA` với `PC3` |
| **Quang trở LDR** | **`PF6`** | **P2 pin 3** | **`ADC3_IN4`** | `3V → LDR → PF6 → 10 kΩ → GND` (sáng → áp cao). Đổi từ `PA3` vì `PA3` là `LTDC_B5` |
| Nút DRS / Wake-up | `PA0` | Nút B1 xanh | `GPIO_EXTI0`, cạnh lên, No pull | Như slide Ch. 3 trang 55–57. Kit có sẵn pull-down; cũng là `WKUP` |
| LED | `PG13` xanh, `PG14` đỏ | On-board | `GPIO_Output` | Mặc định Low |
| **Buzzer thụ động** | **`PE6`** | **P2 pin 11** | **`TIM9_CH2` PWM** | Nối tiếp điện trở **330 Ω**. Đổi từ `PE5` vì `PE5` là `MCU_ACTIVE` của TouchGFX |
| UART | `PA9` TX, `PA10` RX | ST-LINK VCP | `USART1` 115200-8-N-1 | Xem quy tắc 3 bên dưới |
| Backup / ngẫu nhiên | — | — | `RTC` nguồn `LSI`, `RNG` | |

**Quy tắc đấu nối**
1. **Cấp joystick và module LDR bằng chân `3V` của kit, không dùng `5V`** (kể cả khi chân module in chữ `+5V`). Chân đang ở chế độ analog không chịu được 5 V.
2. **Buzzer phải có điện trở 330 Ω nối tiếp** ở chân `PE6`: dòng tối đa khoảng 10 mA, dưới giới hạn tuyệt đối 25 mA của một chân.
3. **UART ưu tiên cổng COM ảo của ST-LINK** qua chính cáp USB của kit, vì trên DISC1 `PA9/PA10` đã nối sẵn vào ST-LINK. Nếu phải dùng USB-TTL thì chỉ nối `PA9 → RX` và `GND`; không nối vào `PA10` vì ST-LINK đang lái chân đó.

### 3.3 ADC1 + DMA & ADC3

Giữ cách làm của slide Ch. 5 trang 24, 27 và lab `joystick` cho Joystick 2 trục, tách LDR sang `ADC3`:

- **`ADC1` (Joystick X, Y):** `Scan = Enable`, `Continuous = Enable`, `DMA Continuous Requests = Enable`, 12-bit, `Clock Prescaler = PCLK2/8` = **11,25 MHz** (≤ 30 MHz), 2 kênh (`PC3` Rank 1, `PA5` Rank 2), 144 cycles mỗi kênh.
- **`DMA2_Stream0` (`ADC1`):** Peripheral→Memory, Circular, Memory Increment, Data Width = **Half Word** (16-bit). Bộ đệm `uint16_t adc_joy_buf[64 * 2]`, `InputTask` lấy trung bình mỗi 15 ms (không cần callback ngắt DMA).
- **`ADC3` (LDR trên `PF6`):** `ADC3_IN4`, 12-bit, `PCLK2/8` = 11,25 MHz, 144 cycles. `InputTask` đọc mỗi 15 ms (polling đơn giản 1 mẫu tốn ~14 µs, hoặc dùng `DMA2_Stream1` Circular nếu muốn đồng nhất kiểu DMA).

### 3.4 Timer

| Timer | Cấu hình | Dùng cho |
|---|---|---|
| `TIM6` | HAL Timebase (TBS cài sẵn, như slide Ch. 7 trang 22) | `HAL_GetTick()`, 1 ms mỗi nhịp; SysTick dành cho FreeRTOS |
| `TIM9_CH2` (`PE6`) | `APB2 Timer = 180 MHz` → **`PSC = 180 - 1` (`179`)** để được 1 µs/tick; `ARR = 1000000/f - 1`; `CCR2 = (ARR + 1)/2`; bật Auto-reload preload | Buzzer, `f` là cao độ muốn phát (Hz) |

- Hai timer là đủ. Mọi phép đo thời gian (`now_ms`, chống dội phím, DRS, phản xạ xuất phát ở Sprint 2) đều lấy hiệu của hai lần đọc `HAL_GetTick()`.

### 3.5 Hiển thị TouchGFX & Góc nhìn thứ 3 (Segment-Based Pseudo-3D) *(TV1 tự cập nhật)*

> **[TBD — PHẦN DÀNH RIÊNG CHO THÀNH VIÊN 1 (ĐỒ HỌA)]**
> Thành viên 1 tự thiết kế và điền chi tiết phần hiển thị **góc nhìn thứ 3 đằng sau xe kiểu segment-based pseudo-3D** trên TouchGFX vào mục này trước khi merge `feat/graphics`, bao gồm:
> - **Hướng màn hình & độ phân giải (đã chốt):** **`Landscape 320×240`** (chọn `Orientation = Landscape` trong **TouchGFX Designer → Config → Display**; **không** sửa `ActiveW/ActiveH = 240×320` của `LTDC` trong `.ioc` vì đó là kích thước vật lý của panel `ILI9341`).
> - **Danh sách Screen & kiến trúc MVP:** `MenuView`, `RaceView`, `GameOverView`, `PowerOffView` và cách `Model::tick()` đọc `F1_FrameState_t` từ `frameQueueHandle`.
> - **Cơ chế segment-based pseudo-3D:** cấu trúc các lát đường (segments) theo chiều sâu `z`, công thức chiếu phối cảnh (camera height/FOV, độ cong khúc cua, lề đỏ-trắng & vạch làn xen kẽ theo đoạn), vẽ trực tiếp framebuffer hay dùng TouchGFX widget/Shape, cách đặt & phóng to/thu nhỏ sprite xe đối thủ theo segment, hiệu ứng Ngày/Đêm + đèn pha và bố cục HUD.
> - **Tài nguyên & hiệu năng:** danh sách ảnh/sprite/font trong `TouchGFX/assets/`, ngân sách Flash/SDRAM và chỉ tiêu FPS/thời gian render đạt `NFR-01` / `AT-08`.

---

## 4. Phần mềm

### 4.1 Quy tắc code dễ đọc

Áp dụng cho mọi file nhóm tự viết, ở cả hai Sprint.

1. **Mỗi hàm làm một việc**, dài tối đa khoảng 40 dòng, lồng `if`/`for` không quá 3 cấp. Dài hơn thì tách hàm.
2. **Tên nói rõ nghĩa**, kèm đơn vị nếu có: `now_ms`, `distance_m`. Không đặt tên kiểu `tmp2`, `flag1`.
3. **Không để số trần trong code.** Ngưỡng, tọa độ, màu, thời gian đều là `#define` (hoặc `static const` trong C++ TouchGFX) có tên rõ ràng.
4. **Chú thích nói "vì sao"**, không lặp lại điều code đã nói. Đầu mỗi file tự viết ghi 3–5 dòng: file làm gì, task/View nào gọi, dựa trên trang slide hoặc bài lab nào.
5. **Giữ ngôn ngữ đơn giản:**
   - Phần `Core/` (`f1_game`, `f1_input`, `f1_audio_sys`) viết bằng **C cơ bản** (`struct`, `enum`, mảng, `switch`, con trỏ tới `struct`; không `malloc`, không con trỏ hàm, không `goto`, không đệ quy).
   - Phần `TouchGFX/gui/` dùng **C++ cơ bản** theo đúng khung MVP mà TouchGFX Designer sinh (`Model`, `Presenter`, `View`), không dùng STL/template phức tạp hay cấp phát động `new`/`delete` lúc đang chạy.
6. **Viết theo mẫu của slide và bài lab:** HAL, CMSIS-OS2 và TouchGFX MVP, không ghi thẳng vào thanh ghi. Hai ngoại lệ gọi thẳng FreeRTOS là `taskENTER_CRITICAL()` / `taskEXIT_CRITICAL()` (slide Ch. 7 trang 18) và `uxTaskGetStackHighWaterMark()` ở bản debug để đo AT-09.
7. **Code lấy từ nguồn ngoài** (mạng, bài lab, `SimpleRacingNew`, công cụ AI) phải ghi nguồn, và người phụ trách phải giải thích được trước khi đưa vào.
8. **Giữ code gọn.** Phần logic & driver trong `Core/` giữ mức tham khảo: `f1_input.c` ~60 dòng, `f1_game.c` ~120 dòng, `f1_audio_sys.c` ~70 dòng.

Ví dụ đúng mức mong muốn:

```c
/* Đổi Ngày/Đêm bằng hai ngưỡng. Ánh sáng nằm giữa hai ngưỡng thì giữ
 * trạng thái cũ, nhờ vậy màn hình không chớp tắt liên tục (FR-06). */
static bool update_night(bool is_night, uint16_t ldr_raw)
{
    if (ldr_raw < LDR_NIGHT_BELOW) return true;
    if (ldr_raw > LDR_DAY_ABOVE)   return false;
    return is_night;
}
```

### 4.2 Sở hữu file & API

Kiểu dữ liệu chung nằm ở [`Core/Inc/f1_types.h`](../Core/Inc/f1_types.h) (đã có guard `extern "C"` để cả C và C++ TouchGFX cùng include). Riêng các trường tọa độ/phối cảnh phục vụ **góc nhìn thứ 3** trong `F1_FrameState_t` và `F1_Entity_t` do **TV1 và TV2 chốt chung** khi TV1 hoàn thiện Mục 3.5.

```c
/* TV1 — TouchGFX/gui/ (C++ MVP, TV1 tự thiết kế chi tiết trong Mục 3.5)
 * Model::tick() đọc F1_FrameState_t mới nhất từ frameQueueHandle (timeout = 0)
 * và đẩy sang Presenter -> View đang hiển thị. */

/* TV2 — f1_game.h (C thuần, không include HAL/FreeRTOS/TouchGFX) */
void     F1_Game_Init(F1_FrameState_t *st, uint32_t best_score);
void     F1_Game_Step(F1_FrameState_t *st, const F1_Input_t *in, uint32_t rng_val, uint32_t now_ms);

/* TV3 — f1_input.h, f1_audio_sys.h */
void     F1_Input_Init(void);
void     F1_Input_Sample(void);                            /* InputTask gọi mỗi 15 ms */
void     F1_Input_Consume(F1_Input_t *out);                /* GameTask gọi; đọc xong thì xóa cờ bấm */
void     F1_Input_OnExtiButton(void);                      /* gọi trong EXTI0_IRQHandler() */
void     F1_Audio_Update(const F1_FrameState_t *frame);    /* buzzer TIM9_CH2 + LED PG13/PG14 */
void     F1_Sys_SendTelemetryUART(const F1_FrameState_t *frame);
uint32_t F1_Sys_LoadBestScore(void);
void     F1_Sys_SaveBestScore(uint32_t best_score);
void     F1_Sys_EnterStandby(void);                        /* không quay về */
```

**Quy tắc Git:** chỉ TV3 sửa `*.ioc`, `Core/Src/main.c` và `Core/Src/stm32f4xx_it.c` (kể cả lúc tích hợp; người khác gửi yêu cầu cho TV3). Chỉ TV1 sửa file trong `TouchGFX/`. Code tự viết trong file do CubeMX sinh phải nằm giữa cặp `USER CODE BEGIN/END`.

**Đọc chéo trước khi merge:** TV2 đọc code của TV1, TV3 đọc của TV2, TV1 đọc của TV3. Người đọc phải nói lại được từng hàm làm gì. Nếu không nói được thì người viết **sửa code cho đơn giản hơn**, không chữa bằng cách viết chú thích dài thêm.

### 4.3 Task & queue (CMSIS-OS2)

| Task | Ưu tiên | Stack | Nhịp | Việc |
|---|---|---:|---|---|
| `InputTask` | `osPriorityAboveNormal` | 256 word | `osDelay(15)` | `F1_Input_Sample()` (đọc `ADC1` DMA + `ADC3` LDR + lọc nút `PA0`) |
| `GameTask` | `osPriorityNormal` | 512 word | `osDelay(33)` (~30 Hz) | `Consume` → RNG → `F1_Game_Step()` → `F1_Audio_Update()` → đẩy `frameQueueHandle`; khi vừa vào `GAME_OVER` thì lưu kỷ lục và gửi UART **một lần**; xử lý tắt máy |
| `GUI_Task` *(TBS sẵn)* | `osPriorityNormal` | 4096–8192 word | Đồng bộ VSYNC `LTDC` (~60 Hz) | Chạy `TouchGFX_Task`; `Model::tick()` lấy `F1_FrameState_t` từ `frameQueueHandle` (timeout 0) và cập nhật View |

- `frameQueueHandle`: **1 phần tử**, kích thước `sizeof(F1_FrameState_t)`.
- `TOTAL_HEAP_SIZE = 65536` (mặc định TBS) đủ cho cả `GUI_Task` + 2 task còn lại.
- Bật `configCHECK_FOR_STACK_OVERFLOW = 2` và `configUSE_NEWLIB_REENTRANT = 1` (tránh xung đột khi dùng `snprintf`). Không in số thực `%f`.
- Ngắt nào gọi API FreeRTOS phải có mức ưu tiên số ≥ 5. `EXTI0` đặt mức 5 (`LTDC` và `DMA2D` giữ mức 5 mặc định của TBS).

### 4.4 Quy tắc dữ liệu giữa các task

Mỗi quy tắc chặn một lỗi cụ thể, khó tái hiện khi demo. Chỗ cài đặt quy tắc nào thì chú thích lỗi đó, vì đây là phần dễ bị hỏi nhất khi bảo vệ:

1. **Không mất lần bấm nút.** `InputTask` chạy nhanh gấp đôi `GameTask`. Cờ `btn_drs_pressed` được **giữ đến khi `F1_Input_Consume()` đọc** rồi mới xóa.
2. **Không đọc dữ liệu dở dang.** `F1_Input_Consume()` sao chép `F1_Input_t` trong `taskENTER_CRITICAL()`.
3. **Chống dội phím.** Code ngắt viết trong `EXTI0_IRQHandler()` như slide Ch. 3 trang 57, chỉ ghi cờ cùng thời điểm bấm. `InputTask` xác nhận sau ≥ 20 ms rằng `PA0` còn ở mức cao.
4. **Không khóa VSYNC của TouchGFX & không mất âm thanh.** `Model::tick()` trong `GUI_Task` chỉ đọc `frameQueueHandle` với **timeout = 0** (có khung mới thì cập nhật, chưa có thì giữ nguyên khung cũ). Phía `GameTask` khi queue đầy thì bỏ khung cũ rồi đẩy khung mới (hoặc `osMessageQueueReset` + `Put` với timeout 0) để luôn hiển thị trạng thái mới nhất. `F1_Audio_Update()` gọi trực tiếp trong `GameTask` ngay sau `F1_Game_Step()`, sau đó xóa `sound_evt` về `SFX_NONE` nên không bao giờ bị mất hay trễ âm thanh theo màn hình.
5. **Chỉ `GUI_Task` chạm vào widget/framebuffer TouchGFX.** Không gọi hàm TouchGFX từ `GameTask`, `InputTask` hay bất kỳ ISR nào.

### 4.5 Máy trạng thái

| Từ | Sự kiện | Sang |
|---|---|---|
| `STATE_MENU` | Đẩy joystick lên (`throttle` vượt +50 sau khi đã về giữa) | `STATE_RACING` |
| `STATE_MENU` | Giữ `PA0` ≥ 2 giây (`btn_long_press`) | `STATE_POWER_OFF` |
| `STATE_RACING` | `lives == 0` | `STATE_GAME_OVER` |
| `STATE_GAME_OVER` | Bấm `PA0` | `STATE_MENU` |

Ở Menu, `PA0` chỉ dùng để tắt máy (nếu dùng chung cho "bắt đầu" thì vừa chạm nút đã vào đua, không bao giờ giữ đủ 2 giây). `STATE_LIGHTS_OUT` để dành cho Sprint 2.

### 4.6 Thông số gameplay khởi điểm

TV2 được tự chỉnh khi cân bằng game, miễn vẫn đạt `AT`. Tất cả là `#define` ở đầu `f1_game.h` (riêng ngưỡng LDR ở `f1_input.h`).

| Thông số | Giá trị |
|---|---|
| **Hình học & phối cảnh segment-based pseudo-3D** *(chiều dài/số segment, độ cong, kích thước xe theo độ sâu `z`, làn đường)* | **`[TBD — TV1 & TV2 tự chốt và điền vào đây cùng Mục 3.5]`** |
| Tốc độ | 80–280 km/h, DRS lên tới 340; trên cỏ giảm dần về 120 |
| DRS | Nạp 0→100% trong 10 giây, mỗi lần dùng 3 giây |
| Va chạm | Trừ 1 mạng, tốc độ về 80, bất tử 1,5 giây |
| Điểm | 1 điểm/mét + 50 điểm mỗi xe vượt qua |
| LDR (`PF6`, 12-bit) | Đêm khi `< 1200`, Ngày khi `> 1600` *(đo & chỉnh lại tại phòng bảo vệ)* |

### 4.7 Telemetry, lưu kỷ lục, tắt máy

**UART:** 1 dòng ASCII mỗi lượt đua, dài tối đa 100 ký tự:
```text
[F1] SCORE=1234 BEST=2345 DIST_M=1520 VMAX=325 MODE=NIGHT
```

**RTC Backup Registers:** `DR0` = mã nhận dạng `0xF1A52026`, `DR1` = kỷ lục. Lần chạy đầu tiên `DR0` chưa có mã này nên coi như chưa có kỷ lục (0). Gọi `HAL_PWR_EnableBkUpAccess()` trước khi ghi; không đổi nguồn xung RTC vì HAL sẽ xóa sạch Backup Domain.

**Trình tự tắt máy:**
1. `GameTask` chuyển sang `STATE_POWER_OFF`, đẩy khung lên `frameQueueHandle` để TouchGFX chuyển sang màn hình thông báo "Thả nút để tắt", đồng thời tắt PWM Buzzer (`PE6`) và LED (`PG13/PG14`).
2. Chờ ngắn (~100 ms bằng `osDelay`) để `GUI_Task` kịp vẽ thông báo tắt máy.
3. `GameTask` gọi `F1_Sys_EnterStandby()`, theo slide Ch. 6 trang 5–6: chờ nhả `PA0` → `HAL_PWR_DisableWakeUpPin()` → `__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU)` → `HAL_PWR_EnableWakeUpPin()` → `HAL_PWR_EnterSTANDBYMode()`.
4. Thức dậy là chạy lại từ `main()`: kiểm tra rồi xóa `PWR_FLAG_SB`, đọc kỷ lục, vào Menu.

Đèn nền LCD và ST-LINK **vẫn sáng** khi MCU ở Standby (slide Ch.6). Đây là hành vi đúng, cần nói rõ lúc bảo vệ.

---

## 5. Kế hoạch

### 5.1 Sprint 1 — tổng 9,5 giờ/người (28,5 giờ cả nhóm)

Cả nhóm có 1 kit.

| Ngày | TV1 (TouchGFX & góc nhìn thứ 3) | TV2 (Logic & tích hợp) | TV3 (Phần cứng, `.ioc` & RTOS) | Kit | Xong khi |
|---|---|---|---|---|---|
| **1** *(1,5h)* | Tự điền Mục 3.5 & chốt tọa độ góc nhìn thứ 3 trong `f1_types.h` cùng TV2; dựng khung Screen trong TouchGFX Designer | Khóa `f1_types.h` (cùng TV1); viết khung test trên PC cho `f1_game.c` | Tạo nền TouchGFX TBS + cấu hình `.ioc` theo Mục 3 (`PLLQ=8`, `PF6`, `PE6`), dựng 3 task + queue rỗng, đẩy lên `main` | TV3 | Mở `STM32CubeIDE/` build 0 lỗi; khóa `.ioc` và `f1_types.h`; cả nhóm thống nhất Mục 4.1 |
| **2** *(2h)* | Dựng màn hình đua góc nhìn thứ 3, HUD, chế độ Ngày/Đêm trên TouchGFX Simulator | `f1_game.c`: máy trạng thái, khúc cua, xe đối thủ, lề cỏ, DRS, điểm | Đấu mạch (`PC3`, `PA5`, `PF6`, `PE6`); `f1_input.c`; thử UART, buzzer và **Standby + Backup ngay khi còn giữ kit** | TV3 | AT-01, AT-11 đạt; Standby thức dậy được bằng chương trình thử; TouchGFX chạy được trên Simulator |
| **3** *(1,5h)* | **Nạp TouchGFX lên kit thật**, nối `Model::tick()` với dữ liệu giả, kiểm tra mượt/VSYNC | Test biên trên PC: va chạm, DRS, lề cỏ, hết mạng | Hoàn thiện `f1_audio_sys.c` | TV1 | Màn hình góc nhìn thứ 3 chạy mượt trên kit, AT-08 đạt |
| **4** *(1h)* | Chỉnh màu Ngày/Đêm, hiệu ứng đèn pha/HUD, giao kit cho TV3 | Chuẩn bị biên bản nghiệm thu; bắt đầu khung báo cáo | Nhận kit, thử lại `f1_audio_sys.c` | TV1 → TV3 | AT-07 đạt trên chương trình thử |
| **5** *(2,5h)* | **Tích hợp:** nối `frameQueueHandle` thật vào `Model::tick()`, tinh chỉnh góc nhìn thứ 3 | **Tích hợp:** điều phối merge, cân bằng game | **Tích hợp:** nối task trong `main.c`, chỉnh ngưỡng LDR `PF6` | Cả nhóm | Đọc chéo xong rồi mới merge; chạy hết AT-01 → AT-11 |
| **6** *(1h)* | Viết phần báo cáo đồ họa TouchGFX | Gắn tag, quay video, ghép báo cáo | Viết phần báo cáo phần cứng; cố định dây | Cả nhóm | AT-12 đạt; D1–D5 xong |

**Khi trễ tiến độ, cắt theo thứ tự:** hiệu ứng đèn pha nâng cao (chỉ đổi bảng màu Ngày/Đêm) → điểm vượt xe → số xe đối thủ từ 3 xuống 2. **Không cắt:** RNG, âm thanh, LDR Ngày/Đêm, UART, Standby + Backup, TouchGFX + FreeRTOS queue. **Cũng không cắt** việc đọc chéo và AT-12.

### 5.2 Sprint 2 — chỉ sau tag `v1.0-sprint1-release`

Tính năng mới vẫn phải theo Mục 4.1 và qua lại AT-12 trước khi merge.

- **TV1 (~2,5h):** Nâng cấp đồ họa góc nhìn thứ 3 trên TouchGFX (sprite xe chi tiết, hoạt ảnh khói/tăng tốc DRS, 5 đèn đỏ `Lights-Out`, màn hình tổng kết).
- **TV2 (~2,5h):** `STATE_LIGHTS_OUT` đo phản xạ 1 ms bằng `HAL_GetTick()`, phạt xuất phát sớm; vật phẩm nạp DRS `ENTITY_DRS_PICKUP`; vệt dầu `ENTITY_OIL_SLICK`.
- **TV3 (~2h):** `SFX_LIGHT_BEEP`; *(tùy chọn)* dải LED Shift-Light, nút bấm rời.

---

## 6. Nghiệm thu Sprint 1

Làm trên kit thật, đúng bản sẽ gắn tag. Điền kết quả, ngày và người đo vào hai cột cuối.

| Mã | Cách làm | Đạt khi | Kết quả | Ngày / Người |
|---|---|---|---|---|
| **AT-01** | Để yên joystick 30 giây, sau đó đẩy hết 4 hướng | Để yên: `steer = throttle = 0`; đẩy hết: trị tuyệt đối ≥ 95 | | |
| **AT-02** | Che LDR (`PF6`), bỏ ra, lặp 10 lần; rồi che nửa chừng 10 giây | Mỗi lần đổi trong ≤ 0,5 giây; khi che nửa chừng đổi không quá 1 lần | | |
| **AT-03** | Bấm `PA0` 10 lần, mỗi lần khi DRS đầy; sau đó bấm loạn 10 giây | 10/10 lần tăng tốc, `PG13` sáng, âm đổi; không treo | | |
| **AT-04** | Chơi 3 ván liên tiếp, ghi lại 5 vật thể đầu và hướng cua | Ba ván khác nhau | | |
| **AT-05** | Đi vào cỏ; đâm xe 3 lần | Trên cỏ tốc độ giảm; mỗi lần đâm trừ đúng 1 mạng, `PG14` sáng, có còi (`PE6`); lần 3 vào Game Over | | |
| **AT-06** | Chơi 3 ván, xem Hercules (115200 8N1) | Đúng 3 dòng, số liệu khớp màn hình | | |
| **AT-07** | Lập kỷ lục → tắt máy → `PA0`, lặp 5 lần; thêm 1 lần nhấn Reset. Không rút cáp USB trong lúc thử | 6/6 lần về Menu và đúng kỷ lục | | |
| **AT-08** | Chơi liên tục 30 giây ở màn hình góc nhìn thứ 3 trên kit thật | Chuyển động mượt, không nhấp nháy/xé hình, không rớt khung nặng *(TV1 bổ sung tiêu chí cụ thể nếu cần)* | | |
| **AT-09** | Chạy đủ luồng Menu → Đua → Game Over liên tục 10 phút, in `uxTaskGetStackHighWaterMark()` | Không treo; mỗi task (kể cả `GUI_Task`) còn dư ≥ 20% stack | | |
| **AT-10** | Rà mã nguồn theo NFR-03, quy tắc ở Mục 4.1 và danh sách ở Mục 2.3–2.4, do người không viết file đó làm | `HAL_Delay` không có trong code chạy ở task; không gọi hàm UI TouchGFX hay `HAL_UART_Transmit` trong ISR; không còn vi phạm Mục 4.1; không có kỹ thuật nào ngoài Mục 2.3–2.4 | | |
| **AT-11** | Chạy bộ test `f1_game.c` trên PC | Tất cả test đạt | | |
| **AT-12** | Tập bảo vệ, làm trước khi gắn tag: mỗi người bốc thăm 3 hàm do người khác viết, mở code và giải thích trong 2 phút mỗi hàm, không dùng ghi chú | Cả 9 lượt đều nói đúng: hàm làm gì, task/View nào gọi, thuộc chương nào, vì sao cần, bỏ đi thì hỏng gì | | |

---

## 7. Quyết định đã chốt & điểm còn mở

| Mã | Quyết định | Hệ quả |
|---|---|---|
| **C1** | Lưu kỷ lục chỉ bằng RTC Backup Registers, không ghi Flash | Rút cáp USB có thể mất kỷ lục, vì `VBAT` không có pin. Khi demo không rút cáp USB |
| **C2** | Vật phẩm nạp DRS thuộc Sprint 2 | Sprint 1 chỉ nạp DRS theo thời gian |
| **C3** | Sprint 1 tính 9,5 giờ/người | Cả nhóm đã xác nhận; lịch chi tiết ở Mục 5.1 |
| **C4** | Ưu tiên code đơn giản, giải thích được khi bảo vệ, hơn là tối ưu hay nhiều tính năng | Mục 4.1, NFR-05, AT-12 |
| **C5** | Bám cách làm của giáo trình | Dùng TouchGFX (Ch. 7) + ADC/DMA (Ch. 5) + EXTI/PWM (Ch. 3) + UART (Ch. 4) + Standby/RTC (Ch. 6) |
| **C6** | Chuyển sang **TouchGFX** (`LTDC` + `FMC SDRAM` + `DMA2D`) và **góc nhìn thứ 3 đằng sau xe (segment-based pseudo-3D)** | Dời LDR sang `PF6` (`ADC3_IN4`), Buzzer sang `PE6` (`TIM9_CH2`), giữ `APB2 = /2` (`TIM9 PSC = 179`), `PLLQ = 8`; phần đặc tả đồ họa segment-based pseudo-3D dành cho TV1 tự điền |

C1–C3 chốt 24/12/2026, C4–C5 chốt 25/12/2026, C6 chốt 30/12/2026.

| Mã | Còn mở | Ảnh hưởng tới |
|---|---|---|
| **Q1** | Ngày nộp/bảo vệ | Lịch thật cho Ngày 1–6 |
| **Q2** | Báo cáo có bắt buộc không, theo mẫu nào | D4 |
| **Q4** | Thiết kế chi tiết đồ họa **góc nhìn thứ 3 đằng sau xe (segment-based pseudo-3D, Landscape `320×240`)** và chốt trường tọa độ trong `f1_types.h` | TV1 tự điền Mục 3.5 & chốt `f1_types.h` cùng TV2 |

---

## 8. Rủi ro & giả định chưa kiểm chứng

| Rủi ro / giả định | Kiểm tra lúc nào | Phương án |
|---|---|---|
| Tràn Flash nội (2 MB) nếu TV1 thêm quá nhiều ảnh nền độ phân giải cao trong TouchGFX | Ngày 2–3 | Dùng hình học vector/Shape/Box kết hợp ít sprite nén RGB565 cho đường đua và xe |
| Xung đột chân khi sửa `.ioc` của TouchGFX TBS | Ngày 1 | Tuyệt đối giữ nguyên chân `LTDC`/`FMC`/`SPI5`/`PE2–PE5`; chỉ dùng Free I/O `PC3`, `PA5`, `PF6`, `PE6`, `PA0`, `PG13/PG14`, `PA9/PA10` |
| Kit mượn được có cổng COM ảo hoạt động | Ngày 1 | Dùng USB-TTL theo Mục 3.2 |
| Ngưỡng LDR (`PF6`) hợp với ánh sáng phòng bảo vệ | Ngày 2 và trước buổi bảo vệ | Sửa 2 `#define`, nạp lại |
| Chỉ có 1 kit: hỏng hoặc mượn trễ là dừng cả nhóm | Trước Ngày 1 | Test logic trên PC (NFR-04), test UI trên TouchGFX Simulator, quay video dự phòng D5 |
| Code chạy đúng nhưng có người không giải thích được khi thầy hỏi | Mỗi lần merge, và AT-12 | Viết lại đơn giản hơn, hoặc bỏ tính năng đó |

---

## 9. Lịch sử thay đổi

**2.2 — 30/12/2026**
- *Đổi kiến trúc đồ họa (C6):* chuyển từ C thuần + `SPI5` `ILI9341` sang **TouchGFX** (`STM32F429I-DISCO` TBS: `LTDC` + `FMC SDRAM` + `DMA2D` + `GUI_Task`), phù hợp bài giảng Ch. 7 và `SimpleRacingNew`.
- *Đổi góc nhìn:* từ 2D Top-Down sang **góc nhìn thứ 3 đằng sau xe (segment-based pseudo-3D)**; dành riêng Mục 3.5 và phần hình học ở Mục 4.6 (`[TBD]`) cho TV1 tự điền và tự code.
- *Cập nhật phần cứng & xung nhịp tránh xung đột TouchGFX:* dời LDR `PA3` → **`PF6` (`ADC3_IN4`)** (vì `PA3 = LTDC_B5`), dời Buzzer `PE5` → **`PE6` (`TIM9_CH2`)** (vì `PE5 = MCU_ACTIVE`); giữ `APB2 = /2` (`90 MHz`, Timer `180 MHz` → `TIM9 PSC = 179`), `ADC1/ADC3` dùng `PCLK2/8 = 11,25 MHz`, `PLLQ = 8` (`45 MHz` cho `RNG`).
- *Cập nhật RTOS:* tách `F1_Audio_Update()` về `GameTask`, để `GUI_Task` của TouchGFX đọc `frameQueueHandle` không chặn (`timeout = 0`) trong `Model::tick()`.

**2.1 — 25/12/2026**
- *Bổ sung:* nguyên tắc code đơn giản để bảo vệ được, áp dụng cho mọi mục (C4, NFR-05, Mục 4.1, AT-12, đọc chéo trước khi merge).
- *Đơn giản hóa thiết kế:* dùng `osDelay()` như bài giảng thay cho `osDelayUntil()`; bỏ thanh ghi kiểm tra `DR2`.
- *Bám giáo trình (C5):* joystick X→`PC3`, Y→`PA5`; ADC clock `/8` và lấy trung bình như lab `joystick`; code nút bấm trong `EXTI0_IRQHandler()`; bỏ `TIM2`, dùng `HAL_GetTick()`.

**2.0 — 24/12/2026**
- *Sửa lỗi kỹ thuật & chuẩn hóa:* mã yêu cầu, sản phẩm bàn giao, tiêu chí nghiệm thu đo được, kế hoạch khớp tổng giờ, chốt C1–C3.

**1.1 — 23/12/2026:** chia lại cho nhóm 3 thành viên. **1.0 — 22/12/2026:** bản đầu.
