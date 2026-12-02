# 3D Model - Vỏ Hộp Bảo Vệ & Đế Để Bàn Cho Màn Hình ESP32 3.5 Inch (ESP32-3248S035)

Thư mục này chứa trọn bộ file thiết kế 3D CAD tham số và file in 3D hoàn chỉnh cho dự án **Đồng Hồ Để Bàn ESP32 3.5" TFT**.

---

## 1. Cấu trúc thư mục

```text
3D_Model/
├── casse_cute.sc                # [MẪU MỚI] File gốc SolidCraft: Console Macro-pad + Màn hình 3.5" (Thân vỏ)
├── case_cute.sc                 # Bản sao chuẩn tên case_cute.sc
├── case_cute.step               # File chuẩn CAD STEP cho thân vỏ case_cute
├── case_cute.stl                # File STL in 3D cho thân vỏ case_cute
├── case_cute_iso.png            # Ảnh render phối cảnh thân vỏ
├── case_cute_bottom_view.png    # Ảnh render mặt đáy thân vỏ (thấy 4 trụ ốc)
│
├── case_cute_bottom.sc          # [MỚI] File gốc SolidCraft: Nắp đáy tản nhiệt đóng kín hộp
├── case_cute_bottom.step        # File chuẩn CAD STEP cho nắp đáy
├── case_cute_bottom.stl         # File STL in 3D cho nắp đáy (~12.5g)
├── case_cute_bottom_iso.png     # Ảnh render phối cảnh nắp đáy
│
├── esp32_35_desk_stand.sc       # File gốc CAD SolidCraft: Đế vát nghiêng để bàn
├── esp32_35_desk_stand.step     # File chuẩn CAD công nghiệp STEP cho phần đế
├── esp32_35_desk_stand.stl      # File in 3D STL cho phần đế (~46g)
├── esp32_35_desk_stand.png      # Ảnh render 3D phần đế
│
├── esp32_35_faceplate.sc        # File gốc CAD SolidCraft: Nắp chụp mặt trước
├── esp32_35_faceplate.step      # File chuẩn CAD công nghiệp STEP cho nắp chụp
├── esp32_35_faceplate.stl       # File in 3D STL cho nắp chụp (~21g)
├── esp32_35_faceplate_front.png # Ảnh render mặt trước nắp chụp
├── esp32_35_faceplate_back.png  # Ảnh render mặt trong nắp chụp
│
├── archive/                     # Chứa các phiên bản nháp và hộp phẳng cũ
└── README.md                    # Hướng dẫn thông số và in 3D
```

---

## 2. Thông số thiết kế & Cơ chế lắp ráp `case_cute`

### A. Thân vỏ chính (`casse_cute.sc`)
* **Kích thước:** $102.0\text{ mm (R)} \times 74.0\text{ mm (S)} \times 71.0\text{ mm (C)}$.
* **Cửa sổ màn hình:** $74.0 \times 49.0\text{ mm}$ (nghiêng $60^\circ$).
* **3 Lỗ gắn Switch cơ Cherry MX:** $14.0 \times 14.0\text{ mm}$ (pitch $18.0\text{ mm}$).
* **1 Lỗ công tắc gạt:** $8.5 \times 4.0\text{ mm}$.
* **1 Lỗ Rotary Encoder EC11:** $\varnothing 7.2\text{ mm}$.
* **Cổng USB-C bên hông:** $13.0 \times 5.0\text{ mm}$.
* **4 Trụ bắt ốc đáy:** $\varnothing 9.0\text{ mm}$, lỗ ren M3 $\varnothing 2.8\text{ mm}$ sâu $7.5\text{ mm}$ gắn liền vào 4 góc trong của vỏ.

### B. Nắp đáy tản nhiệt (`case_cute_bottom.sc`)
* **Kích thước:** $95.5 \times 67.5 \times 2.0\text{ mm}$.
* **4 Lỗ ốc M3 bắt chìm:** Lỗ $\varnothing 3.2\text{ mm}$ với bậc vát chìm $\varnothing 6.2\text{ mm}$ sâu $1.2\text{ mm}$ giúp đầu ốc nằm phẳng hoàn toàn dưới đáy, không bị cấn bàn.
* **5 Khe tản nhiệt:** Kích thước $35.0 \times 2.5\text{ mm}$ ở giữa giúp đối lưu làm mát tự nhiên cho chip ESP32.

---

## 3. Khuyến nghị cài đặt in 3D (Slicer Settings)

| Chi tiết | Hướng đặt in | Support | Lớp in (Layer) |
| :--- | :--- | :--- | :--- |
| **Thân vỏ (`case_cute.stl`)** | Đặt **mặt đáy bàn** nằm phẳng trên bàn in | Dùng Tree Support nhẹ cho vòm cổng USB và lỗ khoét | `0.16 - 0.20 mm` |
| **Nắp đáy (`case_cute_bottom.stl`)** | Đặt **mặt ngoài phẳng** úp xuống bàn in | **Không cần support** | `0.20 mm` |
