#include <SoftwareSerial.h>   // 引用程式庫

// 定義連接藍牙模組的序列埠
SoftwareSerial BT(9, 10); // 接收腳, 傳送腳
char val;
#define LED1 3
#define LED2 4
int GT;
#define FAN1 11
#define FAN2 12
#define IN A0
int hoin;
void setup() {
  Serial.begin(9600);
  pinMode(LED1,OUTPUT);
  pinMode(LED2,OUTPUT);
  pinMode(FAN1,OUTPUT);
  pinMode(FAN2,OUTPUT);
  pinMode(IN,INPUT);
  digitalWrite(LED1,HIGH);
  digitalWrite(FAN1,LOW);
  digitalWrite(LED2,HIGH);
  digitalWrite(FAN2,LOW);
  BT.begin(9600);
  
}

void loop() {
   hoin=analogRead(IN);
   if(hoin>=400){
   BT.println("達標");
   delay(100);
   }else{
     BT.println("未達標");
     delay(100);
    }
   if(BT.available()){
    GT=BT.read();
   
    Serial.println(GT);
    
    switch(GT){
      case '1': // 若接收到字元'1'（從手機App傳來的）
        digitalWrite(LED1,LOW);
      Serial.println("LED1 is ON!");
        break;
      case '2': // 以此類推
         digitalWrite(LED1,HIGH);
      Serial.println("LED1 is OFF!");
        break;
      case '3':
        digitalWrite(LED2,LOW);
      Serial.println("LED2 is ON!");
        break;
      case '4':
        digitalWrite(LED2,HIGH);
      Serial.println("LED2 is OFF!");
        break;
      case 'F':
        digitalWrite(FAN1,HIGH);
      digitalWrite(FAN2,LOW);
      Serial.println("FAN is FOR!");
        break;
      case 'S':
       digitalWrite(FAN1,LOW);
      digitalWrite(FAN2,LOW);
      Serial.println("FAN is STOP!");
      break;
      case 'R':
       digitalWrite(FAN1,LOW);
      digitalWrite(FAN2,HIGH);
      Serial.println("FAN is RET!");
      break;
    

}
  }
  
}
