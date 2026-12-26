int yAxisPin = 0;
int xAxisPin = 1;
int zAxisPin = 13;
int xVal, yVal, zVal;

void setup() {
  // put your setup code here, to run once:
  // when push button not pressed, state of port HIGH (1)
  // when push button pressed, state of port LOW (0)
  pinMode(zAxisPin, INPUT_PULLUP); 
  pinMode(9, OUTPUT); // bottom LED
  pinMode(8, OUTPUT); // right LED
  pinMode(7, OUTPUT); // top LED
  pinMode(2, OUTPUT); // left LED

  Serial.begin(9600); // starts a Serial port to see data from Arduino  (used for joystick)

}
void loop() {
  // put your main code here, to run repeatedly:
  // Reading analog values of XY axis
  xVal = analogRead(xAxisPin);
  yVal = analogRead(yAxisPin);
  // Read digital switch value of switch in Z axis
  zVal = digitalRead(zAxisPin);

  digitalWrite(9, LOW); // resets the LEDS all to LOW (off)
  digitalWrite(8, LOW);
  digitalWrite(7, LOW);
  digitalWrite(2, LOW);

  if(yVal <= 90) // makes bottom LED HIGH
  {
    digitalWrite(9, HIGH);
  }
  if(yVal >= 1015)
  {
    digitalWrite(7, HIGH);
  }

  if(xVal >= 1015)
  {
    digitalWrite(8, HIGH);
  }
  if(xVal <= 90)
  {
    digitalWrite(2, HIGH);
  }

  if(zVal == 0)
  {
    digitalWrite(9, HIGH);
    digitalWrite(7, HIGH);
    digitalWrite(8, HIGH);
    digitalWrite(2, HIGH);
    delay(1000);
  }

  //repeatably prints X Y Z(button) values coming from joystick into Serial Monitor every 2 seconds
  Serial.print("X : "); 
  Serial.print(xVal); 
  Serial.print("   \t Y : "); 
  Serial.print(yVal); 
  Serial.print("   \t Z : "); 
  Serial.println(zVal); 
  
  //NOTE: this delay is repeated for all LEDS, leading to 1-sec delay for LED light. 
  delay(1000);  

}
