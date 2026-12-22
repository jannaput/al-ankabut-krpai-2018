

void setup() {
  pinMode(0, INPUT_ANALOG);
  pinMode(1, INPUT_ANALOG);
  pinMode(2, INPUT_ANALOG);
  pinMode(3, INPUT_ANALOG);
  pinMode(4, INPUT_ANALOG);
}

void loop() {
  int logic1 = analogRead(0);
  int logic2 = analogRead(1);
  int logic3 = analogRead(2);
  int logic4 = analogRead(3);
  int logic5 = analogRead(4);
  SerialUSB.print(logic1);
  SerialUSB.print("     ");
  SerialUSB.print(logic2);
  SerialUSB.print("     ");
  SerialUSB.print(logic3);
  SerialUSB.print("     ");
  SerialUSB.print(logic4);
  SerialUSB.print("     ");
  SerialUSB.println(logic5);
}


