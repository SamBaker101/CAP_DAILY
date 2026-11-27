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

void  get_button_press();
void  led_toggle(int wait_time);                       //Blinky for build testing
void  scanner();                                       //Get I2C Address
void  display_text(char* input_str, int delay_time, int line);   //Display text to 1602 display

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
}

void loop() {
  char buffer[100];
  
  get_button_press();
  display_text("ThisIsNotATest", CYCLE_DELAY, 0);

  sprintf(buffer, "%d   %d   %d          ", C_int, A_int, P_int);
  display_text(buffer, CYCLE_DELAY, 1);
  //led_toggle(2000);
  //scanner();
}

void get_button_press(){
  int C_State     = digitalRead(C_IN);
  int A_State     = digitalRead(A_IN);
  int P_State     = digitalRead(P_IN);
  int clear_state = digitalRead(CLEAR_IN);

  C_int += 1-C_State; //NC buttons, remove 1- if NO
  A_int += 1-A_State; //NC buttons, remove 1- if NO
  P_int += 1-P_State; //NC buttons, remove 1- if NO

  if(1 - clear_state == 1){ //NC buttons, remove 1- if NO
    C_int = A_int = P_int = 0;
  }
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