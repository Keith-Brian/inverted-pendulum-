#include <Servo.h>
#include <Arduino.h>

/* ================= ESC CONFIG ================= */
Servo esc;
const int escPin = 9;

const int ESC_MIN = 1000;   // stop
const int ESC_LOW = 1100;   // low speed
const int ESC_ARM = 1000;   // arming signal

/* ================= IR SENSOR CONFIG ================= */
#define IR_PIN 2
#define MARKERS 3
#define SAMPLE_TIME 1000  // ms

volatile unsigned long pulseCount = 0;
volatile unsigned long lastPulseTime = 0;

unsigned long lastSampleTime = 0;

/* ================= INTERRUPT ================= */
void IR_ISR() {
  unsigned long now = micros();

  // debounce / noise filter
  if (now - lastPulseTime > 500) {  // 500 µs
    pulseCount++;
    lastPulseTime = now;
  }
}

/* ================= SETUP ================= */
void setup() {
  Serial.begin(9600);

  // ESC setup
  esc.attach(escPin);
  Serial.println("Arming ESC...");
  esc.writeMicroseconds(ESC_ARM);
  delay(3000);

  Serial.println("Running motor at low speed...");
  esc.writeMicroseconds(ESC_LOW);

  // IR sensor setup
  pinMode(IR_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(IR_PIN), IR_ISR, FALLING);

  lastSampleTime = millis();
}

/* ================= LOOP ================= */
void loop() {
  unsigned long now = millis();

  if (now - lastSampleTime >= SAMPLE_TIME) {
    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    float revolutions = (float)pulses / MARKERS;
    float rpm = (revolutions * 60000.0) / SAMPLE_TIME;

    Serial.print("Pulses: ");
    Serial.print(pulses);
    Serial.print(" | RPM: ");
    Serial.println(rpm);

    lastSampleTime = now;
  }
}
