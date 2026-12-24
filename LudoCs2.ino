#include <M5Unified.h>
#include <math.h>

#define COL_BLUE    0x3B5F
#define COL_PURPLE  0x881F
#define COL_PINK    0xE19B
#define COL_RED     0xE884
#define COL_GOLD    0xFEA0
#define COL_GREEN   0x2E8B
#define COL_BG      0x10A2
#define COL_CARD    0x2124
#define COL_SAND    0xCE59
#define COL_SAND_DK 0x9C92

enum WeaponType { W_PISTOL, W_SMG, W_RIFLE, W_AWP, W_KNIFE, W_GLOVES };

struct CaseInfo {
  const char* name;
  int price;
  uint16_t accentColor;
};

const CaseInfo casesList[25] = {
  {"Snakebite Case", 40, COL_GREEN},
  {"Recoil Case", 55, COL_RED},
  {"Revolution Case", 70, COL_PINK},
  {"Fracture Case", 85, COL_BLUE},
  {"Clutch Case", 110, COL_PURPLE},
  {"Prisma 2 Case", 135, COL_PINK},
  {"CS20 Case", 160, COL_GOLD},
  {"Danger Zone Case", 190, COL_RED},
  {"Horizon Case", 230, COL_BLUE},
  {"Spectrum 2 Case", 280, COL_PURPLE},
  {"Gamma 2 Case", 340, COL_GREEN},
  {"Chroma 3 Case", 410, COL_PINK},
  {"Wildfire Case", 490, COL_RED},
  {"Shadow Case", 580, COL_PURPLE},
  {"Falchion Case", 690, COL_GOLD},
  {"Chroma 2 Case", 820, COL_BLUE},
  {"Breakout Case", 980, COL_RED},
  {"Huntsman Case", 1200, COL_GOLD},
  {"Phoenix Case", 1500, COL_RED},
  {"Winter Offensive", 1900, COL_BLUE},
  {"eSports 2013", 2500, COL_GREEN},
  {"CS:GO Weapon 3", 3300, COL_PINK},
  {"CS:GO Weapon 2", 4500, COL_PURPLE},
  {"Bravo Case", 6800, COL_RED},
  {"CS:GO Weapon 1", 11500, COL_GOLD}
};

struct SkinTemplate {
  const char* name;
  WeaponType type;
  uint16_t mainCol;
  uint16_t trimCol;
  int rarity;
  float priceMult;
};

const SkinTemplate skinTemplates[] = {
  {"P250 | Sand Dune", W_PISTOL, 0xCE59, 0x738E, 0, 0.25},
  {"Glock | Off World", W_PISTOL, 0x39E7, 0x3B5F, 0, 0.30},
  {"MP9 | Hydra", W_SMG, 0x2E8B, 0x10A2, 0, 0.35},
  {"MAC-10 | Neon", W_SMG, 0xE19B, 0x07FF, 1, 0.85},
  {"USP-S | Cortex", W_PISTOL, 0xE19B, 0xFFFF, 1, 1.10},
  {"M4A1-S | Printstream", W_RIFLE, 0xFFFF, 0x10A2, 2, 2.80},
  {"AK-47 | Asiimov", W_RIFLE, 0xFFFF, 0xFD20, 2, 3.40},
  {"AWP | Hyper Beast", W_AWP, 0x07FF, 0xE884, 3, 8.50},
  {"AK-47 | Fire Serpent", W_RIFLE, 0x2E8B, 0xFEA0, 3, 12.00},
  {"Karambit | Fade", W_KNIFE, 0xE19B, 0xFEA0, 4, 35.00},
  {"Sport Gloves | Vice", W_GLOVES, 0xE19B, 0x07FF, 4, 42.00}
};
const int tplCount = sizeof(skinTemplates) / sizeof(skinTemplates[0]);

struct OwnedItem {
  int tplIdx;
  int value;
};

OwnedItem inventory[40];
int invCount = 0;
int invCursor = 0;
long balance = 1000;
int selectedCase = 0;
int equippedTpl = -1;

enum ScreenState { SCR_HOME, SCR_CASES, SCR_SPIN, SCR_INV, SCR_INSPECT, SCR_DUST2 };
ScreenState currentScreen = SCR_HOME;

M5Canvas canvas(&M5.Lcd);
void drawWeaponArt(M5Canvas &c, WeaponType type, uint16_t col1, uint16_t col2, int cx, int cy, float scale, float tiltX, float tiltY) {
  int ox = cx + (int)(tiltX * 16);
  int oy = cy + (int)(tiltY * 12);
  int s = (int)(scale * 10);

  if (type == W_PISTOL) {
    c.fillRoundRect(ox - 2*s, oy - s, 4*s, s, 2, col1);
    c.fillRect(ox - 2*s, oy, s, 2*s, col2);
    c.drawRect(ox - s, oy, s, s, col2);
  } else if (type == W_SMG) {
    c.fillRoundRect(ox - 3*s, oy - s, 5*s, s + 2, 2, col1);
    c.fillRect(ox - s, oy + 2, s, 2*s, col2);
    c.fillRect(ox + 2*s, oy - s + 2, s, 4, col2);
  } else if (type == W_RIFLE) {
    c.fillRect(ox - 5*s, oy - s/2, 2*s, s + 2, col2);
    c.fillRoundRect(ox - 3*s, oy - s, 5*s, s + 2, 2, col1);
    c.fillRect(ox + 2*s, oy - s/2, 3*s, 4, col2);
    c.fillRect(ox, oy + 2, s, 2*s, col2);
  } else if (type == W_AWP) {
    c.fillRect(ox - 6*s, oy - s/2, 2*s, s + 3, col1);
    c.fillRoundRect(ox - 4*s, oy - s, 5*s, s + 2, 2, col1);
    c.fillRect(ox + s, oy - s/2, 5*s, 3, col2);
    c.fillRect(ox - 2*s, oy - 2*s, 3*s, s - 2, col2);
  } else if (type == W_KNIFE) {
    c.fillRoundRect(ox - 3*s, oy, 2*s, s, 2, col2);
    c.fillTriangle(ox - s, oy, ox + 3*s, oy - s, ox + s, oy + s, col1);
    c.drawCircle(ox - 3*s, oy + s/2, 3, col2);
  } else if (type == W_GLOVES) {
    c.fillRoundRect(ox - 3*s, oy - s, 2*s, 2*s + 4, 4, col1);
    c.fillRoundRect(ox + s, oy - s, 2*s, 2*s + 4, 4, col1);
    c.fillRect(ox - 3*s, oy, 2*s, 4, col2);
    c.fillRect(ox + s, oy, 2*s, 4, col2);
  }
}

uint16_t getRarityColor(int r) {
  if (r == 4) return COL_GOLD;
  if (r == 3) return COL_RED;
  if (r == 2) return COL_PINK;
  if (r == 1) return COL_PURPLE;
  return COL_BLUE;
}

int rollSkinIndex() {
  int r = random(0, 10000);
  int targetRarity = 0;
  if (r < 26) targetRarity = 4;
  else if (r < 90) targetRarity = 3;
  else if (r < 410) targetRarity = 2;
  else if (r < 2008) targetRarity = 1;

  int matches[15];
  int cnt = 0;
  for (int i = 0; i < tplCount; i++) {
    if (skinTemplates[i].rarity == targetRarity) matches[cnt++] = i;
  }
  return matches[random(0, cnt)];
}

const int TAPE_LEN = 42;
const int WIN_IDX = 36;
int tape[TAPE_LEN];
float scrollPos = 0, spinSpeed = 0;
bool isSpinning = false, spinDone = false;

void startCaseSpin() {
  if (balance < casesList[selectedCase].price) {
    M5.Speaker.tone(200, 200);
    return;
  }
  balance -= casesList[selectedCase].price;
  for (int i = 0; i < TAPE_LEN; i++) tape[i] = rollSkinIndex();
  scrollPos = 0;
  float targetPx = (WIN_IDX * 74) - (canvas.width() / 2) + random(12, 58);
  spinSpeed = targetPx * (1.0 - 0.985);
  isSpinning = true;
  spinDone = false;
  currentScreen = SCR_SPIN;
  M5.Speaker.tone(650, 40);
}

void addWonItemToInventory(int tplIdx) {
  int val = (int)(casesList[selectedCase].price * skinTemplates[tplIdx].priceMult);
  if (val < 5) val = 5;
  if (invCount < 40) {
    inventory[invCount].tplIdx = tplIdx;
    inventory[invCount].value = val;
    invCount++;
  } else {
    balance += val;
  }
  equippedTpl = tplIdx;
}

void sellCurrentItem() {
  if (invCount <= 0) return;
  balance += inventory[invCursor].value;
  M5.Speaker.tone(900, 80);
  for (int i = invCursor; i < invCount - 1; i++) {
    inventory[i] = inventory[i + 1];
  }
  invCount--;
  if (invCursor >= invCount && invCursor > 0) invCursor--;
  if (invCount == 0) equippedTpl = -1;
}

const uint8_t dustMap[16][16] = {
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,2,0,0,2,0,0,0,0,0,1},
  {1,0,3,3,0,0,2,0,0,2,0,0,3,0,0,1},
  {1,0,3,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,2,2,0,0,2,2,0,0,0,0,1},
  {1,0,0,0,0,2,0,0,0,0,2,0,3,3,0,1},
  {1,2,2,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,3,0,0,0,0,0,2,2,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,2,2,0,0,2,0,0,0,0,2,0,0,0,0,1},
  {1,0,0,0,0,2,2,0,0,2,2,0,0,3,0,1},
  {1,0,3,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,2,0,0,0,0,2,0,0,0,0,1},
  {1,0,0,3,0,2,0,0,0,0,2,0,3,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

float posX = 7.5, posY = 13.5;
float dirX = 0.0, dirY = -1.0;
float planeX = 0.66, planeY = 0.0;
int shootFlash = 0;
int inspectAnim = 0;

void drawDustBackdrop(M5Canvas &c, int w, int h) {
  c.fillRect(0, 0, w, h / 2 + 10, 0x5D9F);
  c.fillRect(0, h / 2 + 10, w, h / 2, COL_SAND);
  c.fillRect(10, 25, 55, h / 2 - 10, COL_SAND_DK);
  c.fillRect(w - 65, 20, 60, h / 2 - 5, COL_SAND_DK);
  c.fillRect(22, 42, 24, h / 2 - 27, 0x39E7);
  c.fillCircle(w - 35, 18, 8, 0xFFE0);
}

void drawHomeScreen() {
  int w = canvas.width();
  int h = canvas.height();
  drawDustBackdrop(canvas, w, h);

  float t = millis() / 400.0;
  int breath = (int)(sin(t) * 2.5);
  int sway = (int)(cos(t * 0.7) * 2.0);
  int ax = w / 2 + sway;
  int ay = h / 2 + 8 + breath;

  canvas.fillRoundRect(ax - 14, ay - 8, 28, 38, 6, 0x1947);
  canvas.fillRect(ax - 10, ay - 4, 20, 22, 0x2A69);
  canvas.fillCircle(ax, ay - 20, 10, 0x3A26);
  canvas.fillRoundRect(ax - 7, ay - 22, 14, 5, 2, 0x07FF);
  drawWeaponArt(canvas, W_RIFLE, 0x8A22, 0x2104, ax + 2, ay + 6, 0.85, 0, 0);

  canvas.fillRect(0, 0, w, 18, 0x10A2);
  canvas.setTextColor(0xFD20);
  canvas.setTextSize(1);
  canvas.setCursor(6, 5);
  canvas.print("CS2 // LUDO EDITION");
  canvas.setTextColor(COL_GREEN);
  canvas.setCursor(w - 62, 5);
  canvas.printf("$%ld", balance);

  canvas.fillRect(0, h - 16, w, 16, 0x10A2);
  canvas.setTextColor(WHITE);
  canvas.setCursor(6, h - 12);
  canvas.print("[A] CASES   [B] INV   [HOLD B] DUST 2");
  canvas.pushSprite(0, 0);
}
void drawCasesScreen() {
  int w = canvas.width();
  int h = canvas.height();
  canvas.fillSprite(COL_BG);

  canvas.setTextColor(WHITE);
  canvas.setCursor(6, 6);
  canvas.printf("CASE %d/25", selectedCase + 1);
  canvas.setTextColor(COL_GREEN);
  canvas.setCursor(w - 62, 6);
  canvas.printf("$%ld", balance);

  int cw = 150, ch = 74;
  int cx = (w - cw) / 2, cy = 24;
  uint16_t acc = casesList[selectedCase].accentColor;
  canvas.fillRoundRect(cx, cy, cw, ch, 6, COL_CARD);
  canvas.drawRoundRect(cx, cy, cw, ch, 6, acc);
  canvas.fillRect(cx + 55, cy + 12, 40, 26, acc);
  canvas.drawRect(cx + 55, cy + 12, 40, 26, WHITE);
  canvas.fillRect(cx + 71, cy + 20, 8, 8, YELLOW);

  canvas.setTextColor(WHITE);
  canvas.setCursor(cx + 12, cy + 45);
  canvas.print(casesList[selectedCase].name);
  canvas.setTextColor(YELLOW);
  canvas.setCursor(cx + 12, cy + 58);
  canvas.printf("PRICE: $%d", casesList[selectedCase].price);

  canvas.setTextColor(LIGHTGREY);
  canvas.setCursor(6, h - 12);
  canvas.print("[A/SHAKE] OPEN  [B] NEXT  [HOLD B] HOME");
  canvas.pushSprite(0, 0);
}

void drawSpinScreen() {
  int w = canvas.width();
  int h = canvas.height();
  canvas.fillSprite(COL_BG);

  int cardW = 70, gap = 4, step = cardW + gap;
  int cardH = 72, startY = 26;

  for (int i = 0; i < TAPE_LEN; i++) {
    int x = (i * step) - (int)scrollPos;
    if (x + cardW < 0 || x > w) continue;

    int idx = tape[i];
    uint16_t rCol = getRarityColor(skinTemplates[idx].rarity);
    canvas.fillRoundRect(x, startY, cardW, cardH, 4, COL_CARD);
    canvas.fillRect(x, startY + cardH - 6, cardW, 6, rCol);

    drawWeaponArt(canvas, skinTemplates[idx].type, skinTemplates[idx].mainCol, skinTemplates[idx].trimCol, x + 35, startY + 26, 0.55, 0, 0);

    canvas.setTextColor(WHITE);
    canvas.setCursor(x + 4, startY + 50);
    String nm = String(skinTemplates[idx].name);
    int bar = nm.indexOf('|');
    canvas.print(bar != -1 ? nm.substring(0, bar) : nm);
  }

  canvas.drawFastVLine(w / 2, startY - 6, cardH + 12, YELLOW);
  canvas.drawFastVLine((w / 2) + 1, startY - 6, cardH + 12, YELLOW);

  canvas.setCursor(6, 6);
  if (isSpinning) {
    canvas.setTextColor(LIGHTGREY);
    canvas.print("ROLLING...");
  } else {
    int winTpl = tape[WIN_IDX];
    canvas.setTextColor(getRarityColor(skinTemplates[winTpl].rarity));
    canvas.print("WON: ");
    canvas.print(skinTemplates[winTpl].name);
    canvas.setTextColor(WHITE);
    canvas.setCursor(6, h - 12);
    canvas.print("[A] AGAIN   [B] BACK TO CASES");
  }
  canvas.pushSprite(0, 0);
}

void drawInventoryScreen() {
  int w = canvas.width();
  int h = canvas.height();
  canvas.fillSprite(COL_BG);

  canvas.setTextColor(WHITE);
  canvas.setCursor(6, 6);
  canvas.printf("INVENTORY (%d/40)", invCount);
  canvas.setTextColor(COL_GREEN);
  canvas.setCursor(w - 62, 6);
  canvas.printf("$%ld", balance);

  if (invCount == 0) {
    canvas.setTextColor(LIGHTGREY);
    canvas.setCursor(45, h / 2 - 4);
    canvas.print("EMPTY - OPEN SOME CASES!");
  } else {
    int tpl = inventory[invCursor].tplIdx;
    uint16_t rCol = getRarityColor(skinTemplates[tpl].rarity);
    canvas.fillRoundRect(20, 22, w - 40, 76, 6, COL_CARD);
    canvas.drawRoundRect(20, 22, w - 40, 76, 6, rCol);

    drawWeaponArt(canvas, skinTemplates[tpl].type, skinTemplates[tpl].mainCol, skinTemplates[tpl].trimCol, w / 2, 48, 0.9, 0, 0);

    canvas.setTextColor(rCol);
    canvas.setCursor(28, 72);
    canvas.print(skinTemplates[tpl].name);
    canvas.setTextColor(COL_GREEN);
    canvas.setCursor(28, 84);
    canvas.printf("SELL: +$%d  (%d/%d)", inventory[invCursor].value, invCursor + 1, invCount);
  }

  canvas.setTextColor(LIGHTGREY);
  canvas.setCursor(6, h - 12);
  canvas.print("[A] INSPECT  [B] NEXT  [HOLD B] SELL");
  canvas.pushSprite(0, 0);
}

void drawInspectScreen() {
  int w = canvas.width();
  int h = canvas.height();
  canvas.fillSprite(0x0841);

  float ax, ay, az;
  M5.Imu.getAccel(&ax, &ay, &az);

  int tpl = inventory[invCursor].tplIdx;
  uint16_t rCol = getRarityColor(skinTemplates[tpl].rarity);

  canvas.drawRect(10, 18, w - 20, h - 34, 0x2124);
  drawWeaponArt(canvas, skinTemplates[tpl].type, skinTemplates[tpl].mainCol, skinTemplates[tpl].trimCol, w / 2, h / 2, 1.45, ay, ax);

  canvas.setTextColor(rCol);
  canvas.setCursor(8, 5);
  canvas.print(skinTemplates[tpl].name);

  canvas.setTextColor(LIGHTGREY);
  canvas.setCursor(6, h - 12);
  canvas.print("TILT STICK TO ROTATE | [A] EQUIP & BACK");
  canvas.pushSprite(0, 0);
}

void updateAndDrawDust2() {
  int w = canvas.width();
  int h = canvas.height();

  float ax, ay, az;
  M5.Imu.getAccel(&ax, &ay, &az);
  float rotSpeed = -ay * 0.08;
  if (fabs(rotSpeed) > 0.01) {
    float oldDirX = dirX;
    dirX = dirX * cos(rotSpeed) - dirY * sin(rotSpeed);
    dirY = oldDirX * sin(rotSpeed) + dirY * cos(rotSpeed);
    float oldPlaneX = planeX;
    planeX = planeX * cos(rotSpeed) - planeY * sin(rotSpeed);
    planeY = oldPlaneX * sin(rotSpeed) + planeY * cos(rotSpeed);
  }

  if (M5.BtnB.isPressed()) {
    float moveSpeed = 0.09;
    if (dustMap[(int)(posX + dirX * moveSpeed)][(int)posY] == 0) posX += dirX * moveSpeed;
    if (dustMap[(int)posX][(int)(posY + dirY * moveSpeed)] == 0) posY += dirY * moveSpeed;
  }

  canvas.fillRect(0, 0, w, h / 2, 0x5D9F);
  canvas.fillRect(0, h / 2, w, h / 2, COL_SAND);

  for (int x = 0; x < w; x += 2) {
    float cameraX = 2 * x / (float)w - 1;
    float rayDirX = dirX + planeX * cameraX;
    float rayDirY = dirY + planeY * cameraX;

    int mapX = (int)posX;
    int mapY = (int)posY;
    float deltaDistX = (rayDirX == 0) ? 1e30 : fabs(1 / rayDirX);
    float deltaDistY = (rayDirY == 0) ? 1e30 : fabs(1 / rayDirY);
    float sideDistX, sideDistY;
    int stepX, stepY, hit = 0, side = 0;

    if (rayDirX < 0) { stepX = -1; sideDistX = (posX - mapX) * deltaDistX; }
    else { stepX = 1; sideDistX = (mapX + 1.0 - posX) * deltaDistX; }
    if (rayDirY < 0) { stepY = -1; sideDistY = (posY - mapY) * deltaDistY; }
    else { stepY = 1; sideDistY = (mapY + 1.0 - posY) * deltaDistY; }

    while (hit == 0) {
      if (sideDistX < sideDistY) { sideDistX += deltaDistX; mapX += stepX; side = 0; }
      else { sideDistY += deltaDistY; mapY += stepY; side = 1; }
      if (dustMap[mapX][mapY] > 0) hit = 1;
    }

    float perpWallDist = (side == 0) ? (sideDistX - deltaDistX) : (sideDistY - deltaDistY);
    int lineHeight = (int)(h / perpWallDist);
    int drawStart = -lineHeight / 2 + h / 2;
    if (drawStart < 0) drawStart = 0;
    int drawEnd = lineHeight / 2 + h / 2;
    if (drawEnd >= h) drawEnd = h - 1;

    int wallType = dustMap[mapX][mapY];
    uint16_t wallCol = (wallType == 2) ? 0x738E : ((wallType == 3) ? 0x8A22 : COL_SAND);
    if (side == 1) wallCol = (wallType == 2) ? 0x4A49 : COL_SAND_DK;

    canvas.fillRect(x, drawStart, 2, drawEnd - drawStart, wallCol);
  }

  canvas.drawFastHLine(w / 2 - 4, h / 2, 9, GREEN);
  canvas.drawFastVLine(w / 2, h / 2 - 4, 9, GREEN);

  float tiltAnim = (inspectAnim > 0) ? sin(inspectAnim * 0.4) * 0.8 : 0;
  if (inspectAnim > 0) inspectAnim--;

  if (equippedTpl >= 0) {
    drawWeaponArt(canvas, skinTemplates[equippedTpl].type, skinTemplates[equippedTpl].mainCol, skinTemplates[equippedTpl].trimCol, w - 55, h - 25, 1.3, tiltAnim, -fabs(tiltAnim) * 0.5);
  } else {
    drawWeaponArt(canvas, W_KNIFE, LIGHTGREY, DARKGREY, w - 50, h - 22, 1.2, tiltAnim, 0);
  }

  if (shootFlash > 0) {
    canvas.fillCircle(w - 75, h - 35, 14, YELLOW);
    canvas.fillCircle(w - 75, h - 35, 7, WHITE);
    shootFlash--;
  }

  canvas.setTextColor(WHITE);
  canvas.setCursor(4, 4);
  canvas.print("DE_DUST2 | [A] FIRE  [HOLD B] WALK  [SHAKE] INSPECT");
  canvas.pushSprite(0, 0);
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setRotation(1);
  canvas.createSprite(M5.Display.width(), M5.Display.height());
  randomSeed(analogRead(0) + millis());
  drawHomeScreen();
}

void loop() {
  M5.update();

  float ax, ay, az;
  M5.Imu.getAccel(&ax, &ay, &az);
  float accelMag = sqrt(ax * ax + ay * ay + az * az);

  if (currentScreen == SCR_HOME) {
    drawHomeScreen();
    if (M5.BtnA.wasPressed()) { currentScreen = SCR_CASES; M5.Speaker.tone(700, 30); }
    else if (M5.BtnB.wasClicked()) { currentScreen = SCR_INV; M5.Speaker.tone(700, 30); }
    else if (M5.BtnB.pressedFor(700)) { currentScreen = SCR_DUST2; M5.Speaker.tone(900, 60); }
  }
  else if (currentScreen == SCR_CASES) {
    drawCasesScreen();
    if (M5.BtnA.wasPressed() || accelMag > 2.3) startCaseSpin();
    else if (M5.BtnB.wasClicked()) {
      selectedCase = (selectedCase + 1) % 25;
      M5.Speaker.tone(550, 20);
    }
    else if (M5.BtnB.pressedFor(700)) { currentScreen = SCR_HOME; }
  }
  else if (currentScreen == SCR_SPIN) {
    if (isSpinning) {
      int prevCard = (int)(scrollPos + (canvas.width() / 2)) / 74;
      scrollPos += spinSpeed;
      spinSpeed *= 0.985;
      int currCard = (int)(scrollPos + (canvas.width() / 2)) / 74;
      if (currCard != prevCard) M5.Speaker.tone(1200, 12);

      if (spinSpeed < 0.15) {
        isSpinning = false;
        spinDone = true;
        int winTpl = tape[WIN_IDX];
        addWonItemToInventory(winTpl);
        if (skinTemplates[winTpl].rarity >= 3) {
          M5.Speaker.tone(880, 120); delay(130); M5.Speaker.tone(1174, 250);
        } else {
          M5.Speaker.tone(523, 120);
        }
      }
    } else {
      if (M5.BtnA.wasPressed() || accelMag > 2.3) startCaseSpin();
      else if (M5.BtnB.wasPressed()) currentScreen = SCR_CASES;
    }
    drawSpinScreen();
  }
  else if (currentScreen == SCR_INV) {
    drawInventoryScreen();
    if (M5.BtnA.wasPressed() && invCount > 0) {
      currentScreen = SCR_INSPECT;
      M5.Speaker.tone(800, 30);
    } else if (M5.BtnB.wasClicked()) {
      if (invCount > 0) invCursor = (invCursor + 1) % invCount;
      else currentScreen = SCR_HOME;
    } else if (M5.BtnB.pressedFor(700)) {
if (invCount > 0) sellCurrentItem();
else currentScreen = SCR_HOME;
}
if (invCount == 0 && M5.BtnA.wasPressed()) currentScreen = SCR_HOME;
}
else if (currentScreen == SCR_INSPECT) {
drawInspectScreen();
if (M5.BtnA.wasPressed() || M5.BtnB.wasPressed()) {
equippedTpl = inventory[invCursor].tplIdx;
currentScreen = SCR_INV;
M5.Speaker.tone(750, 40);
}
}
else if (currentScreen == SCR_DUST2) {
updateAndDrawDust2();
if (M5.BtnA.wasPressed()) {
shootFlash = 3;
M5.Speaker.tone(180, 35);
}
if (accelMag > 2.2) {
inspectAnim = 25;
}
if (M5.BtnA.isPressed() && M5.BtnB.isPressed()) {
currentScreen = SCR_HOME;
delay(300);
}
}
delay(16);
}
