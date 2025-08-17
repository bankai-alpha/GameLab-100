#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "Controls.h"  // Include our controls header

// Use page buffer mode to save SRAM
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// Controls instance
Controls controls;

// Navigation states
enum PageState {
  MAIN_MENU,
  GAMES_PAGE,
  SETTINGS_PAGE,
  ABOUT_PAGE,
  HELP_PAGE
};

PageState currentPage = MAIN_MENU;
const int totalItems = 3;
int currentItem = 0; // selected menu index

// Menu items in PROGMEM to save SRAM
const char menu0[] PROGMEM = "Games";
const char menu1[] PROGMEM = "Settings";
const char menu2[] PROGMEM = "About";
const char menu3[] PROGMEM = "Help";
const char* const menuItems[] PROGMEM = {menu0, menu1, menu2, menu3};

// Game selection variables
int selectedGame = 0;
const int totalGames = 2;
const char game0[] PROGMEM = "Snake";
const char game1[] PROGMEM = "Pong";
const char* const gameItems[] PROGMEM = {game0, game1};

void setup() {
  Serial.begin(9600);
  u8g2.begin();
  controls.begin();
  drawCurrentPage();
}

void loop() {
  controls.update();
  
  // Handle navigation based on current page
  if (currentPage == MAIN_MENU) {
    handleMainMenu();
  } else {
    handleSubPage();
  }
  
  delay(50);
}

void handleMainMenu() {
  // Left joystick: Up/Down for scrolling
  if (controls.scrollUp()) {
    currentItem--;
    if (currentItem < 0) currentItem = totalItems - 1;
    drawCurrentPage();
    Serial.print("Menu item: ");
    Serial.println(currentItem);
  } else if (controls.scrollDown()) {
    currentItem++;
    if (currentItem >= totalItems) currentItem = 0;
    drawCurrentPage();
    Serial.print("Menu item: ");
    Serial.println(currentItem);
  }
  
  // Left joystick: Right to navigate forward (select item)
  if (controls.navigateForward()) {
    selectMenuItem(currentItem);
  }
  
  // Left joystick: Middle button for menu action
  if (controls.menuButton()) {
    selectMenuItem(currentItem);
  }
}

void handleSubPage() {
  // Left joystick: Left to go back
  if (controls.navigateBack()) {
    currentPage = MAIN_MENU;
    drawCurrentPage();
    Serial.println("Back to main menu");
    return;
  }
  
  // Left joystick: Menu button to go back
  if (controls.menuButton()) {
    currentPage = MAIN_MENU;
    drawCurrentPage();
    Serial.println("Back to main menu");
    return;
  }
  
  // Page-specific controls using right joystick
  if (currentPage == GAMES_PAGE) {
    handleGamesPageControls();
  } else if (currentPage == SETTINGS_PAGE) {
    handleSettingsPageControls();
  }
}

void selectMenuItem(int item) {
  switch(item) {
    case 0:
      currentPage = GAMES_PAGE;
      selectedGame = 0; // Reset game selection
      break;
    case 1:
      currentPage = SETTINGS_PAGE;
      break;
    case 2:
      currentPage = ABOUT_PAGE;
      break;
  }
  drawCurrentPage();
  
  Serial.print("Navigated to: ");
  char buf[20];
  strcpy_P(buf, (char*)pgm_read_word(&(menuItems[item])));
  Serial.println(buf);
}

void drawCurrentPage() {
  switch(currentPage) {
    case MAIN_MENU:
      drawMenu();
      break;
    case GAMES_PAGE:
      drawGamesPage();
      break;
    case SETTINGS_PAGE:
      drawSettingsPage();
      break;
    case ABOUT_PAGE:
      drawAboutPage();
      break;
  }
}

// Draw vertical menu
void drawMenu() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tr);
    // Title
    u8g2.setCursor(0, 12);
    u8g2.print("Retro Games");
    
    // Instructions
    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.setCursor(0, 24);
//    u8g2.print("Up/Down: Scroll, Right/Btn: Select");
    
    // Menu items
    u8g2.setFont(u8g2_font_6x10_tr);
    for (int i = 0; i < totalItems; i++) {
      u8g2.setCursor(10, 36 + i * 12);
      char buf[20];
      strcpy_P(buf, (char*)pgm_read_word(&(menuItems[i])));
      if (i == currentItem) {
        u8g2.print("> ");
        u8g2.print(buf);
      } else {
        u8g2.print("  ");
        u8g2.print(buf);
      }
    }
  } while (u8g2.nextPage());
}

void drawGamesPage() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tr);
    // Title
    u8g2.setCursor(0, 12);
    u8g2.print("Games");
    
    
    // Game list
    u8g2.setFont(u8g2_font_6x10_tr);
    for (int i = 0; i < totalGames; i++) {
      u8g2.setCursor(10, 36 + i * 12);
      char buf[20];
      strcpy_P(buf, (char*)pgm_read_word(&(gameItems[i])));
      if (i == selectedGame) {
        u8g2.print(">> ");
        u8g2.print(buf);
      } else {
        u8g2.print("   ");
        u8g2.print(buf);
      }
    }
    
  } while (u8g2.nextPage());
}

void drawSettingsPage() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tr);
    // Title
    u8g2.setCursor(0, 12);
    u8g2.print("Settings");
    
    // Content
    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.setCursor(10, 36);
    u8g2.print("Display: ON");
    u8g2.setCursor(10, 48);
    u8g2.print("Sound: OFF");
    u8g2.setCursor(10, 60);
    u8g2.print("Difficulty: Normal");
    
  } while (u8g2.nextPage());
}

void drawAboutPage() {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tr);
    // Title
    u8g2.setCursor(0, 12);
    u8g2.print("About");
    
    // Content
    u8g2.setCursor(0, 30);
    u8g2.print("Retro Game Console");
    u8g2.setCursor(0, 42);
    u8g2.print("Version: 1.0");
    u8g2.setCursor(0, 54);
    u8g2.print("Dual Joystick Control");
    
  } while (u8g2.nextPage());
}

// Handle controls specific to Games page
void handleGamesPageControls() {
  // Right joystick: Up/Down for game selection
  if (controls.scrollUp()) {
    selectedGame--;
    if (selectedGame < 0) selectedGame = totalGames - 1;
    drawCurrentPage();
    Serial.print("Selected game: ");
    char buf[20];
    strcpy_P(buf, (char*)pgm_read_word(&(gameItems[selectedGame])));
    Serial.println(buf);
    delay(200); // Simple debounce
  } else if (controls.scrollDown()) {
    selectedGame++;
    if (selectedGame >= totalGames) selectedGame = 0;
    drawCurrentPage();
    Serial.print("Selected game: ");
    char buf[20];
    strcpy_P(buf, (char*)pgm_read_word(&(gameItems[selectedGame])));
    Serial.println(buf);
    delay(200); // Simple debounce
  }
  
  // Right joystick: Action button to start game
  if (controls.navigateForward()) {
    startGame(selectedGame);
  }
}

// Handle controls specific to Settings page
void handleSettingsPageControls() {
  // Right joystick controls for settings navigation
  if (controls.gameUp()) {
    Serial.println("Settings: Move up");
    delay(200);
  } else if (controls.gameDown()) {
    Serial.println("Settings: Move down");
    delay(200);
  } else if (controls.gameLeft()) {
    Serial.println("Settings: Decrease value");
    delay(200);
  } else if (controls.gameRight()) {
    Serial.println("Settings: Increase value");
    delay(200);
  }
  
  // Action button to toggle/confirm settings
  if (controls.actionButton()) {
    Serial.println("Settings: Toggle/Confirm");
    delay(200);
  }
}

void startGame(int gameIndex) {
  Serial.print("Starting game: ");
  char buf[20];
  strcpy_P(buf, (char*)pgm_read_word(&(gameItems[gameIndex])));
  Serial.println(buf);
  
  // Here you would implement the actual game logic
  // For now, just show a message
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.setCursor(0, 20);
    u8g2.print("Starting...");
    u8g2.setCursor(0, 35);
    u8g2.print(buf);
    u8g2.setFont(u8g2_font_5x7_tr);
    u8g2.setCursor(0, 55);
    u8g2.print("Press any button to return");
  } while (u8g2.nextPage());
  
  // Wait for any button press
  while (!controls.menuButton() && !controls.actionButton()) {
    controls.update();
    delay(50);
  }
  
  // Return to games page
  drawCurrentPage();
}
