int air_sensor = A0; //煙霧感測器
#define sp 8 //蜂鳴器
#define power  2//電源燈(代表總電源供電狀態)
#define dangal 4 //警示燈
#define water A1 //抽水馬達
#include <SoftwareSerial.h>   // 引用程式庫
int GT;
// 定義連接藍牙模組的序列埠
SoftwareSerial BT(5, 6); // 接收腳, 傳送腳
#include <SPI.h>
#include <Wire.h>
#include <MFRC522.h>
#include <Servo.h>   //載入函式庫，這是內建的，不用安裝
#define RST_PIN         9
#define SS_PIN          10 //RC522卡上的SDA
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

byte uid[] = {0xD3, 0x0A, 0x50, 0xA8};
byte Bid[] = {0xE3, 0x2A, 0xD8, 0xA5};
byte Aid[] = {0x75, 0xC7, 0x1B, 0x48}; //這是我們指定的卡片UID，可由讀取UID的程式取得特定卡片的UID，再修改這行
void setup()
{
  Serial.begin(9600);
  pinMode(air_sensor, INPUT);
  //  pinMode(13,OUTPUT);
  pinMode(sp, OUTPUT);
  pinMode(power, OUTPUT);
  pinMode(dangal, OUTPUT);
  pinMode(water, OUTPUT);
  digitalWrite(sp, LOW);
  digitalWrite(power, HIGH);
  digitalWrite(dangal, LOW);
  analogWrite(water, 1023);
  BT.begin(9600);

  myservo.attach(3); // 設定要將伺服馬達接到哪一個PIN腳
  myservo.write(160);
  SPI.begin();

  mfrc522.PCD_Init(SS_PIN, RST_PIN); // 初始化MFRC522卡
  Serial.print(F("Reader "));
  Serial.print(F(": "));
  mfrc522.PCD_DumpVersionToSerial(); // 顯示讀卡設備的版本
}

void loop()
{
  //Serial.print("reading...");
  // 檢查是不是偵測到新的卡
  int val = analogRead(air_sensor); //從MQ2感測器讀出類比數值
  Serial.println(val); //MQ2偵測值結果顯示輸出
  if (val > 250  ) { //當val超過250時就會驅動ISD1820錄放音模組播放出語音警報14e(sp,HIGH);
    digitalWrite(power, LOW);
    analogWrite(water, 0);
    myservo.write(60);
    BT.println("發生火災");
    ring();
    delay(100);

    /*
      當感應到火災發生時，他會灑水並響鈴加閃爍燈號(以9秒為一循環)。
      且門自動開啟
    */
  } else {
    digitalWrite(sp, LOW);
    noTone (sp);
    digitalWrite(dangal, LOW);
    analogWrite(water, 1023);
    BT.println("未發生火災");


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
        if ( uid[i] != mfrc522.uid.uidByte[i] && Aid[i] != mfrc522.uid.uidByte[i] && Bid[i] != mfrc522.uid.uidByte[i] ) {
          they_match = false; // 如果任何一個比對不正確，they_match就為false，然後就結束比對
          break;
        }
      }

      //在監控視窗中顯示比對的結果
      if (they_match) {
        Serial.print(F("Access Granted!"));
        myservo.write(60);
        delay(5000);
        myservo.write(160);
        delay(1000);
      } else {
        Serial.print(F("Access Denied!"));

      }
      mfrc522.PICC_HaltA();  // 卡片進入停止模式
    }


    if (BT.available()) {
      GT = BT.read();

      Serial.println(GT);

      switch (GT) {
        case '1': // 若接收到字元'1'（從手機App傳來的）
          digitalWrite(power, HIGH);
          break;
        case '2': // 以此類推
          digitalWrite(power, LOW);
          break;
        case '3':
          for (int SB = 650; SB < 1550; SB++) {
            tone (sp, SB);
            delayMicroseconds(1667);
            digitalWrite(dangal, HIGH);
          }
          for (int SB = 1550; SB > 650; SB--) {
            tone (sp, SB);
            delayMicroseconds(3889);
            digitalWrite(dangal, LOW);

          }
          analogWrite(water, 0);
          break;
        case '4':
          noTone(sp);
          digitalWrite(dangal, LOW);
          analogWrite(water, 1023);
          break;
        case '5':
          myservo.write(60);
          break;
        case '6':
          myservo.write(160);
          break;
        case 'A':

          if (val > 400  ) { //當val超過250時就會驅動ISD1820錄放音模組播放出語音警報14e(sp,HIGH);
            digitalWrite(power, LOW);
          }

          break;
        case 'B':

          if (val > 400  ) { //當val超過250時就會驅動ISD1820錄放音模組播放出語音警報14e(sp,HIGH);
            analogWrite(water, 0);
            ring();
            delay(100);
          } else {
            noTone(sp);
            digitalWrite(dangal, LOW);
            analogWrite(water, 1023);
          }

          break;
        case 'C':

          if (val > 400  ) { //當val超過250時就會驅動ISD1820錄放音模組播放出語音警報14e(sp,HIGH);
            myservo.write(60);

          } else {
            bool they_match = true; // 初始值是假設為真
            for ( int i = 0; i < 4; i++ ) { // 卡片UID為4段，分別做比對
              if ( uid[i] != mfrc522.uid.uidByte[i] && Aid[i] != mfrc522.uid.uidByte[i] && Bid[i] != mfrc522.uid.uidByte[i] ) {
                they_match = false; // 如果任何一個比對不正確，they_match就為false，然後就結束比對
                break;
              }
            }
            if (they_match) {
              myservo.write(60);
              delay(5000);
              myservo.write(160);
              delay(1000);
            }
          }

          break;


      }
    }
  }

  delay(200);
}
void ring() {
  for (int Ti = 1; Ti <= 3; Ti++) {
    for (int SB = 650; SB < 950; SB++) {
      tone (sp, SB);
      delayMicroseconds(1667);
      digitalWrite(dangal, HIGH);
    }
    for (int SB = 950; SB < 1250; SB++) {
      tone (sp, SB);
      delayMicroseconds(1667);
      digitalWrite(dangal, HIGH);
    }
    BT.println("發生火災");
    for (int SB = 1250; SB < 1550; SB++) {
      tone (sp, SB);
      delayMicroseconds(1667);
      digitalWrite(dangal, HIGH);
    }
    BT.println("發生火災");

    for (int SB = 1550; SB > 1250; SB--) {
      tone (sp, SB);
      delayMicroseconds(3889);
      digitalWrite(dangal, LOW);
    }
    BT.println("發生火災");
    for (int SB = 1250; SB > 950; SB--) {
      tone (sp, SB);
      delayMicroseconds(3889);
      digitalWrite(dangal, LOW);
    }
    BT.println("發生火災");
    for (int SB = 950; SB > 650; SB--) {
      tone (sp, SB);
      delayMicroseconds(3889);
      digitalWrite(dangal, LOW);
    }
    BT.println("發生火災");
  }
  delay(10);

}

/**
   這個副程式把讀取到的UID，用16進位顯示出來
*/
void dump_byte_array(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}
