const int trigPin = 3; // define TrigPin
const int echoPin = 2; // define EchoPin
const int MAX_DISTANCE = 200; // Maximum sensor distance is 400-500 cm, we use 200 cm. 


int ledPin1 = 5, //greenLED // first to light.
    ledPin2 = 9, //yellowLED
    ledPin3 = 12, // second to last redLED
    ledPin4 = 13; // last redLED to light up
 

float timeOut = MAX_DISTANCE * 60;  // 200 * 60 = 12000, Arduino will wait 12 milliseconds for an echo. 
int soundVelocity = 340; // Speed of Sound 340 m/s
// Distance = Speed / time
// timeOut = 2*MAXDISTANCE /100(cm to m conversion) / 340 (speed of sound) * 1000000
//  basically MAXDISTANCE * 58.8

void setup() {
  pinMode(trigPin, OUTPUT); // set trigPin to Output mode
  pinMode(echoPin, INPUT); // set echoPin to input mode

  // initialize the LED pin as an output: 
  pinMode(ledPin1, OUTPUT); 
  pinMode(ledPin2, OUTPUT); 
  pinMode(ledPin3, OUTPUT); 
  pinMode(ledPin4, OUTPUT);  

  Serial.begin(9600);
}

void loop() {
  delay(100); //wait 100ms between pings

  float distance = getSonar();

  Serial.print("Ping: ");
  Serial.print(distance); //  send ping, get distance in cm, and print result 
  //(0 = outside set distance range )
  Serial.println("cm");
 

  // each comparison gives HIGH (true) or LOW (false)
  digitalWrite(ledPin1, distance <= 30);
  digitalWrite(ledPin2, distance <= 22);
  digitalWrite(ledPin3, distance <= 14);
  digitalWrite(ledPin4, distance <= 8);

  // very close: blink
  if (distance <= 5) 
  {
    delay(100);
    allLeds(LOW);
  }
  delay(100);
}

float getSonar()
{ // unsigned: no negative numbers. long - longer whole numbers than 16-bit int. 
  unsigned long pingTime; // store echo pulse duration in microseconds.
  float distance;
  digitalWrite(trigPin, HIGH);// make trigPin output HIGH lasting for 10 microseconds. 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  pingTime = pulseIn(echoPin, HIGH, timeOut);
  // Reads pin 11 (echoPin), measures how long signal stays HIGH, Stops waiting after timeOut microseconds
  // after burst is sent with trigPin, module sends EchoPin as HIGH and sets it low when it detects the reflection
  // pulseIn measures how long Echo stays high in microseconds.
  distance =(float)pingTime * soundVelocity / 2 / 10000; // calculate distance according to time

  if (pingTime == 0) 
  {
    return 999;
  } // average error for timing delay 

  return distance + 1.00;

}

void allLeds(int state)
 {
  digitalWrite(ledPin1, state);
  digitalWrite(ledPin2, state);
  digitalWrite(ledPin3, state);
  digitalWrite(ledPin4, state);
}