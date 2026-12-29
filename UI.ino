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
  lcd.setTouch(3780, 372, 489, 3811);  // Calibration
  lcd.print(20, 20, "AutoPark switch", 3, CYAN, BLACK);
  //lcd.drawCircle(150, 120, 40, WHITE);
  lcd.drawRoundRect(20, 70, 120, 155, 5, CYAN);
  lcd.print(30, 190, "Park!", 3, WHITE, BLACK);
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
        lcd.print(30, 190, "Park!", 3, WHITE, BLACK);
    } else {
    //  lcd.fillCircle(150, 120, 39, BLACK);
    //  digitalWrite(ledBlue, LOW);
    }

     while (lcd.touched())
      ;  // המתנה לשחרור לחיצה
    delay(10);
  }
}
