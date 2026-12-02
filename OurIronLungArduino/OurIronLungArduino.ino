#include <LiquidCrystal_I2C.h>

#include <MPU6500_WE.h>

#include <Wire.h>

#define MPU6500_ADDR 0x68

MPU6500_WE myMPU6500 = MPU6500_WE(MPU6500_ADDR);

LiquidCrystal_I2C lcd(0x27,20,4);

int buttonF = 8;
int buttonB = 9;

int ledPin = 5;

int buzPin = 10;

void setup() {
  Serial.begin(115200);
  Serial.print("Starting");
  Wire.begin();
  if(!myMPU6500.init()){
    Serial.println("MPU6500 does not respond");
  }
  else{
    Serial.println("MPU6500 is connected");
  }
  pinMode(buttonF, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(buzPin, OUTPUT);

  Serial.println("Position you MPU6500 flat and don't move it - calibrating...");
  delay(1000);
  myMPU6500.autoOffsets();
  Serial.println("Done!");

  myMPU6500.enableGyrDLPF();

  myMPU6500.setGyrDLPF(MPU6500_DLPF_6);

  myMPU6500.setSampleRateDivider(5);

  myMPU6500.setGyrRange(MPU6500_GYRO_RANGE_250);

  myMPU6500.setAccRange(MPU6500_ACC_RANGE_2G);

  myMPU6500.enableAccDLPF(true);

  myMPU6500.setAccDLPF(MPU6500_DLPF_6);

  lcd.init();
  delay(1000);
  lcd.backlight();
  lcd.print("NW-----NN-----NE");
  lcd.setCursor(0, 1);
  lcd.print("x.000  y.000");
  delay(200);
}

void loop() {
  if (Serial.available()>0){
    String input = Serial.readStringUntil('\n');
    if (input[0] == 'C') {
      String toWrite = input;
      toWrite.remove(0, 1);
      UpdateCompas(toWrite.toInt());
      delay(25);
    }

    if (input[0] == 'D') {
      String toWrite = input;
      toWrite.remove(0, 1);
      lcd.setCursor(0, 1);
      lcd.print(toWrite);
      delay(25);
    }

    if (input[0] == 'U') {
      myMPU6500.autoOffsets();
    }

    if (input[0] == 'P') {
      String toWrite = input;
      toWrite.remove(0, 1);
      ProximityLED(toWrite.toFloat());
    }

    if (input[0] == 'H') {
      PlayHitWall();
    }
  }
  UpdateInputs();
}

void UpdateInputs()
{
  xyzFloat gValue = myMPU6500.getGValues();
  xyzFloat gyr = myMPU6500.getGyrValues();
  float temp = myMPU6500.getTemperature();
  float resultantG = myMPU6500.getResultantG(gValue);

  Serial.print("X");
  Serial.println(gValue.x);
  delay(25);
  Serial.print("Y");
  Serial.println(gValue.y);
  delay(25);
  Serial.print("Z");
  Serial.println(gValue.z);
  delay(25);
  Serial.print("F");
  Serial.println(digitalRead(buttonF));
  delay(25);
  Serial.print("B");
  Serial.println(digitalRead(buttonB));
  delay(500);
}

void UpdateCompas(int heading) {
  int mappedHeading = map(heading, 0, 360, 7, 0);
  lcd.setCursor(0,0);
  switch (mappedHeading) {
    case 0:
      lcd.print("NW-----NN-----NE");
      break;
    case 1:
      lcd.print("NN-----NE-----EE");
      break;
    case 2:
      lcd.print("NE-----EE-----SE");
      break;
    case 3:
      lcd.print("EE-----SE-----SS");
      break;
    case 4:
      lcd.print("SE-----SS-----SW");
      break;
    case 5:
      lcd.print("SS-----SW-----WW");
      break;
    case 6:
      lcd.print("SW-----WW-----NW");
      break;
    case 7:
      lcd.print("WW-----NW-----NN");
      break;
  }

  void ProximityLED(float prox) {
    float intensity = map(prox, 37.5f, 1, 0, 1);
    analogWrite(ledPin, intensity);
  }

  void PlayHitWall() {
    for (int i = 200; i <= 800; i++)
    {
      tone(buzPin, i);
      delay(0.5f);
    }
    delay(2);

    for (int i = 800; i >= 200; i--)
    {
      tone(buzPin, i);
      delay(1);
    }

    tone(buzPin, 0);
  }
}