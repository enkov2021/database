#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// KONFIGURASI FISIK (UBAH DISINI)
// ==========================================
const float WHEEL_DIAMETER_CM = 4.0; // Diameter roda (cm)
const int ENCODER_STEPS = 40;        // Resolusi encoder

// PIN DEFINITIONS (ESP32)
#define ENC_CLK_PIN 25
#define ENC_DT_PIN  26
#define ENC_SW_PIN  4  // Tombol di Encoder untuk Reset

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

volatile long encoderCount = 0;
volatile int lastEncoded = 0;

// INTERRUPT SERVICE ROUTINE
void IRAM_ATTR updateEncoder() {
  int MSB = digitalRead(ENC_CLK_PIN);
  int LSB = digitalRead(ENC_DT_PIN);
  int encoded = (MSB << 1) | LSB;
  int sum = (lastEncoded << 2) | encoded;

  if(sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encoderCount++;
  if(sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encoderCount--;

  lastEncoded = encoded;
}

void setup() {
  Serial.begin(115200);

  // Init OLED
  Wire.begin(21, 22); // SDA, SCL
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED Error")); for(;;);
  }

  // Init Pins
  pinMode(ENC_CLK_PIN, INPUT_PULLUP);
  pinMode(ENC_DT_PIN, INPUT_PULLUP);
  pinMode(ENC_SW_PIN, INPUT_PULLUP);

  // Init Interrupt (SUDAH DIPERBAIKI)
  attachInterrupt(digitalPinToInterrupt(ENC_CLK_PIN), updateEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_DT_PIN), updateEncoder, CHANGE);

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.print("SIAP TES");
  display.display();
  delay(1000);
}

void loop() {
  // Tombol Reset
  if(digitalRead(ENC_SW_PIN) == LOW) {
    encoderCount = 0;
    delay(200);
  }

  // Hitung Jarak
  float rotations = (float)encoderCount / (float)ENCODER_STEPS;
  float distanceCM = rotations * (3.14159 * WHEEL_DIAMETER_CM);

  // Tampilkan
  display.clearDisplay();
  
  display.setTextSize(1);
  display.setCursor(0,0);
  display.print("Step: "); display.println(encoderCount);
  
  display.setTextSize(2);
  display.setCursor(0, 25);
  display.print(distanceCM, 1); // 1 angka belakang koma
  display.println(" cm");
  
  display.setTextSize(1);
  display.setCursor(0, 50);
  display.print("Tekan utk Reset");
  
  display.display();
  delay(50);
}