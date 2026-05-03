#include <Servo.h>   //載入函式庫，這是內建的，不用安裝
#define BT 8

Servo myservo;  // 建立SERVO物件


void setup() {

  
  myservo.attach(3); // 設定要將伺服馬達接到哪一個PIN腳
  myservo.write(90);
  pinMode(8,INPUT);
 
}


void loop() {
  int BTS=digitalRead(13);
 
    
    if(BTS==HIGH){
      myservo.write(30);
      delay(100);
    }
    else {
      
    }
}
