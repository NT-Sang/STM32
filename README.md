# STM32 Projects & Examples

Kho mã nguồn tổng hợp các project thực hành với vi điều khiển **STM32**, viết bằng **C**. Repository gồm các ví dụ từ điều khiển ngoại vi cơ bản đến giao tiếp cảm biến và xử lý tín hiệu, phù hợp để học tập, tham khảo và phát triển ứng dụng nhúng.

## Nội dung

Các project được sắp xếp thành từng thư mục độc lập. Một số chủ đề tiêu biểu:

- **GPIO, ngắt ngoài và timer:** điều khiển LED, xử lý external interrupt, tạo hiệu ứng LED bằng timer và phát PWM.
- **ADC và DAC:** đọc ADC một kênh hoặc quét nhiều kênh, chuyển đổi và xuất tín hiệu analog.
- **Giao tiếp nối tiếp:** UART, UART dùng interrupt/DMA, SPI, I2C và USB CDC.
- **RTC và thiết bị ngoại vi:** giao tiếp DS3231/DS1307, LCD, LED 7 đoạn và EEPROM.
- **Các ứng dụng khác:** IWDG (Independent Watchdog), demodulation và các project thử nghiệm.

## Một số thư mục

| Thư mục | Nội dung |
|---|---|
| `B4_External_Interupts` | Ngắt ngoài |
| `B5_Timer_NhayLed` | Timer và hiệu ứng LED |
| `B7_PWM` | Điều chế độ rộng xung PWM |
| `B8_ADC_single` | Đọc ADC một kênh |
| `B9_ADC_Scan` | Quét ADC nhiều kênh |
| `B_10_I2C_DS3231` | Giao tiếp I2C với RTC DS3231 |
| `B11_UART_IT_DMA` | UART với interrupt và DMA |
| `B12_SPI` | Giao tiếp SPI |
| `B13_RTC` | Bài thực hành RTC |
| `DAC`, `Demodulation` | Ví dụ DAC và xử lý giải điều chế |
| `I2c_ds1307`, `LCD_i2c`, `LCDI2C` | I2C, RTC DS1307 và LCD giao tiếp I2C |
| `IWDG`, `USB_CDC`, `UART`, `SPI` | Các ví dụ ngoại vi tương ứng |

> Danh sách trên chỉ nêu một số thư mục tiêu biểu; repository còn có các project khác. Mỗi thư mục thường là một project riêng, không phải một ứng dụng duy nhất được build cùng lúc.

## Công cụ và cấu trúc project

Các project có tệp cấu hình **STM32CubeMX** (`.ioc`) và mã nguồn C. Một số thư mục còn có cấu hình/project cho **MDK-ARM**. Công cụ cụ thể có thể khác nhau tùy project.

Thông thường, mã ứng dụng nằm trong các thư mục `Core/Inc` và `Core/Src`; thư viện HAL và CMSIS nằm trong `Drivers/`.

## Cách sử dụng

1. Chọn thư mục của bài thực hành muốn chạy.
2. Mở tệp `.ioc` bằng STM32CubeMX hoặc STM32CubeIDE (nếu project có tệp này), hoặc mở project MDK-ARM tương ứng.
3. Kiểm tra cấu hình chip, clock, chân GPIO và kết nối phần cứng phù hợp với bo mạch đang dùng.
4. Build project, nạp firmware lên board STM32 và kiểm tra hoạt động của ngoại vi.

## Lưu ý

- Cấu hình chân, clock và dòng vi điều khiển có thể khác nhau giữa các project; hãy kiểm tra cấu hình trước khi nạp.
- Các ví dụ ngoại vi có thể yêu cầu phần cứng bổ sung như cảm biến RTC, LCD hoặc bộ chuyển đổi USB-UART.
- Repository phục vụ mục đích học tập và tham khảo; cần điều chỉnh theo board và phiên bản thư viện/toolchain thực tế.
