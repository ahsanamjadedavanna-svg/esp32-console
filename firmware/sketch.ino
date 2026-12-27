#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// ================= CONFIG: PINS =================
const int PIN_TFT_MOSI = 11;
const int PIN_TFT_SCK  = 12;
const int PIN_TFT_MISO = 13;
const int PIN_TFT_CS   = 10;
const int PIN_TFT_DC   = 9;
const int PIN_TFT_RST  = 14;

const int PIN_UP = 4, PIN_DOWN = 5, PIN_LEFT = 6, PIN_RIGHT = 7;
const int PIN_A = 1, PIN_B = 2, PIN_START = 21, PIN_SELECT = 47;
// ================================================

Adafruit_ILI9341 tft(&SPI, PIN_TFT_DC, PIN_TFT_CS, PIN_TFT_RST);

// ---------- Buttons ----------
enum { UP, DOWN, LEFT, RIGHT, BTN_A, BTN_B, START, SELECT, BTN_COUNT };
const int btnPins[BTN_COUNT] = {PIN_UP, PIN_DOWN, PIN_LEFT, PIN_RIGHT,
                                PIN_A, PIN_B, PIN_START, PIN_SELECT};
bool held[BTN_COUNT], pressed[BTN_COUNT], lastRaw[BTN_COUNT];
unsigned long changedAt[BTN_COUNT];

void readButtons() {
  for (int i = 0; i < BTN_COUNT; i++) {
    bool raw = digitalRead(btnPins[i]) == LOW;
    pressed[i] = false;
    if (raw != lastRaw[i]) {
      lastRaw[i] = raw;
      changedAt[i] = millis();
    }
    if (millis() - changedAt[i] > 20 && raw != held[i]) {
      held[i] = raw;
      pressed[i] = raw;
    }
  }
}

// ---------- State ----------
enum Screen { MENU, GAME, GAME_OVER, SOON };
Screen screen = MENU;

const char *menuItems[] = {"Doom", "Games", "Music", "Video"};
const int MENU_COUNT = 4;
int menuIndex = 0;

// ---------- Helpers ----------
void drawCentered(const char *text, int y, int size, uint16_t color) {
  tft.setTextSize(size);
  tft.setTextColor(color);
  tft.setCursor((tft.width() - (int)strlen(text) * 6 * size) / 2, y);
  tft.print(text);
}

// ---------- Menu ----------
void drawMenuItem(int i) {
  int y = 60 + i * 42;
  bool sel = (i == menuIndex);
  tft.fillRect(60, y, 200, 34, sel ? ILI9341_YELLOW : ILI9341_BLACK);
  drawCentered(menuItems[i], y + 9, 2, sel ? ILI9341_BLACK : ILI9341_WHITE);
}

void showMenu() {
  screen = MENU;
  tft.fillScreen(ILI9341_BLACK);
  drawCentered("MAIN MENU", 16, 3, ILI9341_CYAN);
  for (int i = 0; i < MENU_COUNT; i++) drawMenuItem(i);
}

void showSoon() {
  screen = SOON;
  tft.fillScreen(ILI9341_BLACK);
  drawCentered(menuItems[menuIndex], 70, 3, ILI9341_CYAN);
  drawCentered("Coming soon", 120, 2, ILI9341_WHITE);
  drawCentered("SELECT: back", 200, 1, ILI9341_WHITE);
}

// ---------- Dodge game ----------
const int PLAY_TOP = 24;
const int PLAYER_W = 24, PLAYER_H = 16, PLAYER_Y = 214, PLAYER_SPEED = 5;
const int BLOCK_W = 40, BLOCK_H = 20, BLOCK_COUNT = 3, BLOCK_GAP = 90;
const unsigned long FRAME_MS = 30;

int playerX, score;
int blockX[BLOCK_COUNT], blockY[BLOCK_COUNT];
unsigned long lastFrame;

// fillRect that never paints over the score bar
void fillPlay(int x, int y, int w, int h, uint16_t color) {
  if (y < PLAY_TOP) {
    h -= PLAY_TOP - y;
    y = PLAY_TOP;
  }
  if (h > 0) tft.fillRect(x, y, w, h, color);
}

void drawScore() {
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);  // background erases old digits
  tft.setCursor(8, 4);
  tft.print("Score: ");
  tft.print(score);
}

void startGame() {
  screen = GAME;
  score = 0;
  playerX = (320 - PLAYER_W) / 2;
  randomSeed(micros());
  for (int i = 0; i < BLOCK_COUNT; i++) {
    blockX[i] = random(0, 320 - BLOCK_W);
    blockY[i] = -BLOCK_H - i * BLOCK_GAP;
  }
  tft.fillScreen(ILI9341_BLACK);
  tft.drawFastHLine(0, PLAY_TOP - 1, 320, ILI9341_WHITE);
  drawScore();
  tft.fillRect(playerX, PLAYER_Y, PLAYER_W, PLAYER_H, ILI9341_GREEN);
  lastFrame = millis();
}

void gameOver() {
  screen = GAME_OVER;
  tft.fillRect(40, 70, 240, 100, ILI9341_BLACK);
  tft.drawRect(40, 70, 240, 100, ILI9341_RED);
  drawCentered("GAME OVER", 86, 3, ILI9341_RED);
  drawCentered("A: play again", 126, 1, ILI9341_WHITE);
  drawCentered("SELECT: menu", 144, 1, ILI9341_WHITE);
}

void updateGame() {
  if (millis() - lastFrame < FRAME_MS) return;
  lastFrame = millis();

  // Player: erase the strip left behind, draw the new strip
  int oldX = playerX;
  if (held[LEFT])  playerX -= PLAYER_SPEED;
  if (held[RIGHT]) playerX += PLAYER_SPEED;
  playerX = constrain(playerX, 0, 320 - PLAYER_W);
  int dx = playerX - oldX;
  if (dx > 0) {
    tft.fillRect(oldX, PLAYER_Y, dx, PLAYER_H, ILI9341_BLACK);
    tft.fillRect(oldX + PLAYER_W, PLAYER_Y, dx, PLAYER_H, ILI9341_GREEN);
  } else if (dx < 0) {
    tft.fillRect(playerX + PLAYER_W, PLAYER_Y, -dx, PLAYER_H, ILI9341_BLACK);
    tft.fillRect(playerX, PLAYER_Y, -dx, PLAYER_H, ILI9341_GREEN);
  }

  // Blocks: same trick, top strip erased, bottom strip drawn
  int speed = min(3 + score / 10, 8);
  for (int i = 0; i < BLOCK_COUNT; i++) {
    fillPlay(blockX[i], blockY[i], BLOCK_W, speed, ILI9341_BLACK);
    blockY[i] += speed;
    fillPlay(blockX[i], blockY[i] + BLOCK_H - speed, BLOCK_W, speed, ILI9341_RED);

    bool hit = blockX[i] < playerX + PLAYER_W && blockX[i] + BLOCK_W > playerX &&
               blockY[i] < PLAYER_Y + PLAYER_H && blockY[i] + BLOCK_H > PLAYER_Y;
    if (hit) {
      gameOver();
      return;
    }

    if (blockY[i] >= 240) {  // off screen: recycle to the top
      blockY[i] -= BLOCK_COUNT * BLOCK_GAP;
      blockX[i] = random(0, 320 - BLOCK_W);
      score++;
      drawScore();
    }
  }
}

// ---------- Main ----------
void setup() {
  for (int i = 0; i < BTN_COUNT; i++) pinMode(btnPins[i], INPUT_PULLUP);
  SPI.begin(PIN_TFT_SCK, PIN_TFT_MISO, PIN_TFT_MOSI, PIN_TFT_CS);
  tft.begin();
  tft.setRotation(1);  // 320x240 landscape
  showMenu();
}

void loop() {
  readButtons();

  if (screen != MENU && pressed[SELECT]) {
    showMenu();
    return;
  }

  switch (screen) {
    case MENU:
      if (pressed[UP] || pressed[DOWN]) {
        int old = menuIndex;
        menuIndex = (menuIndex + (pressed[DOWN] ? 1 : MENU_COUNT - 1)) % MENU_COUNT;
        drawMenuItem(old);
        drawMenuItem(menuIndex);
      }
      if (pressed[BTN_A]) {
        if (menuIndex == 1) startGame();
        else showSoon();
      }
      break;
    case GAME:
      updateGame();
      break;
    case GAME_OVER:
      if (pressed[BTN_A]) startGame();
      break;
    case SOON:
      break;
  }
}
