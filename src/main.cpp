#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LED         48
#define I2C_SDA     13
#define I2C_SCL     12
#define C_IN        11
#define A_IN        10
#define P_IN        9
#define CLEAR_IN    8
#define I2C_ADDR    0x27

#define CYCLE_DELAY 50

LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

int C_int, A_int, P_int;
bool C_high, A_high, P_high, clear_high;

int  get_button_press(int input_pin);                                         //Capture and process button presses 
void  led_toggle(int wait_time);                                  //Blinky for build testing
void  scanner();                                                  //Get I2C Address
void  display_text(char* input_str, int delay_time, int line);    //Display text to 1602 display

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  
  pinMode(C_IN, INPUT_PULLUP);
  pinMode(A_IN, INPUT_PULLUP);
  pinMode(P_IN, INPUT_PULLUP);

  pinMode(CLEAR_IN, INPUT_PULLUP);
  
  Wire.begin(I2C_SDA, I2C_SCL);

  lcd.init();
  lcd.backlight();

  C_int = A_int = P_int = 0;
  C_high = A_high = P_high = clear_high = 0;
}

void loop() {
  char buffer[100];

  display_text("ThisIsNotATest", CYCLE_DELAY, 0);
  C_int += get_button_press(C_IN); 
  A_int += get_button_press(A_IN); 
  P_int += get_button_press(P_IN);

  if(get_button_press(CLEAR_IN) == 1){ 
    C_int = A_int = P_int = 0;
  }
  sprintf(buffer, "%d   %d   %d          ", C_int, A_int, P_int);
  display_text(buffer, CYCLE_DELAY, 1);
  //led_toggle(2000);
  //scanner();
}

int get_button_press(int input_pin){
  int state     = digitalRead(input_pin);
  int return_value = 0;
  
  //Set return value only on posedge of press
  switch(input_pin) {
    case(C_IN):       return_value = C_high     ? 0 : 1 - state; C_high      = 1 - state; break;
    case(A_IN):       return_value = A_high     ? 0 : 1 - state; A_high      = 1 - state; break;
    case(P_IN):       return_value = P_high     ? 0 : 1 - state; P_high      = 1 - state; break;
    case(CLEAR_IN):   return_value = clear_high ? 0 : 1 - state; clear_high  = 1 - state; break;
  }

  return (return_value);
}

void  display_text(char* input_str, int delay_time, int line){
  lcd.setCursor(0, line);
  lcd.print(input_str);
  delay(delay_time);
}

void led_toggle(int wait_time) {
  // put your main code here, to run repeatedly:
  digitalWrite(LED, HIGH);
  Serial.println("LED is on");
  delay(wait_time);
  digitalWrite(LED, LOW);
  Serial.println("LED is off");
  delay(wait_time);
}

void scanner(){
  byte error, address;
  int nDevices;
  Serial.println("Scanning...");
  nDevices = 0;
  for(address = 1; address < 127; address++ ) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address<16) {
        Serial.print("0");
      }
      Serial.println(address,HEX);
      nDevices++;
    }
    else if (error==4) {
      Serial.print("Unknow error at address 0x");
      if (address<16) {
        Serial.print("0");
      }
      Serial.println(address,HEX);
    }    
  }
  if (nDevices == 0) {
    Serial.println("No I2C devices found\n");
  }
  else {
    Serial.println("done\n");
  }
  delay(5000);   
}