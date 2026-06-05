📘 Smart Noise Monitoring System (ESP32 + SCADA + IoT)
🏭 Hệ thống giám sát tiếng ồn thông minh thời gian thực
📌 Giới thiệu

Đây là một hệ thống IoT sử dụng ESP32 + cảm biến âm thanh KY-037 để thu thập dữ liệu tiếng ồn môi trường, xử lý tín hiệu và hiển thị realtime trên giao diện web dạng SCADA Dashboard.

Hệ thống mô phỏng một mô hình giám sát công nghiệp thu nhỏ với các thành phần:

📡 Thu thập dữ liệu âm thanh
🧠 Xử lý tín hiệu (lọc nhiễu, baseline, energy)
🌈 Điều khiển LED RGB theo mức độ tiếng ồn
📊 Hiển thị oscilloscope + FFT + history trên web
🔄 Truyền dữ liệu realtime qua WebSocket
⚙️ Phần cứng sử dụng
Thiết bị	Chức năng
ESP32 Dev Module	Vi điều khiển chính
KY-037 Microphone	Thu tín hiệu âm thanh analog
RGB LED	Hiển thị trạng thái
Breadboard + dây nối	Kết nối mạch
🔌 Sơ đồ kết nối
KY-037	ESP32
AO	GPIO 34
VCC	3.3V
GND	GND
RGB LED	ESP32
R	GPIO 25
G	GPIO 26
B	GPIO 27
GND	GND
🚀 Tính năng chính
📡 ESP32
Kết nối WiFi
Đọc tín hiệu analog từ KY-037
Lọc tín hiệu (EMA filter)
Tính energy và baseline
Điều khiển LED RGB theo mức độ âm thanh
Gửi dữ liệu qua WebSocket realtime
🌐 Web SCADA
📈 Oscilloscope (dạng sóng realtime)
📊 FFT spectrum (giả lập phổ tần số)
📜 History chart (lịch sử tín hiệu)
🟢🟡🔴 Dashboard trạng thái cảnh báo
⚡ Cập nhật realtime không reload trang
📊 Thuật toán xử lý tín hiệu

Hệ thống sử dụng các bước xử lý:

Đọc ADC từ KY-037
Lọc nhiễu:
filtered = 0.85 * old + 0.15 * new;
Tính baseline động
Tính tín hiệu:
sig = filtered - baseline;
energy = abs(sig);
Phân mức:
Low → LED xanh
Medium → LED vàng
High → LED đỏ
🌈 Điều khiển LED RGB
Mức năng lượng	Màu
< 30	🟢 Xanh
30 - 120	🟡 Vàng
> 120	🔴 Đỏ
📡 Giao tiếp WebSocket

ESP32 gửi dữ liệu dạng JSON:

{
  "signal": 120.5,
  "energy": 80.2,
  "fft": [10, 20, 30, 40, 50]
}
💻 Cài đặt & chạy
1️⃣ Cài Arduino IDE
Arduino IDE 2.x
2️⃣ Cài ESP32 Board

Thêm link vào Preferences:

https://espressif.github.io/arduino-esp32/package_esp32_index.json

Cài:

ESP32 by Espressif Systems
3️⃣ Upload code ESP32
Chọn board: ESP32 Dev Module
Upload code từ file .ino
4️⃣ Chạy Web

Mở file:

index.html

👉 sửa IP ESP32 trong code:

let ws = new WebSocket("ws://192.168.x.x:81/");
🧪 Kết quả đạt được

✔ Giám sát tiếng ồn realtime
✔ LED RGB phản hồi theo môi trường
✔ Web SCADA trực quan
✔ Truyền dữ liệu độ trễ thấp
✔ Mô phỏng hệ thống công nghiệp

⚠️ Hạn chế
KY-037 không đo chính xác dB
FFT hiện tại là mô phỏng
ESP32 hạn chế xử lý AI nâng cao
Dễ nhiễu khi môi trường rung hoặc chạm tay
🚀 Hướng phát triển
📊 FFT thật (DSP)
🧠 AI phân loại âm thanh (xe / người / nhạc)
☁️ Cloud database (Firebase / AWS)
📱 App mobile SCADA
🔊 Micro MEMS I2S (đo chuẩn hơn KY-037)

👨‍💻 Tác giả

Sinh viên: Lù Ngọc Tân
Dự án: TRẠM GIÁM SÁT TIẾNG ỒN THÔNG MINH
Công nghệ: ESP32 + WebSocket + SCADA

⭐ Nếu bạn thích dự án
⭐ Star repo
🍴 Fork để nâng cấp
🔧 Customize thêm AI / Cloud / FFT thật
