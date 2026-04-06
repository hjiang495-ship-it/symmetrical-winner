#include <Servo.h>//引入舵机库

Servo myServo;//创建舵机对象，名为“myServo”
int buttonPin = 2;
int lastState = LOW;
boolean isStanding = false;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // 按下为LOW，松开为HIGH
  myServo.attach(9);
  myServo.write(0); // 初始坐下
}

void loop() {
  int currentState = digitalRead(buttonPin);
  
  // 检测上升沿（松开按钮时坐下）
  if (currentState == HIGH && lastState == LOW && isStanding) {
    for(int i=90; i>=0; i--){
      myServo.write(i);
      delay(15);
    }
    isStanding = false;
  }
  // 检测下降沿（按下按钮时站起）
  else if (currentState == LOW && lastState == HIGH && !isStanding) {
    for(int i=0; i<=90; i++){
      myServo.write(i);
      delay(15);
    }
    isStanding = true;
  }
  
  lastState = currentState;
}
