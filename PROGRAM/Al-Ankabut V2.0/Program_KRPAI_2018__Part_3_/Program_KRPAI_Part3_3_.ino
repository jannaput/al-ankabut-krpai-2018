const int send1 = 3;
const int send2 = 4;
const int send3 = 5;

#define hitam     0
#define depan     1
#define belakang  2

int logic1, logic2, logic3;
int garisdepan, garisbelakang;

void setup() {
Serial.begin(9600);
pinMode(send1, OUTPUT);
pinMode(send2, OUTPUT);
pinMode(send3, OUTPUT);
delay(2000);
}

void loop() {
  garisdepan = analogRead(A7);
  garisbelakang = analogRead(A6);
  Serial.print(garisdepan);
  Serial.print("     |     ");
  Serial.println(garisbelakang);
  if(garisdepan >= 900)        {kirim(depan);}
  else if(garisbelakang >= 900){kirim(belakang);}
  else                        {kirim(hitam);}
}

void kirim(byte garis){
  if     (garis == hitam)        {logic1 = 0; logic2 = 0; logic3 = 0;}
  else if(garis == belakang)     {logic1 = 0; logic2 = 0; logic3 = 1;}
  else if(garis == depan)        {logic1 = 0; logic2 = 1; logic3 = 0;}
  
  digitalWrite(send1, logic1);
  digitalWrite(send2, logic2);
  digitalWrite(send3, logic3);
  }
