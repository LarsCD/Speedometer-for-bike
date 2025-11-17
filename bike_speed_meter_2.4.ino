#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <Fonts/FreeMonoBold9pt7b.h>

// INIT
Adafruit_SSD1306 display(128, 64);



// CONFIG
float radius = 0.35;    // in m
int sensorPoints = 4;



// VARIABLES
int detectorSensor = 2;   //sensor digital pin

float velocity = 0;
String text1 = "Velocity";
String text2 = "(m/s)";

int timer1 = millis();
int timer2 = millis();
int timerDelta = millis();

int update_timer_1 = millis();
int update_timer_2 = millis();
int update_timer_delta = millis();

int timer_drop_1 = millis();
int timer_drop_2 = millis();
int timer_drop_delta = millis();

int t1 = millis();
int t2 = millis();
int deltaT = millis();

int update_interval = 10; // hz
int interval = 0;
int dropT = 2;    // how many seconds without sensor detect before reset
int dropV = 50;

bool isDetected = false;
bool kmph = true;



void setup() {
  Serial.begin(9600);
  Serial.println("Min:0,Max:51");
  
  pinMode(detectorSensor, INPUT);
  
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextWrap(false);
  display.setFont(&FreeMonoBold9pt7b);
  display.dim(0);
}



float calculateVelocity(float T){
  float dTime = T/1000;
  float v = (((2*3.1516)*radius)/((dTime)*sensorPoints));
  if (kmph == true){
    v = (v * 3.6);
    text2 = "(km/h)";
  }
    
  return v;
}



void displayDataToScreen(float velocity, String text1, String text2){
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  
  display.setCursor(0,13);
  display.println(text1);
  display.setCursor(0,26);
  display.println(text2);
  display.setCursor(0,60);
  
  display.setTextSize(2);
  Serial.print("Velocity (km/h):");
  Serial.print(velocity);
  display.println(velocity); // big display
  
  display.display();
}



void loop() {
  // INPUT
  int detectorState = digitalRead(detectorSensor);
  //int detectorState = analogRead(detectorSensor);

  
  // CHECK SENSOR
  if (isDetected == false){
    if (detectorState == 0){
      t2 = millis();
      deltaT = (t2-t1);
      timer_drop_1 = millis();
      t1 = millis();
      isDetected = true;
      velocity = calculateVelocity(deltaT);
    }        
  }
  else {
    if (isDetected == true){
      if (detectorState == 1){
        timer_drop_2 = millis();
        timer_drop_delta = (timer_drop_2 - timer_drop_1);
        if (timer_drop_delta > dropT) {
          isDetected = false;
        }
      }
    }
  }


  timer2 = millis();
  timerDelta = (timer2-timer1);
  
  update_timer_2 = millis();
  update_timer_delta = (update_timer_2 - update_timer_1);

  if (update_timer_delta > ((1/10)*1000)) {
    update_timer_1 = millis();
    Serial.println(velocity);
  }


//  timer_drop_2 = millis();
//  timer_drop_delta = (timer_drop_2 - timer_drop_1);
//
//  if (isDetected = false){
//    if (timer_drop_delta > (dropT*1000)){
//      velocity = 0;
//      timer_drop_delta = 0;
//    }
//  }


  if (timerDelta > 500){
    timer1 = millis();
    timer_drop_1 = millis();
    if (velocity < dropV){
      displayDataToScreen(velocity, text1, text2);
    }
  }
}
