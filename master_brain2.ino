#include <SPI.h>
#include <Adafruit_NeoPixel.h>
#include <TRSensors.h>

// --- Hardware Pins ---
#define RGB_PIN     7
#define TRIG        3
#define ECHO        2

#define PWMA 6    
#define AIN2 A0   
#define AIN1 A1   
#define PWMB 5    
#define BIN1 A2   
#define BIN2 A3   

Adafruit_NeoPixel strip = Adafruit_NeoPixel(4, RGB_PIN, NEO_GRB + NEO_KHZ800);
TRSensors trs = TRSensors();
unsigned int sensorValues[5];

// ==========================================
// PID TUNING VARIABLES
// ==========================================
float Kp = 0.08; 
float Kd = 0.8;
int lastError = 0;

int baseSpeed = 50;       // Constant safe turning speed
int maxSpeed = 90;        // Absolute limit for PID spikes

// --- STRATEGY VARIABLES ---
unsigned long lastDecisionTime = 0;
int currentBiasError = -3000; // Always default to Left
int activeOverride = 0;       // Locks in the turn decision

// --- THE LOOP BREAKER (Counter + Timer) ---
int consecutiveLefts = 0;
int maxConsecutiveLefts = 4;

unsigned long loopStartTime = 0;
unsigned long maxLoopDuration = 5000; 

// --- THE CURIOSITY ENGINE ---
// 20% chance to make a completely random decision.
int curiosityChance = 20; 

void setup() {
  Serial.begin(115200);
  
  strip.begin();
  setLEDs(255, 100, 0);
  
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(PWMA, OUTPUT); pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT); pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);

  // Seed the random number generator using analog noise
  randomSeed(analogRead(A4));

  calibrateRobot();
}

void loop() {
  // 1. OBSTACLE DETECTION (8 cm)
  long distance = getDistance();
  if (distance > 0 && distance < 8) {
    setLEDs(255, 0, 0); 
 
    driveMotors(0, 0); 
    delay(50);
    
    driveMotors(-60, -60); 
    delay(200); 
    
    driveMotors(70, -70); 
    delay(400);
    
    unsigned long spinTimer = millis();
    while (millis() - spinTimer < 2000) { 
      trs.readLine(sensorValues);
      if (sensorValues[2] > 400) break; 
    }

    consecutiveLefts = 0; 
    return; 
  } 

  // 2. Read Sensors
  unsigned int position = trs.readLine(sensorValues);
  
  // 3. Calculate Base Error
  int error = position - 2000;

  // 4. THE MASTER INTERSECTION HANDLING
  bool leftSeesLine = sensorValues[0] > 600;
  bool rightSeesLine = sensorValues[4] > 600;

  if (leftSeesLine || rightSeesLine) {

    unsigned long currentTime = millis();

    if (currentTime - lastDecisionTime > 500) {
      lastDecisionTime = currentTime;
      
      int diceRoll = random(0, 100);
      bool isCurious = false;

      // ----------------------------------------
      // STEP A: Decide what we WANT to do
      // ----------------------------------------
      if (diceRoll < curiosityChance) {
        // CURIOSITY MODE
        isCurious = true;
        int randomDirection = random(0, 2); 
        if (randomDirection == 0) currentBiasError = -3000; 
        else currentBiasError = 3000;  
        consecutiveLefts = 0;   
      } else {
        // DISCIPLINED MODE
        consecutiveLefts++; 
        if (consecutiveLefts == 1) loopStartTime = currentTime; 

        if (consecutiveLefts >= maxConsecutiveLefts) {
          unsigned long loopDuration = currentTime - loopStartTime;
          if (loopDuration < maxLoopDuration) {
            currentBiasError = 3000; 
            consecutiveLefts = 0;    
          } else {
            currentBiasError = -3000; 
            consecutiveLefts = 1;     
            loopStartTime = currentTime;
          }
        } else {
          currentBiasError = -3000; 
        }
      }

      // ----------------------------------------
      // STEP B: The Reality Check!
      // ----------------------------------------
      if (currentBiasError == -3000 && leftSeesLine) {
        activeOverride = -3000; 
        if (isCurious) setLEDs(255, 255, 255); else setLEDs(0, 0, 255);
      } 
      else if (currentBiasError == 3000 && rightSeesLine) {
        activeOverride = 3000; 
        if (isCurious) setLEDs(255, 255, 255); else setLEDs(255, 255, 0);
      } 
      else {
        activeOverride = 0; 
        setLEDs(0, 255, 0); 
      }
    }

    if (activeOverride != 0) {
      error = activeOverride;
    }
    
  } else {
    setLEDs(0, 255, 0);
    activeOverride = 0; 
  }

  // The PID Equation
  int motorSpeedChange = (Kp * error) + (Kd * (error - lastError));
  lastError = error;

  int leftMotorSpeed = baseSpeed + motorSpeedChange;
  int rightMotorSpeed = baseSpeed - motorSpeedChange;

  leftMotorSpeed = constrain(leftMotorSpeed, -maxSpeed, maxSpeed);
  rightMotorSpeed = constrain(rightMotorSpeed, -maxSpeed, maxSpeed);

  driveMotors(leftMotorSpeed, rightMotorSpeed);
}

// ==========================================
// HELPER FUNCTIONS
// ==========================================

void calibrateRobot() {
  for (int i = 0; i < 100; i++) {
    trs.calibrate();
    delay(40);
  }
  setLEDs(0, 255, 0); 
  delay(1000);
}

void driveMotors(int leftSpeed, int rightSpeed) {
  if (leftSpeed >= 0) {
    digitalWrite(AIN1, LOW); digitalWrite(AIN2, HIGH); 
    analogWrite(PWMA, leftSpeed);
  } else {
    digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW); 
    analogWrite(PWMA, -leftSpeed); 
  }
  
  if (rightSpeed >= 0) {
    digitalWrite(BIN1, LOW); digitalWrite(BIN2, HIGH);
    analogWrite(PWMB, rightSpeed);
  } else {
    digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW);
    analogWrite(PWMB, -rightSpeed); 
  }
}

long getDistance() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH, 10000); 
  if (duration == 0) return 999;
  return duration / 58;
}

void setLEDs(uint8_t r, uint8_t g, uint8_t b) {
  for(int i=0; i<4; i++) strip.setPixelColor(i, r, g, b);
  strip.show();
}
