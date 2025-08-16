#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Button pins
#define BUTTON_LEFT   9
#define BUTTON_RIGHT  6

unsigned long lastPressTime = 0;   // Last time a button was pressed
const unsigned long idleTime = 500; // ms to wait before returning to default
bool showingDefault = true;

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);

  showDefaultMessage();
}

void loop() {
  bool leftPressed = digitalRead(BUTTON_LEFT) == LOW;
  bool rightPressed = digitalRead(BUTTON_RIGHT) == LOW;

  if (leftPressed) {
    showButton("Left Button");
    lastPressTime = millis();
    showingDefault = false;
  }
  else if (rightPressed) {
    showButton("Right Button");
    lastPressTime = millis();
    showingDefault = false;
  }
  else {
    // If no button is pressed and enough time passed, go back to default
    if (!showingDefault && millis() - lastPressTime > idleTime) {
      showDefaultMessage();
      showingDefault = true;
    }
  }
}

void showButton(const char *btnName) {
  Serial.println(btnName);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(btnName);
  display.display();
}

void showDefaultMessage() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Press Left or Right");
  display.display();
}
