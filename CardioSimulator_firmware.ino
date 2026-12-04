#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <DFRobotDFPlayerMini.h>

/*
  CardioSimulator
  ESP32-S3 + OLED + DFPlayer Mini

  Project: Medical education heart sound simulator

  Button 1: Select next heart sound
  Button 2: Play selected heart sound

  OLED: I2C
  DFPlayer: Hardware UART1

  IMPORTANT:
  GPIO numbers below follow the uploaded KiCad schematic.
*/

// =====================================================
// 1. CONFIGURATION SECTION
// =====================================================

// ---------- ESP32-S3 GPIO CONNECTIONS ----------

const uint8_t OLED_SDA_PIN = 8;
const uint8_t OLED_SCL_PIN = 9;

const uint8_t BUTTON_NEXT_PIN = 4;
const uint8_t BUTTON_PLAY_PIN = 5;

const uint8_t DFPLAYER_ESP32_TX_PIN = 17;
const uint8_t DFPLAYER_ESP32_RX_PIN = 18;


// ---------- OLED CONFIGURATION ----------

// Default I2C address: 0x3C
// Change to 0x3D if required.
const uint8_t OLED_I2C_ADDRESS = 0x3C;

// 0 = SSD1306
// 1 = SH1106
#define OLED_USE_SH1106 0


// ---------- BUTTON CONFIGURATION ----------

// Buttons connect GPIO to GND when pressed.
// Therefore, pressed = LOW.
const uint8_t BUTTON_PRESSED_LEVEL = LOW;

const unsigned long DEBOUNCE_TIME_MS = 40;


// ---------- DFPLAYER CONFIGURATION ----------

const uint32_t DFPLAYER_BAUD_RATE = 9600;

const uint8_t DFPLAYER_VOLUME = 20;


// ---------- MENU CONFIGURATION ----------

struct HeartSound {
  const char* name;
  uint16_t fileNumber;
};

HeartSound heartSounds[] = {
  {"Normal Heart", 1},
  {"Tachycardia", 2},
  {"Bradycardia", 3},
  {"Murmur", 4}
};

const uint8_t NUMBER_OF_SOUNDS =
  sizeof(heartSounds) / sizeof(heartSounds[0]);


// =====================================================
// 2. LIBRARIES
// =====================================================



// =====================================================
// 3. OLED OBJECT
// =====================================================

#if OLED_USE_SH1106

U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(
  U8G2_R0,
  U8X8_PIN_NONE
);

#else

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(
  U8G2_R0,
  U8X8_PIN_NONE
);

#endif


// =====================================================
// 4. DFPLAYER OBJECT AND HARDWARE UART
// =====================================================

HardwareSerial dfSerial(1);

DFRobotDFPlayerMini dfPlayer;


// =====================================================
// 5. SYSTEM VARIABLES
// =====================================================

bool oledReady = false;
bool dfPlayerReady = false;

uint8_t selectedSound = 0;

bool soundPlaying = false;

const char* systemStatus = "Ready";

unsigned long lastDisplayUpdate = 0;

const unsigned long DISPLAY_REFRESH_MS = 150;


// =====================================================
// 6. BUTTON DEBOUNCING
// =====================================================

struct DebouncedButton {

  uint8_t pin;

  bool stableState;
  bool previousReading;

  unsigned long lastChangeTime;

  void begin(uint8_t gpio) {

    pin = gpio;

    pinMode(pin, INPUT_PULLUP);

    stableState = digitalRead(pin);
    previousReading = stableState;

    lastChangeTime = millis();
  }

  bool wasPressed() {

    bool currentReading = digitalRead(pin);

    if (currentReading != previousReading) {

      previousReading = currentReading;

      lastChangeTime = millis();
    }

    if (millis() - lastChangeTime >= DEBOUNCE_TIME_MS) {

      if (currentReading != stableState) {

        stableState = currentReading;

        // Generate one event only when the button
        // changes from released to pressed.

        if (stableState == BUTTON_PRESSED_LEVEL) {
          return true;
        }
      }
    }

    return false;
  }
};


DebouncedButton nextButton;
DebouncedButton playButton;


// =====================================================
// 7. OLED DISPLAY FUNCTIONS
// =====================================================

bool checkOLEDConnection() {

  Wire.beginTransmission(OLED_I2C_ADDRESS);

  return Wire.endTransmission() == 0;
}


void displayMessage(
  const char* line1,
  const char* line2
) {

  if (!oledReady) {
    return;
  }

  oled.clearBuffer();

  oled.setFont(u8g2_font_6x12_tf);

  oled.drawStr(0, 20, line1);
  oled.drawStr(0, 40, line2);

  oled.sendBuffer();
}


void displayStartup() {

  displayMessage(
    "CardioSimulator",
    "Initializing..."
  );
}


void displayDFPlayerError() {

  displayMessage(
    "DFPlayer ERROR!",
    "Check module / SD"
  );
}


void displayOLEDSerialError() {

  Serial.println("ERROR: OLED not detected.");
}


void updateDisplay() {

  if (!oledReady) {
    return;
  }

  oled.clearBuffer();

  // Header
  oled.setFont(u8g2_font_6x12_tf);

  oled.drawStr(0, 10, "CardioSimulator");

  oled.drawHLine(0, 13, 128);

  // Selected heart sound
  oled.setFont(u8g2_font_6x12_tf);

  oled.drawStr(0, 29, "Selected:");

  oled.setFont(u8g2_font_7x14_tf);

  oled.drawStr(
    0,
    46,
    heartSounds[selectedSound].name
  );

  // Current status
  oled.setFont(u8g2_font_5x8_tf);

  oled.drawHLine(0, 51, 128);

  oled.drawStr(0, 62, "Status:");

  oled.drawStr(38, 62, systemStatus);

  oled.sendBuffer();
}


// =====================================================
// 8. INITIALIZE OLED
// =====================================================

void initializeOLED() {

  Wire.begin(
    OLED_SDA_PIN,
    OLED_SCL_PIN
  );

  Wire.setClock(100000);

  if (!checkOLEDConnection()) {

    oledReady = false;

    displayOLEDSerialError();

    return;
  }

  // U8g2 expects the shifted 8-bit I2C address.
  oled.setI2CAddress(OLED_I2C_ADDRESS << 1);

  oled.begin();

  oledReady = true;

  displayStartup();

  Serial.println("OLED initialized successfully.");
}


// =====================================================
// 9. INITIALIZE DFPLAYER
// =====================================================

void initializeDFPlayer() {

  // Hardware UART1.
  // ESP32 RX pin = GPIO18.
  // ESP32 TX pin = GPIO17.

  dfSerial.begin(
    DFPLAYER_BAUD_RATE,
    SERIAL_8N1,
    DFPLAYER_ESP32_RX_PIN,
    DFPLAYER_ESP32_TX_PIN
  );

  Serial.println("Initializing DFPlayer...");

  if (dfPlayer.begin(dfSerial, true, true)) {

    dfPlayerReady = true;

    dfPlayer.volume(DFPLAYER_VOLUME);

    systemStatus = "Ready";

    Serial.println("DFPlayer detected.");

  } else {

    dfPlayerReady = false;

    systemStatus = "DF Error";

    Serial.println("DFPlayer initialization failed.");

  }
}


// =====================================================
// 10. PLAY SELECTED HEART SOUND
// =====================================================

void playSelectedSound() {

  if (!dfPlayerReady) {

    systemStatus = "DF Error";

    return;
  }

  // Restart the selected sound if another sound
  // is already playing.

  dfPlayer.stop();

  // Plays /mp3/0001.mp3, /mp3/0002.mp3, etc.

  dfPlayer.playMp3Folder(
    heartSounds[selectedSound].fileNumber
  );

  soundPlaying = true;

  systemStatus = "Playing";

  Serial.print("Playing: ");

  Serial.println(
    heartSounds[selectedSound].name
  );
}


// =====================================================
// 11. SELECT NEXT HEART SOUND
// =====================================================

void selectNextSound() {

  // Stop the previously selected sound if necessary.

  if (dfPlayerReady && soundPlaying) {

    dfPlayer.stop();

    soundPlaying = false;
  }

  selectedSound++;

  if (selectedSound >= NUMBER_OF_SOUNDS) {

    selectedSound = 0;
  }

  systemStatus = dfPlayerReady ? "Ready" : "DF Error";

  Serial.print("Selected: ");

  Serial.println(
    heartSounds[selectedSound].name
  );
}


// =====================================================
// 12. SETUP
// =====================================================

void setup() {

  // USB debugging.
  Serial.begin(115200);

  // Initialize buttons.
  nextButton.begin(BUTTON_NEXT_PIN);

  playButton.begin(BUTTON_PLAY_PIN);

  // Initialize OLED.
  initializeOLED();

  // Initialize DFPlayer.
  initializeDFPlayer();

  // Show the final startup status.
  if (!dfPlayerReady) {

    if (oledReady) {
      displayDFPlayerError();
    }

  } else {

    systemStatus = "Ready";
  }

  Serial.println();
  Serial.println("CardioSimulator startup complete.");
}


// =====================================================
// 13. MAIN LOOP
// =====================================================

void loop() {

  // Button 1: Next heart sound.

  if (nextButton.wasPressed()) {

    selectNextSound();
  }


  // Button 2: Play selected heart sound.

  if (playButton.wasPressed()) {

    playSelectedSound();
  }


  // Update OLED periodically without long delays.

  if (millis() - lastDisplayUpdate >=
      DISPLAY_REFRESH_MS) {

    lastDisplayUpdate = millis();

    if (oledReady && dfPlayerReady) {

      updateDisplay();

    } else if (oledReady && !dfPlayerReady) {

      displayDFPlayerError();
    }
  }
}
