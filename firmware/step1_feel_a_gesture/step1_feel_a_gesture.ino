// STRIKE - Step 1: Feel a gesture
//
// Goal: read the BNO085 IMU strapped to the index finger, print its gyroscope
// values, and turn the Feather's onboard LED on when a quick "flick" is
// detected (a fast spin of the finger).
//
// Wiring (SPI, confirmed working on this board):
//   BNO085 SCL (SCK)  -> Feather SCK  (hardware SPI clock pin)
//   BNO085 SDA (MISO) -> Feather MI   (hardware SPI MISO pin)
//   BNO085 DI  (MOSI) -> Feather MO   (hardware SPI MOSI pin)
//   BNO085 CS   -> Feather pin 9
//   BNO085 INT  -> Feather pin 10
//   BNO085 RST  -> Feather pin 11
//   BNO085 VIN, GND -> Feather 3V, GND
//
// Library needed: "Adafruit BNO08x" (Arduino IDE > Library Manager).

#include <Adafruit_BNO08x.h>
#include <SPI.h>

#define BNO08X_CS    9
#define BNO08X_INT  10
#define BNO08X_RST  11

// How fast the gyro has to spin (radians/sec) to count as a flick.
// Start here, watch the printed numbers while you flick, then adjust.
#define FLICK_THRESHOLD 4.0

// How long the LED stays on after a flick is seen, so you can actually see it.
#define LED_HOLD_MS 200

Adafruit_BNO08x bno08x(BNO08X_RST);
sh2_SensorValue_t sensorValue;

unsigned long ledOffAt = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  SPI.begin();

  if (!bno08x.begin_SPI(BNO08X_CS, BNO08X_INT, &SPI)) {
    Serial.println("Could not find the BNO085 - check wiring.");
    while (1) delay(10);
  }
  Serial.println("BNO085 found.");

  // Only the gyroscope report, since that's all step 1 needs.
  bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, 10000); // 100 Hz
}

void loop() {
  if (bno08x.wasReset()) {
    bno08x.enableReport(SH2_GYROSCOPE_CALIBRATED, 10000);
  }

  if (bno08x.getSensorEvent(&sensorValue) &&
      sensorValue.sensorId == SH2_GYROSCOPE_CALIBRATED) {

    float x = sensorValue.un.gyroscope.x;
    float y = sensorValue.un.gyroscope.y;
    float z = sensorValue.un.gyroscope.z;

    // Overall spin speed, regardless of which way the finger flicked.
    float speed = sqrt(x * x + y * y + z * z);

    Serial.print("gyro x,y,z,speed: ");
    Serial.print(x); Serial.print(",");
    Serial.print(y); Serial.print(",");
    Serial.print(z); Serial.print(",");
    Serial.println(speed);

    if (speed > FLICK_THRESHOLD) {
      digitalWrite(LED_BUILTIN, HIGH);
      ledOffAt = millis() + LED_HOLD_MS;
    }
  }

  // Turn the LED back off once its hold time is up.
  if (ledOffAt != 0 && millis() > ledOffAt) {
    digitalWrite(LED_BUILTIN, LOW);
    ledOffAt = 0;
  }
}
