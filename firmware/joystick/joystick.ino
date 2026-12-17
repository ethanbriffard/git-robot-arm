#define ANALOG_X_PIN A2 
#define ANALOG_Y_PIN A1
#define ANALOG_BUTTON_PIN A0
	 
//Default values when axis not actioned for getting x=0 and y=0


int joy_x;
int joy_y;

int cel_x;
int cel_y;

int x_drift;
int y_drift;

bool joy_press;
	 
void setup() 
{ 
	 pinMode(ANALOG_BUTTON_PIN, INPUT_PULLUP); 
	 x_drift = map(analogRead(ANALOG_X_PIN), 0, 1023, -128, 128);
   y_drift = map(analogRead(ANALOG_Y_PIN), 0, 1023, -128, 128);
	 Serial.begin(9600); 
} 
	 
void loop() 
{ 
	 
	 joy_x = analogRead(ANALOG_X_PIN);
	 joy_y = analogRead(ANALOG_Y_PIN);

   cel_x = map(joy_x, 0, 1023, -128, 128) - x_drift; //correcting drift
   cel_y = map(joy_y, 0, 1023, -128, 128) - y_drift; //correcting drift
	 
	 joy_press = digitalRead(ANALOG_BUTTON_PIN);
	 
	 Serial.print("X:"); 
	 Serial.println(cel_x); 
	 
	 Serial.print("Y:"); 
	 Serial.println(cel_y); 
	 
	 if (!joy_press) { 
	   Serial.println("Button pressed"); 
	 } else { 
	   Serial.println("Button not pressed"); 
	 } 
	 
	 delay(200); 
} 
	