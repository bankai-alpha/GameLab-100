#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Button pins
#define BUTTON_LEFT   9
#define BUTTON_RIGHT  6

int leftCount = 0;
int rightCount = 0;

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);

  showCounts();
}

void loop() {
  bool leftState = digitalRead(BUTTON_LEFT);
  bool rightState = digitalRead(BUTTON_RIGHT);

  // Continuous increase while holding left button
  if (leftState == LOW) {
    leftCount++;
    Serial.print("Left Count: ");
    Serial.println(leftCount);
    showCounts();
    delay(200); // adjust speed of increment while holding
  }

  // Continuous increase while holding right button
  if (rightState == LOW) {
    rightCount++;
    Serial.print("Right Count: ");
    Serial.println(rightCount);
    showCounts();
    delay(200); // adjust speed of increment while holding
  }
}

void showCounts() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Left: ");
  display.println(leftCount);
  display.setCursor(0, 30);
  display.print("Right: ");
  display.println(rightCount);
  display.display();
}
