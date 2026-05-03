#include <SPI.h>
#include <Wire.h>
#include <MFRC522.h>
#include <Servo.h>   //載入函式庫，這是內建的，不用安裝
#define RST_PIN         9          
#define SS_PIN          10 //RC522卡上的SDA
#define BTS 7
/*
  SDA  10
  SCK  13
  MOSI 11
  MISO 12
  IRQ  不用接
  GND  GND
  RST  9
  3V3  3V3

  伺服控制 3
 */

MFRC522 mfrc522;   // 建立MFRC522實體
Servo myservo;  // 建立SERVO物件
char *reference;

byte uid[]={0xD3, 0x0A, 0x50, 0xA8};
byte Aid[]={0x75, 0xC7, 0x1B, 0x48};//這是我們指定的卡片UID，可由讀取UID的程式取得特定卡片的UID，再修改這行


void setup()
{
  Serial.begin(9600);   
  myservo.attach(3); // 設定要將伺服馬達接到哪一個PIN腳
  myservo.write(90);
  pinMode(7,INPUT);
  SPI.begin();
  
  mfrc522.PCD_Init(SS_PIN, RST_PIN); // 初始化MFRC522卡
  Serial.print(F("Reader "));
  Serial.print(F(": "));
  mfrc522.PCD_DumpVersionToSerial(); // 顯示讀卡設備的版本
}

void loop() {
  //Serial.print("reading...");
  // 檢查是不是偵測到新的卡
   
 
    
    if(BTS==HIGH){
      myservo.write(30);
      delay(100);
    }
    else {
      if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
      // 顯示卡片的UID
      Serial.print(F("Card UID:"));
      dump_byte_array(mfrc522.uid.uidByte, mfrc522.uid.size); // 顯示卡片的UID
      Serial.println();
      Serial.print(F("PICC type: "));
      MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
      Serial.println(mfrc522.PICC_GetTypeName(piccType));  //顯示卡片的類型
      
      //把取得的UID，拿來比對我們指定好的UID
      bool they_match = true; // 初始值是假設為真 
      for ( int i = 0; i < 4; i++ ) { // 卡片UID為4段，分別做比對
        if ( uid[i]!= mfrc522.uid.uidByte[i]&&Aid[i]!= mfrc522.uid.uidByte[i] ) { 
          they_match = false; // 如果任何一個比對不正確，they_match就為false，然後就結束比對
          break; 
        }
      }
      
      //在監控視窗中顯示比對的結果
      if(they_match){
        Serial.print(F("Access Granted!"));
         myservo.write(30);
      delay(5000); 
      myservo.write(90);
      delay(1000);
      }else{
        Serial.print(F("Access Denied!"));
         
      }
      mfrc522.PICC_HaltA();  // 卡片進入停止模式
    }
    }
}

/**
 * 這個副程式把讀取到的UID，用16進位顯示出來
 */
void dump_byte_array(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}
