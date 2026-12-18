// Temperature-based fan speed control with adjustable setpoint
// TMP36 sensor + L293D motor driver + DC fan
// Features:
//  - adjustable temperature setpoint (potentiometer)
//  - hysteresis to avoid rapid on/off switching
//  - proportional fan speed
//  - moving-average filter for sensor noise
//  - LED status indication (normal / cooling / overheat)
//  - sensor fault detection with fail-safe mode (fan 100%, red LED blinks)
//  - fault debounce: state changes only after 5 consecutive readings
//  - serial monitoring

const int fanPin    = 9;   // PWM -> L293D Enable 1
const int tempPin   = A0;  // TMP36 output
const int setPin    = A1;  // potentiometer (setpoint)
const int greenLed  = 4;   // normal
const int yellowLed = 5;   // fan running
const int redLed    = 6;   // overheat / sensor fault

const float HYSTERESIS = 2.0;   // °C below setpoint to switch fan off
const float RANGE      = 10.0;  // °C above setpoint to reach full speed

// Valid sensor range: readings outside it mean a broken/disconnected sensor
const float TEMP_MIN_VALID = -30.0;
const float TEMP_MAX_VALID = 110.0;
const int   FAULT_CONFIRM  = 5;   // readings in a row needed to change fault state

// Moving-average filter
const int N = 10;
float samples[N];
int idx = 0;
bool filled = false;

bool fanOn = false;
bool blinkState = false;
bool sensorFault = false;
int  faultCount = 0;

float readTemperature() {
  int reading = analogRead(tempPin);
  float voltage = reading * (5.0 / 1024.0);
  return (voltage - 0.5) * 100.0;
}

float filteredTemperature(float raw) {
  samples[idx] = raw;
  idx = (idx + 1) % N;
  if (idx == 0) filled = true;

  int count = filled ? N : idx;
  float sum = 0;
  for (int i = 0; i < count; i++) sum += samples[i];
  return sum / count;
}

void setup() {
  pinMode(fanPin, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  float raw = readTemperature();

  // ===== FAIL-SAFE: sensor fault detection =====
  // Checked on the raw value, so the filter does not hide or delay the fault
  bool outOfRange = (raw < TEMP_MIN_VALID || raw > TEMP_MAX_VALID);

  // Debounce: change state only after several consistent readings
  if (outOfRange != sensorFault) {
    faultCount++;
    if (faultCount >= FAULT_CONFIRM) {
      sensorFault = outOfRange;
      faultCount = 0;
    }
  } else {
    faultCount = 0;
  }

  if (sensorFault) {
    analogWrite(fanPin, 255);          // safest state: full cooling
    digitalWrite(greenLed, LOW);
    digitalWrite(yellowLed, LOW);
    blinkState = !blinkState;          // red LED blinks
    digitalWrite(redLed, blinkState);

    Serial.print("SENSOR FAULT! Raw: ");
    Serial.print(raw, 1);
    Serial.println(" C | Fan: 100 % (fail-safe)");

    filled = false;                    // reset filter so old data is not reused
    idx = 0;
    fanOn = true;
    delay(200);
    return;
  }

  // Skip unconfirmed out-of-range readings so they do not enter the filter
  if (outOfRange) {
    delay(200);
    return;
  }

  float temp = filteredTemperature(raw);

  // Setpoint from potentiometer: 20..35 °C
  float setpoint = map(analogRead(setPin), 0, 1023, 200, 350) / 10.0;

  // Hysteresis control
  if (!fanOn && temp > setpoint)              fanOn = true;
  if (fanOn  && temp < setpoint - HYSTERESIS) fanOn = false;

  // Proportional speed
  int speed = 0;
  if (fanOn) {
    float ratio = (temp - (setpoint - HYSTERESIS)) / (RANGE + HYSTERESIS);
    ratio = constrain(ratio, 0.0, 1.0);
    speed = 100 + ratio * 155;   // 100..255
  }
  analogWrite(fanPin, speed);

  // Status LEDs
  bool overheat = temp > setpoint + RANGE;
  digitalWrite(greenLed,  !fanOn);
  digitalWrite(yellowLed, fanOn && !overheat);
  digitalWrite(redLed,    overheat);

  // Monitoring
  Serial.print("Temp: ");      Serial.print(temp, 1);
  Serial.print(" C | Set: ");  Serial.print(setpoint, 1);
  Serial.print(" C | Fan: ");  Serial.print(fanOn ? "ON " : "OFF");
  Serial.print(" | Speed: ");  Serial.print(map(speed, 0, 255, 0, 100));
  Serial.print(" %");
  if (overheat) Serial.print(" | OVERHEAT!");
  Serial.println();

  delay(200);
}
