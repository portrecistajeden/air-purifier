#include <Arduino.h>
#include <Encoder.h>
#include <Bounce2.h>

#define ENCODER1_CLK 8
#define ENCODER1_DT 7

#define ENC_BUTTON_PIN 4

#define FAN_PWM_PIN 10
#define FAN_PWR_RELAY_PIN 2

void getValueFromEncoder(Encoder encoder, int &LED_BRIGHTNESS, int &OLD_POSITION);

Encoder Encoder1(ENCODER1_CLK, ENCODER1_DT);
int ENCODER1_OLD_POSITION = 0;
Bounce2::Button encButton = Bounce2::Button();

int i=0;
int fan_level_ = 0;
int icr, frecuency, duty_cycle;
bool change_fan_value_=false;

void setup()
{
  Serial.begin(9600);
  encButton.attach(ENC_BUTTON_PIN, INPUT_PULLUP);
  encButton.interval(5);
  encButton.setPressedState(LOW);

  pinMode(FAN_PWR_RELAY_PIN, OUTPUT);
  digitalWrite(FAN_PWR_RELAY_PIN, LOW);

  pinMode(FAN_PWM_PIN, OUTPUT);
  uint8_t bit_pos = digitalPinToBitPosition(9);
  // Calculate correct compare buffer register /
  uint16_t timer_cmp_out = ((uint16_t*) (&TCA0.SINGLE.CMP0BUF)) + bit_pos;
  // Configure duty cycle for correct compare channel */
  (timer_cmp_out) = (1000);
  // Enable output on pin 
  TCA0.SINGLE.CTRLB |= (1 << (TCA_SINGLE_CMP0EN_bp + bit_pos));   
  analogWrite(FAN_PWM_PIN, 0); 
  digitalWrite(FAN_PWR_RELAY_PIN, HIGH);                  
}

void loop(){
  if(change_fan_value_){
    getValueFromEncoder(Encoder1, i, ENCODER1_OLD_POSITION);
  }
  encButton.update();
  if (encButton.pressed()){
    change_fan_value_ = !change_fan_value_;
    if(change_fan_value_){
      Serial.println("Let's change values");
      delay(200); 
    }
    else {
      Serial.println("Done changing values");
      analogWrite(FAN_PWM_PIN, fan_level_ *  26); 
    }
  }
  fan_level_ = i/100;
  Serial.println(fan_level_);
}

void getValueFromEncoder(Encoder encoder, int &variable, int &OLD_POSITION)
{
  int NEW_POSITION = encoder.read();
  if (NEW_POSITION < OLD_POSITION && fan_level_<10){
    variable+=25;
  }
  else if (NEW_POSITION > OLD_POSITION && fan_level_ > 0){
    variable-=25;
  }

  OLD_POSITION = NEW_POSITION;
}