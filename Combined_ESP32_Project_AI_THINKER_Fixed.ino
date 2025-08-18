#include "esp_camera.h"
#include <WiFi.h>
#include <ESP32Servo.h>  // Thêm thư viện điều khiển Servo

// ===================
// Chọn model camera
// ===================
#define CAMERA_MODEL_AI_THINKER
#include "camera_pins.h"

// ===================
// Thông tin WiFi
// ===================
const char *ssid = "Thu Nam";
const char *password = "thunam12345";

// ===================
// Servo & HC-SR04
// ===================
#define SERVO_PIN 2  // GPIO14 - PWM servo (safe pin)
#define TRIG_PIN  13   // GPIO32 - Trigger HC-SR04
#define ECHO_PIN  15   // GPIO33 - Echo HC-SR04 (phải chia áp 5V -> 3.3V)

Servo myServo;
long duration;
int distance;

void startCameraServer();
void setupLedFlash(int pin);

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  // ===== Cấu hình camera =====
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_UXGA;
  config.pixel_format = PIXFORMAT_JPEG;
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;
  config.fb_count = 1;

  if (config.pixel_format == PIXFORMAT_JPEG) {
    if (psramFound()) {
      config.jpeg_quality = 10;
      config.fb_count = 2;
      config.grab_mode = CAMERA_GRAB_LATEST;
    } else {
      config.frame_size = FRAMESIZE_SVGA;
      config.fb_location = CAMERA_FB_IN_DRAM;
    }
  }

  // Khởi tạo camera
  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Lỗi khởi tạo camera");
    return;
  }

  // ===== Khởi tạo servo =====
  myServo.attach(SERVO_PIN);
  myServo.write(0); // Đóng ban đầu

  // ===== Khởi tạo cảm biến =====
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // ===== Kết nối WiFi =====
  WiFi.begin(ssid, password);
  WiFi.setSleep(false);
  Serial.print("Đang kết nối WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi đã kết nối");
  Serial.println(WiFi.localIP());

  // ===== Khởi động server camera =====
  startCameraServer();
  Serial.println("Camera sẵn sàng!");
}

void loop() {
  // Đọc khoảng cách từ HC-SR04
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000); // timeout 30ms
  distance = duration * 0.034 / 2;
  // Điều khiển servo dựa vào khoảng cách
  if (distance > 0 && distance < 20) {
    Serial.print("Phát hiện xe!!! Khoảng cách: ");
    Serial.print(distance);
    Serial.println(" cm");
    Serial.println("Mở cửa");
    myServo.write(90); // Mở
    delay(3000);
    myServo.write(0);  // Đóng
    delay(500);
  }

  delay(200);
}
