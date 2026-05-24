#include <LiquidCrystal.h> 

LiquidCrystal lcd(7,6,5,4,3,2); //pins for lcd

const int pingPin = 11;  //pin for ultrasonic
int tempsensor= A0;      //temperature sensor
int photoresistor= A1;   //LDR sensor
//initial variables:
int sensorValue = 0;
char degree = 176;
//acuators
int motor=8;        //connect water pump motor on pin8
int ventilator=9;   //connect ventilator motor on pin9
int ledPin=10;        //connect led on pin10
void setup()
 {
  // initialize serial communication:
  Serial.begin(9600);
  
  lcd.begin(16,2);
  //outputs
  pinMode(motor, OUTPUT);
  pinMode(ventilator, OUTPUT);
  pinMode(ledPin, OUTPUT);
  //inputs
  pinMode(photoresistor, INPUT);
  pinMode(tempsensor,INPUT);
}

void loop() {

  //temperature sensor
  
 int tmp = analogRead(tempsensor);//Reading data from the sensor.This voltage is stored as a 10bit number.
  float voltage = (tmp * 5.0)/1024;//(5*temp)/1024 is to convert the 10 bit number to a voltage reading.
  float milliVolt = voltage * 1000;//This is multiplied by 1000 to convert it to millivolt.
  float tmpCel =  (milliVolt-500)/10 ;//For TMP36 sensor. Range(−40°C to +125°C)
    
    lcd.setCursor(0,1);
    lcd.print("TEMP:");
  lcd.setCursor(6,1);
    lcd.print(tmpCel);

  if(tmpCel>28)
  {
    digitalWrite(ventilator,HIGH);
      lcd.setCursor(8,0);
   lcd.print(" VEN 1");
  }
  else{
    digitalWrite(ventilator,LOW); 
          lcd.setCursor(8,0);
   lcd.print(" VEN 0");
  }
  
  // LDR sensor code
  sensorValue = analogRead(photoresistor);  
 if(sensorValue<=511) 
 {
   digitalWrite(ledPin,HIGH);

 }
  else {
    digitalWrite(ledPin, LOW);

  }
  //code for ultrasonic
  long duration, cm;

  pinMode(pingPin, OUTPUT);
  digitalWrite(pingPin, LOW);
  delayMicroseconds(2);
  digitalWrite(pingPin, HIGH);
  delayMicroseconds(5);
  digitalWrite(pingPin, LOW);

  pinMode(pingPin, INPUT);
  duration = pulseIn(pingPin, HIGH);

  // convert the time into a distance
  cm = microsecondsToCentimeters(duration);

  // Print the distance
  Serial.print("Distance: ");
  Serial.print(cm);
  Serial.print("cm");
Serial.println();

  // Turn on the LED if the object is too close:
  if(cm > 100) {      

    digitalWrite(motor, HIGH);
   lcd.setCursor(0,0);
   lcd.print("pump 1");
    }
    
      if(cm < 20)
    {
    digitalWrite(motor, LOW);
       lcd.setCursor(0,0);
   lcd.print("pump 0");
  }
  
 delay(100);
}


long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}