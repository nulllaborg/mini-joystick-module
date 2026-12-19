#include <Wire.h>

const uint8_t address = 0x5A;
const uint8_t regs[] = {0x10, 0x11, 0x20, 0x21, 0x22, 0x23, 0x24};
int previous[7] = {-1,-1,-1,-1,-1,-1,-1};
unsigned long lastAxes = 0;

int readByteAt(uint8_t reg) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return -1;
  if (Wire.requestFrom(address, (uint8_t)1) != 1) return -1;
  return Wire.read();
}

void setup() {
  Serial.begin(115200);
#if defined(ARDUINO_ARCH_ESP32)
  Wire.begin(21, 22); // SDA, SCL on Maker-ESP32 V2
#else
  Wire.begin();
#endif
  Wire.setClock(100000);
}

void loop() {
  int values[7];
  for (int i = 0; i < 7; ++i) {
    values[i] = readByteAt(regs[i]);
    if (values[i] < 0) {
      Serial.print("Read failed at 0x");
      Serial.print(address, HEX);
      Serial.print(" register 0x");
      Serial.println(regs[i], HEX);
      previous[0] = -1;
      delay(1000);
      return;
    }
  }

  bool first = previous[0] < 0;
  for (int i = 2; i < 7; ++i) {
    if (first || previous[i] != values[i]) {
      Serial.print("Button 0x");
      Serial.print(regs[i], HEX);
      Serial.print(" = ");
      Serial.println(values[i]);
      previous[i] = values[i];
    }
  }
  if (first || millis() - lastAxes >= 250) {
    Serial.print("X=");
    Serial.print(values[0]);
    Serial.print(" Y=");
    Serial.println(values[1]);
    previous[0] = values[0];
    lastAxes = millis();
  }
  delay(10);
}
