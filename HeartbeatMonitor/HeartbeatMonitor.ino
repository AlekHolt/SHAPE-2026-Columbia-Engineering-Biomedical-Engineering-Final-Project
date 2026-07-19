#define USE_ARDUINO_INTERRUPTS true


#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PulseSensorPlayground.h>


// ==================================================
// OLED SETTINGS
// ==================================================


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1


Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);


// ==================================================
// PIN CONNECTIONS
// ==================================================


const int PULSE_SENSOR_PIN = A0;
const int BUTTON_PIN = 7;
const int BUZZER_PIN = 8;
const int MOTOR_PIN = 9;
const int LED_PIN = LED_BUILTIN;


// ==================================================
// SETTINGS
// ==================================================


// Adjust between about 500 and 550 if necessary.
const int PULSE_THRESHOLD = 520;


// Alarm turns on when BPM is greater than 80.
const int ALERT_BPM = 80;


// Turn alarm off if no heartbeat is detected
// for three seconds.
const unsigned long NO_PULSE_TIMEOUT = 3000;


// Button debounce time.
const unsigned long DEBOUNCE_TIME = 50;


// ==================================================
// VARIABLES
// ==================================================


PulseSensorPlayground pulseSensor;


int bpm = 0;


bool screenWorking = false;
bool pulseDetected = false;
bool alarmActive = false;
bool alarmMuted = false;
bool pulseSensorWorking = false;


unsigned long lastBeatTime = 0;


// Button debounce variables.
bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastButtonChangeTime = 0;


// ==================================================
// OLED ADDRESS DETECTION
// ==================================================


byte findOledAddress()
{
  byte possibleAddresses[] = {0x3C, 0x3D};


  for (byte i = 0; i < 2; i++)
  {
    Wire.beginTransmission(possibleAddresses[i]);


    if (Wire.endTransmission() == 0)
    {
      return possibleAddresses[i];
    }
  }


  return 0;
}


// ==================================================
// ALARM CONTROL
// ==================================================


void turnAlarmOn()
{
  alarmActive = true;


  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(MOTOR_PIN, HIGH);
}


void turnAlarmOff()
{
  alarmActive = false;


  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(MOTOR_PIN, LOW);
}


void updateAlarm(int heartRate)
{
  // Reset the mute after the heart rate returns
  // to 80 BPM or below.
  if (heartRate <= ALERT_BPM)
  {
    alarmMuted = false;
    turnAlarmOff();
  }
  else if (heartRate > ALERT_BPM && heartRate <= 220)
  {
    if (alarmMuted)
    {
      turnAlarmOff();
    }
    else
    {
      turnAlarmOn();
    }
  }
}


// ==================================================
// DISPLAY FUNCTIONS
// ==================================================


void showStartingScreen()
{
  if (!screenWorking)
  {
    return;
  }


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);


  display.setTextSize(1);
  display.setCursor(22, 7);
  display.println(F("PULSE MONITOR"));


  display.setCursor(26, 28);
  display.println(F("Place finger"));


  display.setCursor(19, 44);
  display.println(F("Keep hand still"));


  display.display();
}


void showHeartRate(int heartRate)
{
  if (!screenWorking)
  {
    return;
  }


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);


  display.setTextSize(1);
  display.setCursor(30, 1);
  display.println(F("HEART RATE"));


  display.setTextSize(3);


  if (heartRate < 100)
  {
    display.setCursor(43, 17);
  }
  else
  {
    display.setCursor(25, 17);
  }


  display.print(heartRate);


  display.setTextSize(1);
  display.setCursor(53, 44);
  display.println(F("BPM"));


  if (alarmMuted)
  {
    display.setCursor(43, 55);
    display.println(F("MUTED"));
  }
  else if (alarmActive)
  {
    display.setCursor(30, 55);
    display.println(F("HIGH RATE!"));
  }
  else
  {
    display.setCursor(44, 55);
    display.println(F("NORMAL"));
  }


  display.display();
}


void showNoPulse()
{
  if (!screenWorking)
  {
    return;
  }


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);


  display.setTextSize(1);
  display.setCursor(22, 8);
  display.println(F("PULSE MONITOR"));


  display.setCursor(19, 29);
  display.println(F("No pulse found"));


  display.setCursor(26, 45);
  display.println(F("Place finger"));


  display.display();
}


void showSensorError()
{
  if (!screenWorking)
  {
    return;
  }


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);


  display.setTextSize(1);
  display.setCursor(22, 12);
  display.println(F("PULSE MONITOR"));


  display.setCursor(22, 32);
  display.println(F("Sensor error"));


  display.display();
}


// ==================================================
// BUTTON CONTROL
// ==================================================


void checkButton()
{
  bool buttonReading = digitalRead(BUTTON_PIN);


  // Restart debounce timer when the reading changes.
  if (buttonReading != lastButtonReading)
  {
    lastButtonChangeTime = millis();
  }


  // Accept the new reading after it stays stable.
  if (millis() - lastButtonChangeTime >= DEBOUNCE_TIME)
  {
    if (buttonReading != stableButtonState)
    {
      stableButtonState = buttonReading;


      // INPUT_PULLUP means LOW is button pressed.
      if (stableButtonState == LOW)
      {
        alarmMuted = true;
        turnAlarmOff();


        Serial.println(F("Button pressed: alarm muted."));


        if (pulseDetected)
        {
          showHeartRate(bpm);
        }
      }
    }
  }


  lastButtonReading = buttonReading;
}


// ==================================================
// SETUP
// ==================================================


void setup()
{
  Serial.begin(9600);


  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);


  turnAlarmOff();


  // Start I2C.
  Wire.begin();


  // Search for OLED at 0x3C or 0x3D.
  byte oledAddress = findOledAddress();


  if (oledAddress != 0)
  {
    Serial.print(F("OLED found at address 0x"));
    Serial.println(oledAddress, HEX);


    screenWorking = display.begin(
      SSD1306_SWITCHCAPVCC,
      oledAddress
    );
  }
  else
  {
    Serial.println(F("OLED NOT FOUND."));
    Serial.println(F("Check SDA, SCL, VCC and GND."));
  }


  if (screenWorking)
  {
    showStartingScreen();
  }
  else
  {
    Serial.println(F("Program continuing without OLED."));
  }


  // Configure pulse sensor.
  pulseSensor.analogInput(PULSE_SENSOR_PIN);
  pulseSensor.blinkOnPulse(LED_PIN);
  pulseSensor.setThreshold(PULSE_THRESHOLD);


  pulseSensorWorking = pulseSensor.begin();


  if (pulseSensorWorking)
  {
    Serial.println(F("Pulse sensor started."));
  }
  else
  {
    Serial.println(F("Pulse sensor failed."));
    showSensorError();
  }
}


// ==================================================
// MAIN LOOP
// ==================================================


void loop()
{
  unsigned long currentTime = millis();


  // Check the mute button continuously.
  checkButton();


  // Check for a heartbeat.
  if (pulseSensorWorking &&
      pulseSensor.sawStartOfBeat())
  {
    int newBpm = pulseSensor.getBeatsPerMinute();


    Serial.print(F("BPM: "));
    Serial.println(newBpm);


    // Ignore unrealistic readings.
    if (newBpm >= 30 && newBpm <= 220)
    {
      bpm = newBpm;
      pulseDetected = true;
      lastBeatTime = currentTime;


      updateAlarm(bpm);
      showHeartRate(bpm);


      if (alarmMuted)
      {
        Serial.println(F("Alarm muted."));
      }
      else if (alarmActive)
      {
        Serial.println(F("Buzzer and vibrator ON."));
      }
      else
      {
        Serial.println(F("Buzzer and vibrator OFF."));
      }
    }
  }


  // No heartbeat detected for three seconds.
  if (pulseDetected &&
      currentTime - lastBeatTime >= NO_PULSE_TIMEOUT)
  {
    pulseDetected = false;
    alarmMuted = false;
    bpm = 0;


    turnAlarmOff();
    showNoPulse();c


    Serial.println(F("No pulse detected."));
  }


  delay(2);
}


















=--------------------------------------------


#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PulseSensorPlayground.h>


// ---------------- OLED SETTINGS ----------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C


Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);


// ---------------- PIN CONNECTIONS ----------------
const int PULSE_SENSOR_PIN = A0;
const int SPEAKER_PIN = 8;
const int VIBRATOR_PIN = 9;


// ---------------- PULSE SETTINGS ----------------
const int THRESHOLD = 550;
const int BPM_ALARM_LIMIT = 80;


const int MIN_VALID_BPM = 35;
const int MAX_VALID_BPM = 220;


// Remove old BPM reading after 2.5 seconds
const unsigned long BPM_TIMEOUT = 2500;


// OLED refresh time
const unsigned long DISPLAY_INTERVAL = 200;


PulseSensorPlayground pulseSensor;


int currentBPM = 0;


unsigned long lastBeatTime = 0;
unsigned long lastDisplayTime = 0;


bool alarmActive = false;




void setup() {
  Serial.begin(115200);


  pinMode(SPEAKER_PIN, OUTPUT);
  pinMode(VIBRATOR_PIN, OUTPUT);


  // Start with speaker and vibrator OFF
  noTone(SPEAKER_PIN);
  digitalWrite(VIBRATOR_PIN, LOW);


  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed.");


    while (true) {
      noTone(SPEAKER_PIN);
      digitalWrite(VIBRATOR_PIN, LOW);
    }
  }


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(15, 15);
  display.println("Pulse");
  display.setCursor(10, 40);
  display.println("Monitor");
  display.display();


  // Configure PulseSensor
  pulseSensor.analogInput(PULSE_SENSOR_PIN);
  pulseSensor.setThreshold(THRESHOLD);


  if (!pulseSensor.begin()) {
    Serial.println("PulseSensor initialization failed.");


    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(10, 15);
    display.println("Sensor");
    display.setCursor(20, 40);
    display.println("Error");
    display.display();


    while (true) {
      noTone(SPEAKER_PIN);
      digitalWrite(VIBRATOR_PIN, LOW);
    }
  }


  delay(1000);
}




void loop() {
  unsigned long currentTime = millis();


  // Check whether a heartbeat was detected
  if (pulseSensor.sawStartOfBeat()) {
    int measuredBPM = pulseSensor.getBeatsPerMinute();


    // Accept only reasonable BPM values
    if (measuredBPM >= MIN_VALID_BPM &&
        measuredBPM <= MAX_VALID_BPM) {


      currentBPM = measuredBPM;
      lastBeatTime = currentTime;


      Serial.print("BPM: ");
      Serial.println(currentBPM);
    }
  }


  // Check whether the BPM reading is recent
  bool validBPM =
    lastBeatTime != 0 &&
    currentTime - lastBeatTime <= BPM_TIMEOUT;


  // Clear BPM when no finger or heartbeat is detected
  if (!validBPM) {
    currentBPM = 0;
  }


  // ------------------------------------------------
  // VIBRATOR AND SPEAKER CONTROL
  // ------------------------------------------------
  if (validBPM && currentBPM > BPM_ALARM_LIMIT) {
    digitalWrite(VIBRATOR_PIN, HIGH);  // Vibrator ON
    tone(SPEAKER_PIN, 1000);           // Speaker ON
    alarmActive = true;
  } else {
    digitalWrite(VIBRATOR_PIN, LOW);   // Vibrator OFF
    noTone(SPEAKER_PIN);               // Speaker OFF
    alarmActive = false;
  }


  // Update OLED
  if (currentTime - lastDisplayTime >= DISPLAY_INTERVAL) {
    lastDisplayTime = currentTime;
    updateDisplay(validBPM);
  }
}




void updateDisplay(bool validBPM) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);


  // Screen heading
  display.setTextSize(1);
  display.setCursor(5, 0);
  display.println("HEART RATE MONITOR");


  // Display BPM
  display.setTextSize(3);
  display.setCursor(10, 18);


  if (validBPM) {
    display.print(currentBPM);
  } else {
    display.print("--");
  }


  display.setTextSize(1);
  display.setCursor(88, 35);
  display.print("BPM");


  // Display status
  display.setCursor(0, 54);


  if (!validBPM) {
    display.print("Place finger on sensor");
  } else if (alarmActive) {
    display.print("ALERT: BPM ABOVE 80");
  } else {
    display.print("Status: Normal");
  }


  display.display();
}
