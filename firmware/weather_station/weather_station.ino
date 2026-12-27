#include <SoftwareSerial.h>
#include "HX711.h"
#include <NewPing.h>

SoftwareSerial mySerial(7, 8);
HX711 scale;
NewPing sonar(12, 11, 200);

#define WindSpeedPin 2
#define WindDirectionPin A0
#define RainGaugePin 3
#define Battery A1
#define LDR A2
const int LOADCELL_DOUT_PIN = 5;
const int LOADCELL_SCK_PIN = 4;

#define WindSpeedContant 2.4//kmph
#define DrippingsContant 0.2794//mm
const int zero = 35;
const int fivekg = 234;
int gustSpeed = 0;
float gustDirection = 0.0;
int WindSpeed = 0;
int Drippings = 0;
int WindDirections = 0;
float meter = 0.00;
int prevwindspeed = 0;
int ad = 0;
int ads = 0;
float volt = 0;
float res = 0;
int lux = 0;

void setup()
{
  powerUp();
  mySerial.begin(9600);               // the GPRS baud rate
  Serial.begin(9600);    // the GPRS baud rate
  delay(1000);

  pinMode(WindSpeedPin, INPUT);
  pinMode(RainGaugePin, INPUT);
  pinMode(WindDirectionPin, INPUT);
  pinMode(Battery, INPUT);
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  WindSpeed = 0;
  Drippings = 0;
  attachInterrupt(digitalPinToInterrupt(WindSpeedPin), addWindSpeed, RISING);
  attachInterrupt(digitalPinToInterrupt(RainGaugePin), addDrippings, RISING);
}

void loop()
{
  for (int i = 0; i < 60; i++) {
    delay(1000);
//    Serial.print("Battery Raw = ");
//    Serial.println(analogRead(Battery));
    setdata();
  }

  prevwindspeed = prevwindspeed / 60;
  WindDirections = WindDirections / 60;
  Drippings = (Drippings * DrippingsContant);
  //Serial.println("Sending......");
  detachInterrupt(digitalPinToInterrupt(WindSpeedPin));
  detachInterrupt(digitalPinToInterrupt(RainGaugePin));
  //Serial.println(analogRead(Battery));
  volt = map(analogRead(Battery), 0, 446, 0, 109);
  volt = volt / 10;
  res = float((10127.7 / analogRead(A2)) - 9.9);
  lux = (12500 * pow(res, -1.406));]]
  
  Send();
  
  //Serial.println("https://api.thingspeak.com/update?api_key=[THINGSPEAK_WRITE_API_KEY]&field1=" + String(prevwindspeed) + "&field2=" + String(WindDirections) + + "&field3=" + String(meter) + "&field4=" + String(Drippings) + "&field5=" + String(gustSpeed) + "&field6=" + String(gustDirection) + "&field7=" + String(sonar.ping_cm()) + "&field8=" + String(volt));
  //Serial.println("https://api.thingspeak.com/update?api_key=[THINGSPEAK_WRITE_API_KEY]&field1=" + String(prevwindspeed) + "&field2=" + String(WindDirections) + + "&field3=" + String(meter) + "&field4=" + String(Drippings) + "&field5=" + String(gustSpeed) + "&field6=" + String(gustDirection) + "&field7=" + String(lux) + "&field8=" + String(volt));
  //delay(5000);
  gustSpeed = 0;
  gustDirection = 0.0;
  WindSpeed = 0;
  Drippings = 0;
  WindDirections = 0;
  prevwindspeed = 0;
  attachInterrupt(digitalPinToInterrupt(WindSpeedPin), addWindSpeed, RISING);
  attachInterrupt(digitalPinToInterrupt(RainGaugePin), addDrippings, RISING);
}

void powerUp()
{
  pinMode(9, OUTPUT);
  digitalWrite(9, LOW);
  delay(1000);
  digitalWrite(9, HIGH);
  delay(2000);
  digitalWrite(9, LOW);
  delay(3000);
}

void setdata() {
  detachInterrupt(digitalPinToInterrupt(WindSpeedPin));
  detachInterrupt(digitalPinToInterrupt(RainGaugePin));
  WindSpeed = WindSpeed * WindSpeedContant;
  ad = analogRead(WindDirectionPin);
  ad = map(ad, 0, 1023, 0, 500);
  ads = setWindDirection(ad);
  WindDirections = WindDirections + ads;
  meter = setkg();
  if (gustSpeed < WindSpeed) {
    gustSpeed = WindSpeed;
    gustDirection = ads;
  }
//  Serial.println("per Minute");
//  Serial.println("kmph");
//  Serial.print("Wind Speed =\t");
//  Serial.print(WindSpeed);
//  Serial.println("kmph");
//  Serial.print("Wind Speed =\t");
//  Serial.print(prevwindspeed);
//  Serial.println("kmph");
//  Serial.print("Wind Direction =\t");
//  Serial.print(ads);
//  Serial.println("°");
//  Serial.print("Rain Level =\t");
//  Serial.print(Drippings);
//  Serial.println("mm");
//  Serial.print("Water Level =\t");
//  Serial.print(meter);
//  Serial.println("m");
//  Serial.println();
  prevwindspeed = prevwindspeed + WindSpeed;
  WindSpeed = 0;
  attachInterrupt(digitalPinToInterrupt(WindSpeedPin), addWindSpeed, RISING);
  attachInterrupt(digitalPinToInterrupt(RainGaugePin), addDrippings, RISING);
}

long setkg() {
  if (scale.is_ready()) {
    long reading = scale.read();
    float readings = float(reading) / 10000;
    float mm = float((readings * -0.726) + 150.26);
//        Serial.print("Raw Value =\t");
//        Serial.println(reading);
//        Serial.print("Floating =\t");
//        Serial.println(readings);
        Serial.print("Loadcell =\t");
        Serial.println(cm);
        Serial.print("Sonar Sensor =\t");
        Serial.println(sonar.ping_cm());
        Serial.println();
    //    Serial.println("g");
    return reading;
  }
}

float setWindDirection(int wind) {
  if ((wind == 384) || (wind == 383)) {
    return 0;
  }
  else if ((wind == 197) || (wind == 196)) {
    return 22.5;
  }
  else if ((wind == 223) || (wind == 224)) {
    return 45;
  }
  else if ((wind == 40) || (wind == 39)) {
    return 67.5;
  }
  else if ((wind == 44) || (wind == 45)) {
    return 90;
  }
  else if ((wind == 30) || (wind == 31)) {
    return 112.5;
  }
  else if ((wind == 88) || (wind == 89)) {
    return 135;
  }
  else if ((wind == 60) || (wind == 61)) {
    return 157.5;
  }
  else if ((wind == 139) || (wind == 138)) {
    return 180;
  }
  else if ((wind == 118) || (wind == 119)) {
    return 202.5;
  }
  else if ((wind == 307) || (wind == 306)) {
    return 225;
  }
  else if ((wind == 291) || (wind == 292)) {
    return 247.5;
  }
  else if ((wind == 461) || (wind == 462)) {
    return 270;
  }
  else if ((wind == 404) || (wind == 405)) {
    return 292.5;
  }
  else if ((wind == 434) || (wind == 433)) {
    return 315;
  }
  else if ((wind == 343) || (wind == 344)) {
    return 337.5;
  }
}

void addWindSpeed() {
  WindSpeed++;
}

void addDrippings() {
  Drippings++;
}

void Send()
{
  Serial.println("Started");
  mySerial.println("AT");
  delay(1000);

  mySerial.println("AT+CPIN?");
  delay(1000);

  mySerial.println("AT+CREG?");
  delay(1000);

  mySerial.println("AT+CGATT?");
  delay(1000);

  mySerial.println("AT+CIPSHUT");
  delay(1000);

  mySerial.println("AT+CIPSTATUS");
  delay(2000);

  mySerial.println("AT+CIPMUX=0");
  delay(2000);

  ShowSerialData();

  mySerial.println("AT+CSTT=\"internet\"");//start task and setting the APN,
  delay(1000);

  ShowSerialData();

  mySerial.println("AT+CIICR");//bring up wireless connection
  delay(3000);

  ShowSerialData();

  mySerial.println("AT+CIFSR");//get local IP adress
  delay(2000);

  ShowSerialData();

  mySerial.println("AT+CIPSPRT=0");
  delay(3000);

  ShowSerialData();

  mySerial.println("AT+CIPSTART=\"TCP\",\"api.thingspeak.com\",\"80\"");//start up the connection
  delay(6000);

  ShowSerialData();

  mySerial.println("AT+CIPSEND");//begin send data to remote server
  delay(4000);
  ShowSerialData();

  String str = "GET https://api.thingspeak.com/update?api_key=[THINGSPEAK_WRITE_API_KEY]&field1=" + String(prevwindspeed) + "&field2=" + String(WindDirections) + + "&field3=" + String(meter) + "&field4=" + String(Drippings) + "&field5=" + String(gustSpeed) + "&field6=" + String(gustDirection) + "&field7=" + String(sonar.ping_cm()) + "&field8=" + String(volt);
  //String str = "GET https://api.thingspeak.com/update?api_key=[THINGSPEAK_WRITE_API_KEY]&field1=" + String(prevwindspeed) + "&field2=" + String(WindDirections) + + "&field3=" + String(meter) + "&field4=" + String(Drippings) + "&field5=" + String(gustSpeed) + "&field6=" + String(gustDirection) + "&field7=" + String(lux) + "&field8=" + String(volt);
  mySerial.println(str);//begin send data to remote server
  delay(4000);
  ShowSerialData();

  mySerial.println((char)26);//sending
  delay(5000);//waitting for reply, important! the time is base on the condition of internet
  mySerial.println();

  ShowSerialData();

  mySerial.println("AT+CIPSHUT");//close the connection
  delay(100);
  ShowSerialData();
  Serial.println();
  Serial.println("Sent");
}
void ShowSerialData()
{
  while (mySerial.available() != 0)
    Serial.write(mySerial.read());
}
