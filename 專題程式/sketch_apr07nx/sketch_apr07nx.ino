#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
Servo servo;

int flag=1;
#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN,RST_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  MFRC522 mfrc522(SS_PIN,RST_PIN);
  mfrc522.PCD_Init();
  Serial.println("Approximate your card to the reader");
  Serial.println();
  servo.attach(3);
  servo.write(50);
}

void loop() {
 if (! mfrc522.PICC_IsNewCardPresent ()){
  return;
 }

if (! mfrc522. PICC_ReadCardSerial ()){ 
  return;
}
Serial.print ("UID tag : ");
String content =" ";
byte letter;
for (byte i=0; i < mfrc522.uid.size; i++){
  Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
  Serial.print(mfrc522.uid.uidByte[i] , HEX);
  content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
  content.concat(String(mfrc522.uid.uidByte[i] , HEX));
}
Serial.println();
Serial.print ("Message :");
content. toUpperCase();
if(content. substring(1) =="2B 3C C9 23"){
  if (flag%2 == 1){
  servo.write (0);
  flag++;
  delay (1000);
 }
  else{
  servo.write (50);
  flag++;
  delay (1000);
 }
  }
else{
  delay (500);
  servo.write (30);
 }
}
  
