#ifndef CONTROLS_H
#define CONTROLS_H

#include <Arduino.h>

// Joystick pins
// Left Joystick (Navigation)
#define LEFT_JOY_X A2    // Left/Right navigation
#define LEFT_JOY_Y A3    // Up/Down scroll
#define LEFT_JOY_BTN 2   // Menu/Select button

// Right Joystick (Game/Action)
#define RIGHT_JOY_X A0   // Game left/right
#define RIGHT_JOY_Y A1   // Game up/down
#define RIGHT_JOY_BTN 4  // Action button

// Control thresholds
#define JOY_THRESHOLD_LOW 300
#define JOY_THRESHOLD_HIGH 700
#define JOY_CENTER_MIN 400
#define JOY_CENTER_MAX 600
#define HOLD_DELAY 250

// Control states
enum ControlAction {
  NO_ACTION,
  SCROLL_UP,
  SCROLL_DOWN,
  NAVIGATE_FORWARD,
  NAVIGATE_BACK,
  MENU_BUTTON,
  GAME_UP,
  GAME_DOWN,
  GAME_LEFT,
  GAME_RIGHT,
  ACTION_BUTTON
};

class Controls {
private:
  // Button states for debouncing
  bool lastLeftBtnState;
  bool lastRightBtnState;
  
  // Hold detection
  unsigned long holdStart;
  bool holding;
  
  // Joystick readings
  int leftX, leftY;
  int rightX, rightY;
  bool leftBtn, rightBtn;

public:
  Controls();
  void begin();
  void update();
  
  // Navigation controls (Left joystick)
  bool scrollUp();
  bool scrollDown();
  bool navigateForward();
  bool navigateBack();
  bool menuButton();
  
  // Game controls (Right joystick)
  bool gameUp();
  bool gameDown();
  bool gameLeft();
  bool gameRight();
  bool actionButton();
  
  // Raw readings (if needed)
  int getLeftX() { return leftX; }
  int getLeftY() { return leftY; }
  int getRightX() { return rightX; }
  int getRightY() { return rightY; }
  
  // Utility functions
  bool isHolding() { return holding; }
  void resetHold();
};

// Implementation
Controls::Controls() {
  lastLeftBtnState = HIGH;
  lastRightBtnState = HIGH;
  holdStart = 0;
  holding = false;
}

void Controls::begin() {
  pinMode(LEFT_JOY_BTN, INPUT_PULLUP);
  pinMode(RIGHT_JOY_BTN, INPUT_PULLUP);
}

void Controls::update() {
  // Read joystick values
  leftX = analogRead(LEFT_JOY_X);
  leftY = analogRead(LEFT_JOY_Y);
  rightX = analogRead(RIGHT_JOY_X);
  rightY = analogRead(RIGHT_JOY_Y);
  
  // Flip Y-axis if needed (adjust based on your joystick orientation)
  leftY = 1023 - leftY;
  rightY = 1023 - rightY;
  
  // Read button states
  leftBtn = digitalRead(LEFT_JOY_BTN) == LOW;
  rightBtn = digitalRead(RIGHT_JOY_BTN) == LOW;
  
  // Reset hold detection
  if (holding && millis() - holdStart > HOLD_DELAY) {
    holding = false;
  }
}

// Navigation Controls (Left Joystick)
bool Controls::scrollUp() {
  if (leftY > JOY_THRESHOLD_HIGH && !holding) {
    holding = true;
    holdStart = millis();
    return true;
  }
  return false;
}

bool Controls::scrollDown() {
  if (leftY < JOY_THRESHOLD_LOW && !holding) {
    holding = true;
    holdStart = millis();
    return true;
  }
  return false;
}

bool Controls::navigateForward() {
  if (leftX < JOY_THRESHOLD_LOW && !holding) {
    holding = true;
    holdStart = millis();
    return true;
  }
  return false;
}

bool Controls::navigateBack() {
  if (leftX > JOY_THRESHOLD_HIGH && !holding) {
    holding = true;
    holdStart = millis();
    return true;
  }
  return false;
}

bool Controls::menuButton() {
  if (leftBtn && lastLeftBtnState == HIGH) {
    lastLeftBtnState = LOW;
    return true;
  }
  if (!leftBtn) {
    lastLeftBtnState = HIGH;
  }
  return false;
}

// Game Controls (Right Joystick)
bool Controls::gameUp() {
  return rightY < JOY_THRESHOLD_LOW;
}

bool Controls::gameDown() {
  return rightY > JOY_THRESHOLD_HIGH;
}

bool Controls::gameLeft() {
  return rightX < JOY_THRESHOLD_LOW;
}

bool Controls::gameRight() {
  return rightX > JOY_THRESHOLD_HIGH;
}

bool Controls::actionButton() {
  if (rightBtn && lastRightBtnState == HIGH) {
    lastRightBtnState = LOW;
    return true;
  }
  if (!rightBtn) {
    lastRightBtnState = HIGH;
  }
  return false;
}

void Controls::resetHold() {
  holding = false;
}

#endif
