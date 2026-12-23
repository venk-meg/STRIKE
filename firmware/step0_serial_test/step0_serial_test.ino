// STRIKE - Step 0: bare serial + LED test (no sensor code at all)
//
// Purpose: confirm the Feather can be uploaded to and that the Serial Monitor
// actually shows output, before bringing the BNO085 back into the picture.
// If this doesn't show anything in the Serial Monitor, the problem is in the
// upload/board/port setup, not the sensor or its wiring.
//
// This board's native USB serial (Serial) is provided by TinyUSB. This header
// has to be included for the linker to pull that in, even though we don't
// call any of its functions directly.
#include <Adafruit_TinyUSB.h>

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
}

unsigned long count = 0;

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(250);
  digitalWrite(LED_BUILTIN, LOW);
  delay(250);

  count++;
  Serial.print("hello ");
  Serial.println(count);
}
