#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LED 48
#define I2C_SDA 13
#define I2C_SCL 12
#define I2C_ADDR 0x27

LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

void  led_toggle(int wait_time);                       //Blinky for build testing
void  scanner();                                       //Get I2C Address
void  display_text(char* input_str, int delay_time);   //Display text to 1602 display

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  

  pinMode(LED, OUTPUT);
  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.init();
  lcd.backlight();
}

void loop() {
  display_text("This is not a test", 2000);
  //led_toggle(2000);
  //scanner();
}

void  display_text(char* input_str, int delay_time){
  lcd.setCursor(0,0);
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