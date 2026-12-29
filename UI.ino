//=================== Example3_7 ===================
/*************** Avi Hayun 9/07/24 ***************/
#include "TFT9341Touch.h"
#define ledBlue 2
//tft9341touch LcdTouch(10, 9, 7, 2); //cs, dc ,tcs, tirq  uno
tft9341touch lcd(5, 4, 15, 35);  //cs, dc ,tcs, tirq esp32
byte flag = 0;
int x, y;

void setup() {
  lcd.begin();
  lcd.set(3780, 372, 489, 3811);  // Calibration
  lcd.print(30, 20, "AutoPark switch", 3, CYAN, BLACK);
  lcd.fillRoundRect(40, 88, 80, 80, 5, BLUE);
  lcd.drawCircle(80, 128, 25, WHITE);
  lcd.print(75, 118, "P", 3, WHITE, BLUE);
  lcd.drawRoundRect(20, 70, 120, 155, 5, CYAN);
  lcd.print(40, 185, "Park!", 3, WHITE, BLACK);
  lcd.print(155, 70, "Status:", 2, WHITE, BLACK);
  lcd.print(155, 90, "placeholder text for parking status", 2, WHITE, BLACK);
  pinMode(ledBlue, OUTPUT);
}

void loop() {
  if (lcd.touched()) {
    delay(30);

    lcd.readTouch();
    x = lcd.xTouch;
    y = lcd.yTouch;
   
     if ((x > 30) && (x < (30 + 120)) && (y > 70) && (y < (180 + 155))) {
      flag = ~flag;  // לשמירת מצב  flag
    }

    if (flag) {
        lcd.fillRoundRect(20, 70, 120, 155, 5, CYAN);
        delay(100);
        lcd.fillRoundRect(20, 70, 120, 155, 5, BLACK);
        lcd.drawRoundRect(20, 70, 120, 155, 5, CYAN);
        lcd.print(46, 190, "BUSY", 3, WHITE, BLACK);
        lcd.fillRoundRect(40, 88, 80, 80, 5, BLUE);
        lcd.drawCircle(80, 120, 25, WHITE);
        lcd.print(75, 110, "P", 3, WHITE, BLUE);
    } else {
    //  lcd.fillCircle(150, 120, 39, BLACK);
    //  digitalWrite(ledBlue, LOW);
    }

     while (lcd.touched())
      ;  // המתנה לשחרור לחיצה
    delay(10);
  }
}
