# ESP32-035 Smart Desk Clock Display

Dự án đồng hồ thông minh để bàn (Smart Desk Clock) sử dụng board **ESP32-3248S035** (ESP32 CYD - 3.5" TFT LCD ST7796 kèm cảm ứng điện trở XPT2046).

---

## 📌 Tính năng nổi bật

- **Đồng hồ đa giao diện (Multiple Themes):**
  - Giao diện Flip Clock cổ điển.
  - Giao diện đèn sợi đốt Nixie Tube.
  - Giao diện Matrix kỹ thuật số.
  - Giao diện Anime & Retro với hình nền và đồ họa sắc nét.
- **Đồng bộ thời gian & Thời tiết:**
  - Kết nối WiFi, đồng bộ giờ chuẩn qua NTP Server.
  - Lấy thông tin thời tiết trực tuyến qua API và hiển thị icon thời tiết trực quan.
- **Web Portal Cấu hình:**
  - Tích hợp Web Server trên ESP32 cho phép cấu hình WiFi, múi giờ, chọn giao diện qua trình duyệt.
- **Hỗ trợ GIF & Đồ họa:**
  - Phát hoạt ảnh GIF mượt mà qua thư viện AnimatedGIF.
- **Công cụ điều khiển trên PC (WinTool):**
  - Ứng dụng Python GUI (`WinTool/macro_tool.py`) kết nối qua UART/BLE.

---

## 🛠️ Cấu hình phần cứng (Hardware Pinout)

Chi tiết sơ đồ nối chân của board **ESP32-3248S035**:

### 1. Màn hình TFT (ST7796 SPI - 40 Pin)
| Chân | Tên | ESP32 GPIO | Ghi chú |
| :--- | :--- | :--- | :--- |
| 9 | CS | GPIO 15 | SPI Chip Select |
| 10 | RS / SCL | GPIO 2 | Data / Command |
| 11 | WR / A0 | GPIO 14 | Write clock |
| 13 | SDA | GPIO 13 | MOSI |
| 14 | SDO | GPIO 12 | MISO |
| 15 | RESET | GPIO 3 | Reset (+3.3V) |
| 34-36| Backlight | GPIO 27 | Điều khiển đèn nền qua Transistor Q2 |

### 2. Cảm ứng XPT2046
| Tín hiệu | ESP32 GPIO |
| :--- | :--- |
| CS | GPIO 33 |
| DCLK | GPIO 14 |
| DIN | GPIO 13 |
| DOUT | GPIO 12 |
| PENIRQ | GPIO 36 |

### 3. Khe cắm thẻ nhớ (TF / MicroSD Card)
| Tín hiệu | ESP32 GPIO |
| :--- | :--- |
| CD/DAT3 | GPIO 5 |
| CMD | GPIO 23 |
| CLK | GPIO 18 |
| DAT0 | GPIO 19 |

### 4. Đèn LED RGB Onboard
| Màu LED | ESP32 GPIO |
| :--- | :--- |
| Red | GPIO 4 |
| Green | GPIO 17 |
| Blue | GPIO 16 |

---

## 📁 Cấu trúc thư mục

```text
ESP32-035_ClockDisplay/
├── .vscode/               # Cấu hình môi trường VS Code
├── _doc/                  # Tài liệu chi tiết phần cứng
├── data/                  # Web server assets (LittleFS)
├── include/               # Header dùng chung
├── lib/                   # Thư viện phụ thuộc cho ESP32
├── src/                   # Mã nguồn chính (main, clock_ui, clock_net, themes, web_portal)
├── Template_display_clock/# Tài liệu thiết kế mockup giao diện (PDF, PNG, HTML)
├── WinTool/               # Phần mềm quản trị trên máy tính (Python + GUI)
├── partitions.csv         # Phân vùng bộ nhớ Flash ESP32
├── platformio.ini         # Cấu hình dự án PlatformIO
└── README.md
```

---

## 🚀 Hướng dẫn cài đặt & Biên dịch

### Yêu cầu
1. [Visual Studio Code](https://code.visualstudio.com/)
2. Extension [PlatformIO IDE](https://platformio.org/)

### Các bước thực hiện
1. Clone dự án về máy:
   ```bash
   git clone https://github.com/VanSilver/ESP32-035_ClockDisplay.git
   ```
2. Mở thư mục dự án bằng VS Code:
   ```bash
   code .
   ```
3. Chờ PlatformIO tải các package phụ thuộc và khởi tạo môi trường.
4. Kết nối board ESP32-3248S035 qua cổng Type-C hoặc Micro USB.
5. Kiểm tra cổng COM trong `platformio.ini` (mặc định là `COM32`, sửa lại theo cổng COM thực tế của máy tính).
6. Nhấn nút **Build** hoặc **Upload** trên thanh công cụ PlatformIO để nạp code.
7. Nhấn **Upload Filesystem Image** để nạp LittleFS data nếu cần.
