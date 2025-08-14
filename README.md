# ESP32-CAM Car Detection System

Hệ thống phát hiện xe tự động sử dụng ESP32-CAM, cảm biến siêu âm HC-SR04 và servo motor để điều khiển barrier.

## 🎯 Tính năng

- **Camera livestream**: Xem video trực tiếp từ ESP32-CAM
- **Phát hiện xe**: Sử dụng cảm biến siêu âm để phát hiện xe khi khoảng cách < 20cm
- **Điều khiển barrier**: Servo motor tự động mở/đóng barrier
- **Giao diện web**: Interface đẹp mắt hiển thị trạng thái real-time
- **WebSocket**: Cập nhật dữ liệu theo thời gian thực

## 📋 Yêu cầu phần cứng

### Board và linh kiện
- **ESP32-CAM** (ESP_EYE model với PSRAM)
- **HC-SR04** Ultrasonic Sensor 
- **Servo Motor** (SG90 hoặc tương tự)
- **Breadboard** và dây jumper
- **Nguồn cấp** 5V cho ESP32

### Kết nối chân
```
ESP32-CAM -> Linh kiện
Pin 2     -> Servo Signal
Pin 13   -> HC-SR04 Trigger
Pin 15    -> HC-SR04 Echo
GND       -> GND chung
5V        -> VCC (HC-SR04, Servo)
```
