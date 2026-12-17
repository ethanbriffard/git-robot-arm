#include <Servo.h>
#include "Stepper.h"

#define JOY_X_PIN A2 
#define JOY_Y_PIN A1
#define JOY_BUTTON_PIN A0

#define servo_arm_pin 6
int servo_hand_pin = 9;

int joy_x;
int joy_y;

int cel_x;
int cel_y;

int x_drift;
int y_drift;

bool joy_press;

Servo servo_hand;
     // 

Servo servo_arm;



bool forward = true;



// Define number of steps per rotation:
const int stepsPerRevolution = 2048;

// Wiring:
// Pin 10 to IN1 on the ULN2003 driver
// Pin 11 to IN2 on the ULN2003 driver
// Pin 12 to IN3 on the ULN2003 driver
// Pin 13 to IN4 on the ULN2003 driver

// Create stepper object called 'myStepper', note the pin order:
Stepper myStepper = Stepper(stepsPerRevolution, 10, 12, 11, 13);
bool serv_arm_dir = 0;
int serv_arm_val = 9;
unsigned long serv_arm_deb = 0;
int servo_cel = 0;

bool serv_hand_dir = 0;
int serv_hand_val = 2; 
unsigned long serv_hand_deb = 0;
int step_cel = 0;

bool motorState = false;
int motorDirection = 1;




unsigned long debounce_joy = 0;
unsigned long deb_joy_but = 0;





void setup() {
      //Serial.begin(9600);
      servo_hand.attach(servo_hand_pin);
      //
      
      servo_arm.attach(servo_arm_pin);

      servo_arm.write(serv_arm_val);
      servo_hand.write(serv_hand_val);

      myStepper.setSpeed(5); // Set the speed between 5 and 12 rpm included:
      
      pinMode(JOY_BUTTON_PIN, INPUT_PULLUP);   //change direction of servo-hand
      x_drift = map(analogRead(JOY_X_PIN), 0, 1023, -128, 128);
      y_drift = map(analogRead(JOY_Y_PIN), 0, 1023, -128, 128);

}

void loop() {
   if ((millis() - debounce_joy) > 200) {
    joy_actualise();
    servo_cel = map(cel_x, -128, 128, -3, 3);
    step_cel = map(cel_y, -128, 128, -5, 5);
    debounce_joy = millis();
    }
    
    if ((millis() - serv_arm_deb) > 15){
      servo_arm_control();
      serv_arm_deb = millis();
    }
    motorstep_control();
    serv_hand_control();
    
    //code for servo_hand
   if (!digitalRead(JOY_BUTTON_PIN) && (millis() - deb_joy_but) > 200) {
    deb_joy_but = millis();
    serv_hand_dir = !serv_hand_dir;
    //Serial.print("ca marche ici");
    }
}



void motorstep_control(){

  if (step_cel == 0){//switching off motors
    digitalWrite(10, LOW);
    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    digitalWrite(13, LOW);
  }
  else{
    myStepper.setSpeed(5 + abs(step_cel));
    motorDirection = abs(step_cel) / step_cel;
    myStepper.step(motorDirection);
  }
}



void servo_arm_control(){
  serv_arm_val = serv_arm_val + servo_cel;
  if(serv_arm_val>130){
    serv_arm_val = 130;
  }
  if(serv_arm_val<10){
    serv_arm_val = 10;
  }
  servo_arm.write(serv_arm_val);
}



void joy_actualise(){
  joy_x = analogRead(JOY_X_PIN);
	joy_y = analogRead(JOY_Y_PIN);

  cel_x = map(joy_x, 0, 1023, -128, 128) - x_drift; //correcting drift
  cel_y = map(joy_y, 0, 1023, -128, 128) - y_drift; //correcting drift
}



void serv_hand_control(){
  

  if(serv_hand_val <= 60 && serv_hand_dir){
      if ((millis() - serv_hand_deb) > 25){
      serv_hand_val = serv_hand_val + 2;
      servo_hand.write(serv_hand_val); 
      serv_hand_deb = millis();
    }
    }

    if(serv_hand_val >= 2 && !serv_hand_dir){
      if ((millis() - serv_hand_deb) > 25){
      serv_hand_val = serv_hand_val - 2;
      servo_hand.write(serv_hand_val);
      serv_hand_deb = millis();
    }
    }

}

