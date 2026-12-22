#include <Vector.h>
#include <GyverOLED.h>
#include <Wire.h>
#include <avr/wdt.h> 

GyverOLED<SSD1306_128x64, OLED_NO_BUFFER> oled;


#define SW_PIN 2 

int score = 0;
byte pole[6][16] = {
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0}, 
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

byte lastX[96];
byte lastY[96];
Vector<byte> myVectorX(lastX);
Vector<byte> myVectorY(lastY);

byte dir = 3;
int posX = 3;   
int posY = 2;
int appleX = 12; 
int appleY = 2;
uint32_t moveTimer = 0; 

const int GAME_SPEED = 500; 

void setup() {

  pinMode(SW_PIN, INPUT_PULLUP);

  oled.init();
  Wire.setClock(400000L);
  oled.clear();
  Serial.begin(9600);
  
  randomSeed(analogRead(A2)); 
  
  myVectorX.push_back(posX);
  myVectorY.push_back(posY);

  drawField(); 
}

void loop() {
  int joystickX = analogRead(A0);
  int joystickY = analogRead(A1);

  if (joystickY > 850 && dir != 2)      dir = 0; 
  else if (joystickX < 150 && dir != 3) dir = 1; 
  else if (joystickY < 150 && dir != 0) dir = 2; 
  else if (joystickX > 850 && dir != 1) dir = 3; 

  if (millis() - moveTimer >= GAME_SPEED) {
    moveTimer = millis();
    game();
    header();
  }
}

void header() {
  oled.setCursor(0, 0);
  oled.print("Score: ");
  oled.print(score);
}

void game() {
  int nextX = posX;
  int nextY = posY;

  if (dir == 3) nextX++;
  else if (dir == 2) nextY--;
  else if (dir == 1) nextX--;
  else if (dir == 0) nextY++;

  if (nextX > 15) nextX = 0;
  if (nextX < 0)  nextX = 15;
  if (nextY > 5)  nextY = 0;
  if (nextY < 0)  nextY = 5;

  if (pole[nextY][nextX] == 1) {
    gameOver();
    return;
  }

  if (nextX == appleX && nextY == appleY) {
    score++;
    pole[appleY][appleX] = 0;
    do {
      appleX = random(0, 16);
      appleY = random(0, 6);
    } while (pole[appleY][appleX] != 0); 
    
    pole[appleY][appleX] = 2;
  } else {
    byte tailX = myVectorX.front();
    byte tailY = myVectorY.front();
    pole[tailY][tailX] = 0;
    
    myVectorX.remove(0);
    myVectorY.remove(0);
  }

  posX = nextX;
  posY = nextY;
  myVectorX.push_back(posX);
  myVectorY.push_back(posY);
  pole[posY][posX] = 1;

  drawField();
}

void drawField() {
  oled.clear(); 
  for (byte y = 0; y < 6; y++) {
    for (byte x = 0; x < 16; x++) {
      int screenX = x * 8;
      int screenY = (y + 2) * 8; 

      if (pole[y][x] == 1) {
        oled.rect(screenX, screenY, screenX + 7, screenY + 7, OLED_FILL);
      } 
      else if (pole[y][x] == 2) {
        oled.circle(screenX + 3, screenY + 3, 3, OLED_FILL);
      }
    }
  }
  oled.update();
}


void gameOver() {
  oled.clear();
  oled.setCursor(30, 2);
  oled.print("GAME OVER");
  oled.setCursor(35, 4);
  oled.print("Score: ");
  oled.print(score);
  oled.setCursor(15, 6);
  oled.print("Press to Restart");
  oled.update();

  delay(500); 


  while(true) {
    int x = analogRead(A0);
    int y = analogRead(A1);
    bool click = digitalRead(SW_PIN); 

  
    if (click == LOW || x < 150 || x > 850 || y < 150 || y > 850) {
      
      wdt_enable(WDTO_15MS);
      
      while(1); 
    }
  }
}

