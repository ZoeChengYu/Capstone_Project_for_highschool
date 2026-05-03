#define in 13
#define out 8

void setup() {
 pinMode(in,INPUT);
 pinMode(out,OUTPUT);
digitalWrite(out,LOW);
}

void loop() {
  int ins=digitalRead(in);
  if(ins==HIGH){
  digitalWrite(out,HIGH);
  }else{
    digitalWrite(out,LOW);
  }

}
