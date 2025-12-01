#include <Arduino.h>
// RGB LED pin (works on any pin for built-in RGB on ESP32-S3)
#define RGB_LED_PIN 48

const int MAIN_BTN = 5;
bool changeMainBtnCurrent = false;
bool mainBtnPrev = LOW;
bool mainBtnCurrent = LOW;
const int DATA_LED = 7;
typedef void (*ButtonPressHandler) (void);

boolean debounce(boolean, int);
void checkButton(const int,  bool &, bool &, ButtonPressHandler);
void checkChangeMainButton();
void trackButtonPress();

int counter = 0;
bool flashIsOn = false;

void setup() {
 
  Serial.begin(115200);
  Serial.println("=================================");
  
  Serial.println("Get ready to party! 🎉");
   // the debounce wasn't working properly because
   // I had MAIN_BTN set as INPUT but not INPUT_PULLDOWN
   // INPUT_PULLDOWN makes debounce work perfectly 
   pinMode(MAIN_BTN, INPUT_PULLDOWN);
   pinMode(DATA_LED, OUTPUT);
}

void loop() {
  checkButton(MAIN_BTN,mainBtnPrev,mainBtnCurrent,checkChangeMainButton);
}

void checkChangeMainButton(){
  if (mainBtnPrev == LOW && mainBtnCurrent == HIGH){
    flashIsOn = !flashIsOn;
  }
 
  mainBtnPrev = mainBtnCurrent;
  if (flashIsOn){
    analogWrite(DATA_LED, 255);
    trackButtonPress();
  }
  else{
    analogWrite(DATA_LED, 0);
    trackButtonPress();
  }
}

void trackButtonPress(){
  counter++;
    Serial.printf("*** Debounced...%d\n", counter);
}

void checkButton(const int BUTTON,  bool &last, bool &current, ButtonPressHandler handler ){
  
  current = debounce(last, BUTTON);              // Read debounced state
  
  if (last == LOW && current == HIGH)    // If it was pressed…
  {
    // This runs the code that we want to happen 
    // when the user presses the button.  The function ptr 
    // allows us to do different types of work
     handler();
  }
  last = current;                        // Reset button value
}

boolean debounce(boolean last, int button)
{
 boolean current = digitalRead(button);    // Read the button state
 if (last != current)                      // If it's different…
 {
  delay(5);                                // Wait 5ms -- thought delay mattered but it didn't (see INPUT_PULLDOWN note)
  current = digitalRead(button);           // Read it again
 }
 return current;                           // Return the current value
}
