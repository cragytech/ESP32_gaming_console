/*
Thsi project is about to make a menue for my (0.96-inch)OLED DISPLAY.
And insert any game or information in eact menue item.
This is same as the gaming console we use to by in out childhood and play multiple games in them

-------------------------------------------------------------------------------------------------------------------
To use this program you need an esep32 and an 0.96-OLED display and 3 tack_tile switch 

Now connect OLED dislplay's (SDA pin at D21) and (SCL pin at 22)
Now connect one terminal to eack button to ground 
And another terminal of First button at D18, of Second button at D5, of Third button at D23



Now ALL SET YOU ARE REDY TO PLAY WHITH HIS CODE ON REAL HARDWARE
*/


#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeMono9pt7b.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Preferences.h>


#define SCREEN_WIDTH 128
#define SCREEN_HIGHT 64
#define OLED_RESET -1
#define NoOfIcon 6
#define cannonY 56

const int BUTTON_PIN = 18;
int item_selected = 1;
int item_sel_previous = item_selected -1;
int item_sel_next = item_selected + 1;
int sliderY = 1;
int score = 0;
int birdScore = 0;
bool gameOver = false;
bool gameStarted = false;


float birdY = 32;
float velocity = 0;
float gravity = 0.4;
float jump = -2.5;
const int birdX = 20;
const int birdRadius = 3;


const int dinoX = 20;
float dinoY = 48;
float grassVelocity = 3;
float dinoGravity = 1.2;
float dinoVelocity = -35;
int grassPositionX = 125;
int dinoScore = 0;

int cannonX = 7;
int bulletRadius = 3;
int obstacleHight = 5;
int obstacleWidth = 6;
int bulletVelocity = -5;
int bulletX =0;
int bulletY = 0;
int obstacleX1 = 0;
int obstacleY1 = 0;
int obstacleX2 = 0;
int obstacleY2 = 0;
int obstacleX3 = 0;
int obstacleY3 = 0;
int obstacleGravity = 1;
int bulletScore = 0;
bool obstacle1Vanish = true;
bool obstacle2Vanish = true;
bool obstacle3Vanish = true;
bool bulletFiredStatus = false;



int pipeX = 128;
int pipeWidth = 12;
int pipeGap = 24;
int pipeGapY = 20;


unsigned long debounceDelay =500;
unsigned long lastDebounceTime = 0;



void menue();
void flappy_bird();
void showSrtartScreen();
void showGameOverScreen();
void playGame();
void resetGame();
void dinosaur();
void bullet();
void clockF();
void carF();
void boneF();
void dinoRestart();
void dinoStartScreen();
void dinoPlay();
void dinoScoreDisplay();
void dinoEndScreen();
void bulletPlay();
void bulletEndScreen();
void bulletStartScreen();
void bulletReset();
void bulletObstacle();

Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HIGHT,&Wire,OLED_RESET);
Preferences preferences;




// 'bone', 16x16px
const unsigned char bitmap_bone [] PROGMEM = {
	0x00, 0x38, 0x00, 0x44, 0x00, 0x44, 0x00, 0x82, 0x01, 0x01, 0x02, 0x01, 0x04, 0x1e, 0x08, 0x20, 
	0x08, 0x40, 0x70, 0x80, 0x81, 0x00, 0x82, 0x00, 0xc4, 0x00, 0x24, 0x00, 0x24, 0x00, 0x3c, 0x00
};
// 'bullet', 16x16px
const unsigned char bitmap_bullet [] PROGMEM = {
	0x00, 0x00, 0x01, 0x80, 0x01, 0x80, 0x01, 0x80, 0x01, 0x80, 0x01, 0x80, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x01, 0x80, 0x03, 0xc0, 0x07, 0xe0, 0x0f, 0xf0, 0x1f, 0xf8, 0x3f, 0xfc, 0x7f, 0xfe
};
// 'car', 16x16px
const unsigned char bitmap_car [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xf8, 0xff, 0xfc, 0xff, 0xfe, 0xff, 0xff, 0xff, 0xcf, 
	0x3f, 0x87, 0xbf, 0xb7, 0x80, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
// 'clock', 16x16px
const unsigned char bitmap_clock [] PROGMEM = {
	0x0f, 0xf0, 0x14, 0xa8, 0x20, 0x04, 0x51, 0x0a, 0x89, 0x01, 0xc5, 0x03, 0x83, 0x01, 0x81, 0x83, 
	0xc1, 0x81, 0x80, 0x03, 0xc0, 0x01, 0x80, 0x05, 0x50, 0x02, 0x20, 0x14, 0x15, 0x48, 0x0f, 0xf0
};
// 'dinosaur', 16x16px
const unsigned char bitmap_dinosaur [] PROGMEM = {
	0x00, 0x7c, 0x00, 0xdf, 0x00, 0xff, 0x00, 0xff, 0x80, 0xf0, 0x81, 0xfe, 0xc3, 0xe0, 0xe7, 0xf8, 
	0x7f, 0xe8, 0x7f, 0xe0, 0x3f, 0xc0, 0x1f, 0xc0, 0x0f, 0xc0, 0x07, 0x80, 0x04, 0x80, 0x06, 0xc0
};
// 'flappy', 16x16px
const unsigned char bitmap_flappy [] PROGMEM = {
	0x00, 0x70, 0x00, 0x70, 0x00, 0x70, 0x00, 0x70, 0x00, 0x70, 0x00, 0x70, 0x00, 0x70, 0x70, 0x70, 
	0x70, 0x00, 0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x00, 0x70, 0x00, 0x70
};
// 'slidder', 3x4px
const unsigned char bitmap_slidder [] PROGMEM = {
	0xe0, 0xe0, 0xe0, 0xe0
};
    
    // 'scroll_bar', 8x64px
const unsigned char  bitmap_scroll_bar_dots [] PROGMEM = {
	0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 
	0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 
	0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 
	0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00
};
// 'item_selected', 128x24px
const unsigned char  bitmap_item_selected [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 
	0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 
	0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xc0, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/*************************************************************************************************************/

// 'grass_small', 11x16px
const unsigned char bitmap_grass_small [] PROGMEM = {
	0x00, 0x00, 0x00, 0x40, 0x00, 0xc0, 0x00, 0xc0, 0x00, 0xc0, 0x80, 0xc0, 0xcc, 0xc0, 0xcc, 0xc0, 
	0xcc, 0xc0, 0xcf, 0x80, 0xcf, 0x00, 0xcc, 0x00, 0x7c, 0x00, 0x3c, 0x00, 0x0c, 0x00, 0x0c, 0x00
};
/*************************************************************************************************************/
// 'cannon', 15x8px
const unsigned char bitmap_cannon [] PROGMEM = {
	0x01, 0x00, 0x03, 0x80, 0x07, 0xc0, 0x0f, 0xe0, 0x1f, 0xf0, 0x3f, 0xf8, 0x7f, 0xfc, 0xff, 0xfe
};


const unsigned char* icon[6]= {
  bitmap_dinosaur,
  bitmap_bullet,
  bitmap_car,
  bitmap_flappy,
  bitmap_clock,
  bitmap_bone
};
const unsigned char* gfx[3] = {
    bitmap_item_selected,
    bitmap_scroll_bar_dots,
    bitmap_slidder
  };
  char name[6][20] = {
    {"DINOSAUR"},
    {"BULLET"},
    {"CAR"},
    {"FLAPPY"},
    {"CLOCK"},
    {"BOEN"}
  };

void setup() {
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.clearDisplay();

  pinMode(5,INPUT_PULLUP);
  pinMode(18,INPUT_PULLUP);
  pinMode(23,INPUT_PULLUP);
}


void loop() {
  display.clearDisplay();
  menue();
  if(digitalRead(18) == 0){
    switch(item_selected){
      case 3 : flappy_bird();
               break;
      case 0 : dinosaur();
               break;
      case 1 : bullet();
               break;
      case 2 : carF();
               break;
      case 4 : clockF();
               break;
      case 5 : boneF();
               break;
    }
  }
  display.display();
  delay(50);
}  

void boneF(){
  while(!digitalRead(23) == 0){
    display.setCursor(32,32);
    display.print("sorry");
    display.display();
  }

}
void carF(){
  while(!digitalRead(23) == 0){
    display.setCursor(32,32);
    display.print("sorry");
    display.display();
  }

}
void clockF(){
  while(!digitalRead(23) == 0){
    display.setCursor(32,32);
  display.print("sorry");
  display.display();
  }

}
void bullet(){
  gameOver = false;
  gameStarted = false;
  lastDebounceTime = millis();
  while(!((digitalRead(23) == 0 ) && gameOver)){
    display.clearDisplay();
    if(!gameStarted){
      bulletStartScreen();
      if(digitalRead(BUTTON_PIN) == 0 && (millis() - lastDebounceTime ) > debounceDelay){
        gameStarted = true;
        preferences.begin("Scores",false);
        bulletScore = preferences.getInt("bulletScore",0);
        preferences.end();
      }
    }
    else if(gameOver){
      bulletEndScreen();
      if(digitalRead(BUTTON_PIN) == 0 && (millis() - lastDebounceTime) > debounceDelay){
        if(score > bulletScore){
          preferences.begin("Scores",false);
          preferences.putInt("bulletScore",score);
          preferences.end();
          bulletScore = score;
        }
        bulletReset();
        gameOver = false;
      }
    }
    else{
      bulletPlay();
    }
    display.display();
    delay(20);
  }
}
void bulletEndScreen(){
  display.setFont();
  display.setTextSize(2);
  display.setCursor(10,10);
  display.print("Game Over");
  display.setTextSize(1);
  display.setCursor(40,35);
  display.print("Score :");
  display.print(score);
  display.setCursor(20,52);
  display.print("Press to Restart");

}
void bulletStartScreen(){
  display.setFont();
  display.setTextSize(2);
  display.setCursor(30,10);
  display.print("SAVE");
  display.setCursor(20,30);
  display.printf("CESSALE");
  display.setTextSize(1);
  display.setCursor(1,52);
  display.printf("Press Button to Strart");
}
void bulletReset(){
  obstacle1Vanish = true;
  obstacle2Vanish = true;
  obstacle3Vanish = true;
  obstacleX1 = 0;
  obstacleX2 = 0;
  obstacleX3 = 0;
  obstacleY1 = 0;
  obstacleY2 = 0;
  obstacleY3 = 0;
  cannonX = 60;
  score = 0;
}
void bulletPlay(){
  bulletObstacle();
  if(digitalRead(18) == 0){
    cannonX -= 2;
    if(cannonX < 5) cannonX = 5;
  }
  else if(digitalRead(23) == 0){
    cannonX += 2;
    if(cannonX > 112) cannonX = 112;
  }
  if(digitalRead(5) == 0){
    if(bulletY <= 0){
    bulletFiredStatus = true;
    bulletX = cannonX + 8;
    bulletY = 56;
    }
  }
  display.drawBitmap(cannonX,cannonY,bitmap_cannon,15,8,SSD1306_WHITE);
  if(bulletFiredStatus){
    display.fillCircle(bulletX,bulletY,bulletRadius,SSD1306_WHITE);
    bulletY += bulletVelocity;
    if(bulletY <0){
      bulletFiredStatus = false;
      bulletY = 0;
    }
  }
  if((bulletX + bulletRadius) > obstacleX1 && (bulletX - bulletRadius) < (obstacleX1 + 6) && (bulletY - bulletRadius) < obstacleY1){
    score++;
    obstacle1Vanish = true;
  }
  if((bulletX + bulletRadius) > obstacleX2 && (bulletX - bulletRadius) < (obstacleX2 + 6) && (bulletY - bulletRadius) < obstacleY2){
    score++;
    obstacle2Vanish = true;
  }
  if((bulletX + bulletRadius) > obstacleX3 && (bulletX - bulletRadius) < (obstacleX3 + 6) && (bulletY - bulletRadius) < obstacleY3){
    score++;
    obstacle3Vanish = true;
  }

  if((obstacleX1 + 6) > cannonX && (obstacleX1 - 6) < (cannonX + 14) && (obstacleY1 + 5) > cannonY){
    gameOver = true;
    lastDebounceTime = millis();
  }
  if((obstacleX2 + 6) > cannonX && (obstacleX2 - 6) < (cannonX + 14) && (obstacleY2 + 5) > cannonY){
    gameOver = true;
    lastDebounceTime = millis();
  }
  if((obstacleX3 + 6) > cannonX && (obstacleX3 - 6) < (cannonX + 14) && (obstacleY3 + 5) > cannonY){
    gameOver = true;
    lastDebounceTime = millis();
  }

  display.setTextSize(1);
  display.setFont();
  display.setCursor(0,0);
  display.print("S:");
  display.print(score);
  display.print(",H:");
  display.print(bulletScore);
  
}
void bulletObstacle(){
  if(obstacleY1 > 60 || obstacle1Vanish){
    do{
    obstacleX1 = random(6,122);
    obstacleY1 = random(-20,-6);
    obstacle1Vanish = false;
    } while(obstacleX1 == obstacleX2 || obstacleX1 == obstacleX3);
  }
  if(obstacleY2 > 60 || obstacle2Vanish){
    do{
      obstacleX2 = random(6,122);
      obstacleY2 = random(-20,-6);
      obstacle2Vanish = false;
    } while(obstacleX2 == obstacleX1 || obstacleX2 == obstacleX3);
  }
  if(obstacleY3 > 60 || obstacle3Vanish){
    do{
      obstacleX3 = random(6,122);
      obstacleY3 = random(-20,-6);
      obstacle3Vanish = false;
    } while(obstacleX3 == obstacleX1 || obstacleX3 == obstacleX2);
  }
  display.fillRect(obstacleX1,obstacleY1,obstacleHight,obstacleWidth,SSD1306_WHITE);
  display.fillRect(obstacleX2,obstacleY2,obstacleHight,obstacleWidth,SSD1306_WHITE);
  display.fillRect(obstacleX3,obstacleY3,obstacleHight,obstacleWidth,SSD1306_WHITE);

  obstacleY1 += obstacleGravity;
  obstacleY2 += obstacleGravity;
  obstacleY3 += obstacleGravity;
}

/*******************************************************************************************************************/
void dinosaur(){
  gameStarted = false;
  gameOver = false;
  lastDebounceTime = millis();
  while(!(gameOver && (digitalRead(23) == 0))){
    display.clearDisplay();

    if(!gameStarted){
      dinoStartScreen();
      if(digitalRead(BUTTON_PIN) == 0 && (millis() - lastDebounceTime) > debounceDelay){
        preferences.begin("Scores",false);
        dinoScore = preferences.getInt("dinoScore",0);
        preferences.end();
        gameStarted = true;
      }
    }
    else if(gameOver){
      dinoEndScreen();
      if(digitalRead(BUTTON_PIN) == 0 && (millis() - lastDebounceTime) > debounceDelay){
        if(score > dinoScore){
          preferences.begin("Scores",false);
          preferences.putInt("dinoScore",score);
          preferences.end();
          dinoScore = score;
        }
        dinoRestart();
      }
    }  
    else{
      dinoPlay();
    }
    display.display();
    delay(20); 
  }
}
void dinoEndScreen(){
  display.setFont();
  display.setTextSize(2);
  display.setCursor(45,20);
  display.print("OUT");
  display.setTextSize(1);
  display.setCursor(35,40);
  display.print("Score :");
  display.print(score);
  display.setCursor(20,55);
  display.print("Press to Restart");
}
void dinoScoreDisplay(){
  display.setTextSize(1);
  display.setFont();
  display.setCursor(0,0);
  display.print("Score: ");
  display.print(score);
}

void dinoStartScreen(){
  display.setFont();
  display.setTextSize(2);
  display.setCursor(35,10);
  display.print("SAVE");
  display.setCursor(35,30);
  display.printf("DINO");
  display.setTextSize(1);
  display.setCursor(1,52);
  display.printf("Press Button to Strart");
}
void dinoRestart(){
  dinoY = 48;
  grassVelocity = 4;
  grassPositionX = 128;
  dinoScore = 0;
  gameOver = false;
}
void dinoPlay(){
  dinoY += dinoGravity;
  if((digitalRead(BUTTON_PIN) == 0)&&((millis() - lastDebounceTime)>debounceDelay)){
    dinoY += dinoVelocity;
    lastDebounceTime = millis();
  }

  if(dinoY<=0) dinoY = 0;
  if(dinoY>= 48) dinoY = 48;

  display.drawBitmap(grassPositionX,48,bitmap_grass_small,11,16,WHITE);
  display.drawBitmap(dinoX,(int)dinoY,bitmap_dinosaur,16,16,WHITE);

  grassPositionX -=grassVelocity;

  if(grassPositionX<=0){
    grassPositionX = 128;
    score++;
  }
  if((dinoY+10) >= 48 && (dinoX + 15)>= grassPositionX){
    gameOver = true;
    lastDebounceTime = millis();
  }

  display.setTextSize(1);
  display.setFont();
  display.setCursor(0,0);
  display.print("S:");
  display.print(score);
  display.print(",H:");
  display.print(dinoScore);
}

/********************************************************************************************************************************/
void flappy_bird(){
  gameStarted = false;
  lastDebounceTime = millis();
  while(!(gameOver && digitalRead(23) == 0)){
    
    display.clearDisplay();
    
    if(!gameStarted){
      showSrtartScreen();
      if(digitalRead(BUTTON_PIN) == 0 &&(millis() - lastDebounceTime) > debounceDelay){
        preferences.begin("Scores",false);
        birdScore = preferences.getInt("birdScore",0);
        preferences.end();
        gameStarted = true;
      }
    }else if(gameOver){
        showGameOverScreen();
        if(digitalRead(BUTTON_PIN) == 0 && (millis() - lastDebounceTime) > debounceDelay){
          if(score > birdScore){
            preferences.begin("Scores",false);
            preferences.putInt("birdScore",score);
            preferences.end();
            birdScore = score;
          }
          resetGame();
        }
    }else{
        playGame();
    }

    display.display();
    delay(20);
  }
}
void showSrtartScreen(){
  display.setFont();
  display.setTextSize(2);
  display.setCursor(30,10);
  display.print("FLAPPY");
  display.setCursor(39,30);
  display.printf("BIRD");
  display.setTextSize(1);
  display.setCursor(1,52);
  display.printf("Press Button to Strart");
}

void showGameOverScreen(){
  display.setFont();
  display.setTextSize(2);
  display.setCursor(10,10);
  display.print("Game Over");
  display.setTextSize(1);
  display.setCursor(40,35);
  display.print("Score :");
  display.print(score);
  display.setCursor(20,52);
  display.print("Press to Restart");
}

void playGame(){
  if(digitalRead(BUTTON_PIN) == LOW){
      velocity = jump; 
  }
  velocity = velocity + gravity;
  birdY = birdY + velocity;

  if(birdY < 0) birdY = 0;
  if(birdY > SCREEN_HIGHT - birdRadius){
    gameOver = true;
    lastDebounceTime = millis();
  }
  pipeX -= 2;

  if(pipeX < -pipeWidth){
    pipeX = SCREEN_WIDTH;
    pipeGapY = random(10,SCREEN_HIGHT - pipeGap -10);
    score++;
  }

  if(birdX + birdRadius > pipeX && birdX - birdRadius < pipeX + pipeWidth){
    if(birdY - birdRadius < pipeX || birdY + birdRadius > pipeGapY + pipeGap){
        gameOver = true;
        lastDebounceTime = millis();
    }
  }

  display.fillCircle(birdX,(int)birdY, birdRadius, SSD1306_WHITE);
  display.fillRect(pipeX, 0, pipeWidth,pipeGapY,SSD1306_WHITE);
  display.fillRect(pipeX, pipeGap + pipeGapY, pipeWidth, SCREEN_HIGHT - pipeGap - pipeGapY, SSD1306_WHITE);
  
  display.setTextSize(1);
  display.setFont();
  display.setCursor(0,0);
  display.print("S:");
  display.print(score);
  display.print(",H:");
  display.print(birdScore);
}

void resetGame(){
  birdY = 32;
  velocity = 0; 
  pipeX = 128;
  pipeGapY = random(10, SCREEN_HIGHT-pipeWidth -10);
  score = 0;
  gameOver = false;
}

/*******************************************************************************************************************************/

void menue(){
  if(digitalRead(5) == 0){
    item_selected++;
    item_sel_previous = item_selected - 1;
    item_sel_next = item_selected +1;
    if(item_sel_next > 5){
      item_sel_next = 0;
    }
    if(item_selected >5){
     item_selected = 0;
     item_sel_previous = 5;
     item_sel_next = 1;
    }
    sliderY = ((int)(64/NoOfIcon))*item_selected;
    delay(100);
  }
  display.setTextSize(1);
  display.drawBitmap(4,2,icon[item_sel_previous],16,16,WHITE);
  display.setFont(&FreeMono9pt7b);
  display.setCursor(31,13);
  display.print(name[item_sel_previous]);

  display.drawBitmap(4,24,icon[item_selected],16,16,WHITE);
  display.setFont(&FreeMonoBold9pt7b);
  display.setCursor(31,37);
  display.print(name[item_selected]);
  display.drawBitmap(4,46,icon[item_sel_next],16,16,WHITE);
  display.setFont(&FreeMono9pt7b);
  display.setCursor(31,60);
  display.print(name[item_sel_next]);
  display.drawBitmap(0,21,gfx[0],128,24,WHITE);
  display.drawBitmap(120,0,gfx[1],8,64,WHITE);
  display.drawBitmap(125,sliderY,gfx[2],3,4,WHITE);
}
