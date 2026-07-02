float readVal;
float redVal;
float blueVal;
float V2;
void setup() {
  Serial.begin(9600);
  pinMode(A2, INPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
}

void loop() {
  readVal = analogRead(A2);
  redVal = (255. / 1023.) * readVal;
  blueVal = 255 - redVal;
  V2 =(5./1023.)*readVal;
  Serial.println(V2);
  analogWrite(9, redVal);    
  analogWrite(10, blueVal); 
  analogWrite(11, 0);       
  delay(250);
}