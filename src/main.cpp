#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "task.h"

#define LED         48
#define I2C_SDA     13
#define I2C_SCL     12
#define C_IN        11
#define A_IN        10
#define P_IN        9
#define CLEAR_IN    8
#define I2C_ADDR    0x27

#define BUTTONS_NC  1
#define CYCLE_DELAY 10

LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

int C_int, A_int, P_int;
bool C_high, A_high, P_high, clear_high;
char display_str[MAX_CHAR_LENGTH];


int   get_button_press(int input_pin);                            //Capture and process button presses 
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

  init_arrays();

  strcpy(display_str, "ThisIsNotATest ");
  C_int = A_int = P_int = 0;
  C_high = A_high = P_high = clear_high = 0;
}

void loop() {
  char buffer[100];

  if (get_button_press(C_IN) == 1){
    C_int ++;
    get_random_entry(display_str, C_list, C_list_length);
  }
  if (get_button_press(A_IN) == 1){
    A_int ++;
    get_random_entry(display_str, A_list, A_list_length);
  }
  if (get_button_press(P_IN) == 1){
    P_int ++;
    get_random_entry(display_str, P_list, P_list_length);
  }

  if(get_button_press(CLEAR_IN) == 1){ 
    C_int = A_int = P_int = 0;
    strcpy(display_str, "               ");
  }
  sprintf(buffer, "%d   %d   %d          ", C_int, A_int, P_int);
  
  display_text(display_str, 0, 0);
  display_text(buffer, CYCLE_DELAY, 1);
  //led_toggle(2000);
  //scanner();
}

int get_button_press(int input_pin){
  int state     = BUTTONS_NC ? 1 - digitalRead(input_pin) : digitalRead(input_pin);
  int return_value = 0;
  
  //Set return value only on posedge of press
  switch(input_pin) {
    case(C_IN):       return_value = C_high     ? 0 : state; C_high      = state; break;
    case(A_IN):       return_value = A_high     ? 0 : state; A_high      = state; break;
    case(P_IN):       return_value = P_high     ? 0 : state; P_high      = state; break;
    case(CLEAR_IN):   return_value = clear_high ? 0 : state; clear_high  = state; break;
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