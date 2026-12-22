const int input1 = A0 ;
const int input2 = A1;
const int input3 = A2 ;
const int input4 = A3 ;
const int input5 = A4 ;
const int input6 = A5 ;
const int input7 = A6 ;
const int input8 = A7 ;
const int input9 = A8 ;
const int input10 = A9 ;
const int input11 = A10 ;
const int input12 = A11 ;




void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

}

void loop() {

    Serial.print(analogRead(input1));
  Serial.print("  |  ");
    Serial.print(analogRead(input2));
  Serial.print("  |  ");
    Serial.print(analogRead(input3));
  Serial.print("  |  ");
    Serial.print(analogRead(input4));
  Serial.print("  |  ");
    Serial.print(analogRead(input5));
  Serial.print("  |  ");
    Serial.print(analogRead(input6));
  Serial.print("  |  ");
    Serial.print(analogRead(input7));
  Serial.print("  |  ");
    Serial.print(analogRead(input8));
  Serial.print("  |  ");
    Serial.print(analogRead(input9));
  Serial.print("  |  ");
    Serial.print(analogRead(input10));
  Serial.print("  |  ");
    Serial.print(analogRead(input11));
  Serial.print("  |  ");
    Serial.println(analogRead(input12));
}
