#include <Wire.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);
  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);

  // Wake up MPU6050
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  dht.begin();

  Serial.println("Machine Monitoring Started");
}

void loop() {

  // Temperature reading
  float temperature = dht.readTemperature();

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");
  bool highTemp = temperature > 40;

  // MPU6050 acceleration reading
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);

  Wire.requestFrom(0x68, 6, true);

  int16_t ax = Wire.read() << 8 | Wire.read();
  int16_t ay = Wire.read() << 8 | Wire.read();
  int16_t az = Wire.read() << 8 | Wire.read();

  Serial.print("X: ");
  Serial.print(ax);

  Serial.print(" Y: ");
  Serial.print(ay);

  Serial.print(" Z: ");
  Serial.println(az);
  // MPU6050 Gyroscope reading
Wire.beginTransmission(0x68);
Wire.write(0x43);
Wire.endTransmission(false);

Wire.requestFrom(0x68, 6, true);

int16_t gx = Wire.read() << 8 | Wire.read();
int16_t gy = Wire.read() << 8 | Wire.read();
int16_t gz = Wire.read() << 8 | Wire.read();

Serial.print("Gyro X: ");
Serial.print(gx / 131.0);

Serial.print(" Gyro Y: ");
Serial.print(gy / 131.0);

Serial.print(" Gyro Z: ");
Serial.println(gz / 131.0);
// Machine movement monitoring

if (highTemp || abs(ax) > 24576 || abs(ay) > 24576 || abs(az) > 24576 ||
    abs(gx) > 3930 || abs(gy) > 3930 || abs(gz) > 3930) {

  Serial.println("WARNING: Machine Condition Abnormal!");
  digitalWrite(18, HIGH);
  tone(19, 1000);

}
else {
  Serial.println("Machine Condition: NORMAL");
  digitalWrite(18, LOW);
  noTone(19);
} 
 

Serial.println("----------------");

  delay(2000);
}