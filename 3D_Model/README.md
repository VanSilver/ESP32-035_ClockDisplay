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

## 2. Thông số thiết kế & Cơ chế lắp ráp `case_cute` (v2 — Lồng trong chuẩn ESP32-035 + Nắp chữ L)

### A. Thân vỏ chính (`CaseBody` trong `casse_cute.sc`)
* **Kích thước phủ bì (lồng ngoài):** $106.5\text{ mm (R)} \times 92.0\text{ mm (S)} \times 78.0\text{ mm (C)}$.
* **Chiều rộng lồng trong:** $102.5\text{ mm}$ (khớp đúng `es32-035 - Housing.STL`: bo mạch $101.5\text{ mm}$ + khe hở $0.5\text{ mm}$ mỗi bên).
* **Độ dày thành vỏ tối ưu in nhanh:** Thành hông / trước / nóc **$2.0\text{ mm}$** (5 đường vách đầu phun `0.4 mm`), mặt nghiêng màn hình **$2.0\text{ mm}$**, mặt bàn phím **$2.0\text{ mm}$** (có bậc $1.5\text{ mm}$ snap-fit dưới 3 lỗ Cherry MX).
* **Khoang dưới bàn phím:** Cao lồng trong **$16.4\text{ mm}$** ($Z = 1.6 \dots 18.0\text{ mm}$, mặt phím cao $20.0\text{ mm}$, sâu $36.0\text{ mm}$) — lắp dư thoáng cả module PCB Encoder KY-040 ($26 \times 19 \times 10.6\text{ mm}$) lẫn switch cơ Cherry MX kèm mạch/dây hàn.
* **Mặt đáy + mặt lưng mở chữ L:** Khoét thông hoàn toàn đáy ($Z = 0$) và lưng ($Y = 92$) giúp đưa màn hình vào từ phía sau và vặn ốc dễ dàng.
* **4 Trụ bắt ốc màn hình ESP32-035:** Nằm ở mặt trong vách nghiêng, đúng tâm lỗ từ file mẫu $95.0 \times 48.0\text{ mm}$, trụ $\varnothing 6.25\text{ mm}$ cao $4.0\text{ mm}$ (khớp khoảng hở kính LCD $4.0\text{ mm}$), lỗ ren tự taro M3 $\varnothing 2.9\text{ mm}$ sâu $4.8\text{ mm}$ (dùng ốc M3×6).
* **Cửa sổ màn hình:** $75.04 \times 50.31\text{ mm}$ (nghiêng $\approx 60^\circ$), căn lệch đúng theo viền đen thực tế của tấm nền 3.5" (cách thành trong phía cổng USB-C $16.36\text{ mm}$, phía cảm biến sáng $11.10\text{ mm}$).
* **3 Lỗ gắn Switch cơ Cherry MX:** $14.0 \times 14.0\text{ mm}$ (pitch chuẩn $19.0\text{ mm}$, có bậc $1.5\text{ mm}$ snap-fit bên dưới).
* **1 Lỗ công tắc gạt:** $8.5 \times 4.0\text{ mm}$.
* **1 Lỗ Rotary Encoder EC11 / KY-040:** $\varnothing 7.2\text{ mm}$ (mặt phím dày $2.0\text{ mm}$ đủ ren bắt đai ốc M7, tránh hoàn toàn trụ ốc đáy và công tắc gạt).
* **Cổng USB-C bên hông trái:** Khe bo tròn $13.5 \times 7.0\text{ mm}$ nghiêng $60^\circ$, tâm cách mặt trong viền trước $7.35\text{ mm}$ đúng chuẩn `es32-035 - Housing.STL`.
* **4 Điểm bắt ốc nắp chữ L:** 2 trụ đáy trước (cao $6.5\text{ mm}$, nằm dưới đáy PCB KY-040) + 2 **khối góc vuông có gân vát $45^\circ$ bên dưới** ở góc lưng trên (dính đặc vào cả thành bên lẫn trần, tự đỡ khi in không cần support), thụt vào $1.6\text{ mm}$ để nắp nằm phẳng hoàn toàn, lỗ ren M3 $\varnothing 2.8\text{ mm}$.

### B. Nắp đáy + lưng chữ L (`LCover` trong `casse_cute.sc` / `case_cute_bottom.stl`)
* **Kích thước:** Rộng $102.0\text{ mm}$ (khe hở $0.25\text{ mm}$ mỗi bên), dày **$1.6\text{ mm}$**, cạnh đáy dài $89.75\text{ mm}$, cạnh lưng cao $75.75\text{ mm}$.
* **Khay gắn mạch sạc TP4056 Type-C (`28.0 × 17.3 mm`):** Tích hợp sẵn ngay chính giữa mép dưới mặt lưng gồm khe Type-C bo tròn $10.8 \times 5.0\text{ mm}$ (nâng đế $1.0\text{ mm}$ tránh cấn đầu cáp xuống mặt bàn), 2 vách dẫn hướng lồng trong $17.8\text{ mm}$ và gờ chặn trước chống tụt mạch khi cắm dây sạc.
* **4 Lỗ ốc M3 bắt chìm:** 2 lỗ mặt đáy trước + 2 lỗ mặt lưng trên ($\varnothing 3.2\text{ mm}$, bậc chìm $\varnothing 6.2\text{ mm}$ sâu $1.0\text{ mm}$).
* **Khe tản nhiệt kép:** 5 khe mặt đáy ($40.0 \times 2.5\text{ mm}$) + 5 khe mặt lưng ($45.0 \times 2.5\text{ mm}$) giúp đối lưu khí nóng trực tiếp sau chip ESP32.

---

## 3. Khuyến nghị cài đặt in 3D (Slicer Settings)

| Chi tiết | Hướng đặt in | Support | Lớp in (Layer) |
| :--- | :--- | :--- | :--- |
| **Thân vỏ (`case_cute.stl`)** | Đặt **mặt đáy bàn** nằm phẳng trên bàn in | Dùng Tree Support nhẹ cho vách trên và 4 trụ màn hình | `0.16 - 0.20 mm` |
| **Nắp chữ L (`case_cute_bottom.stl`)** | Đặt **cạnh bên hông** của chữ L nằm phẳng trên bàn in (đã tự xoay sẵn trong file STL) | Tree Support nhẹ cho khay đỡ TP4056 | `0.20 mm` |
