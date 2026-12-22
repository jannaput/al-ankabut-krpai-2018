const int SIG = 36;

int i = 0;

void setup() {
Serial.begin(9600);
}

void loop() {
  ult();

}


void ult(){
  long lamobunyi, jarak;
  pinMode (SIG, OUTPUT);
  digitalWrite(SIG, LOW);
  delayMicroseconds(2);
  digitalWrite (SIG, HIGH);
  delayMicroseconds(5);
  digitalWrite(SIG, LOW); 
  pinMode(SIG, INPUT);
  lamobunyi = pulseIn(SIG, HIGH);
  jarak =  (lamobunyi / 2) * 0.03448;
  }
