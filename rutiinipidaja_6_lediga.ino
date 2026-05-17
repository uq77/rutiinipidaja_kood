#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

int ledNum = 6; //numbers of LEDs

const int greenSensePin[6] = {8, 9, 10, 11, 12, 13}; //pins that read the state of green
const int bluePin[6] = {2, 3, 4, 5, 6, 7}; //pins that control the blue light
int greenState[6] = {0, 0, 0, 0, 0, 0};
int prevGreenState[6] = {0, 0, 0, 0, 0, 0};
int potPin = A0;

bool allRed = true;
bool prevAllRed = false;
bool allGreen = false;
bool prevAllGreen = true;
int activity = 0;
int prevActivity = -1; //impossible value so that it would start with 0

const int debounceDelay = 100;
int lastDebounceTime = 0;
int blueBlinkDelay = 150;

bool completedToday[6] = {0,0,0,0,0,0}; //for each LED marks whether it was completed today or not
bool completedYesterday[6] = {0,0,0,0,0,0}; //saves the value - completedToday
int streak[6] = {0,0,0,0,0,0}; //for each LED shows the streak


void setup() {

  for (int i = 0; i < ledNum; i++){
    pinMode(greenSensePin[i], INPUT);
    pinMode(bluePin[i], OUTPUT);
  }

  Serial.begin(9600);
  lcd.init();
  lcd.clear();
  lcd.backlight();

  for (int i = 0; i < ledNum; i++){
    prevGreenState[i] = LOW;
  }
}

void loop() {
  // assign values to greenState
  for (int j = 0; j < ledNum; j++){
    greenState[j] = digitalRead(greenSensePin[j]);
  }

  int potVal = analogRead(potPin);

  // checks if all LEDs are green, if not then sets allGreen to false
  allGreen = true;
  for (int k = 0; k < ledNum; k++){
    if (greenState[k] == 0){
      allGreen = false;
      break;
    }
  }

  // check if all LEDs are green and previously were not, then blinks LEDs
  if (allGreen && !prevAllGreen){
    blinkAllBlue(3);
  }
  //saves the previous value
  prevAllGreen = allGreen;

  //check if activity was completed, raise streak
  for (int i = 0; i < ledNum; i++){
    if (greenState[i] == HIGH && prevGreenState[i] == LOW && completedToday[i] == false && millis() - lastDebounceTime > debounceDelay){
      streak[i]++;
      completedToday[i] = true;
      completedYesterday[i] = true;
      lastDebounceTime = millis();
    }
    prevGreenState[i] = greenState[i];
  }
  //check if all LEDs are red
  allRed = true;
  for (int i = 0; i < ledNum; i++){
    if (greenState[i] == HIGH){
      allRed = false;
      break;
    }
  }

  //checks if activities were done, if not => streak = 0
  if (allRed && !prevAllRed){
    for (int i = 0; i < ledNum; i++){
      completedYesterday[i] = completedToday[i];
        if (!completedYesterday[i]){
          streak[i] = 0;
        }
      completedToday[i] = false;
    }
  }
  prevAllRed = allRed;

  //map the range bigger so that turning the pot is more controllable
  int biggerRangeVal = map(potVal, 65, 1019, 0, 1840);

  switch (biggerRangeVal){
    case 1501 ... 1800:
      activity = 1;
      for (int i=0; i<ledNum;i++){
        digitalWrite(bluePin[i], LOW);
      }
      digitalWrite(bluePin[0], HIGH);
      break;
    case 1201 ... 1491:
      activity = 2;
      for (int i = 0; i < ledNum; i++){
        digitalWrite(bluePin[i], LOW);
      }
      digitalWrite(bluePin[1], HIGH);
      break;
    case 901 ... 1191:
      activity = 3;
      for (int i = 0; i < ledNum; i++){
        digitalWrite(bluePin[i], LOW);
      }
      digitalWrite(bluePin[2], HIGH); 
      break;
    case 501 ... 891:
      activity = 4;
      for(int i = 0; i < ledNum; i++){
        digitalWrite(bluePin[i], LOW);
      }
      digitalWrite(bluePin[3], HIGH);
      break;
    case 301 ... 491:
      activity = 5;
      for (int i = 0; i < ledNum; i++){
        digitalWrite(bluePin[i], LOW);
      }
      digitalWrite(bluePin[4], HIGH);
      break;
    case 0 ... 291:
      activity = 6;
      for (int i = 0; i < ledNum; i++){
        digitalWrite(bluePin[i], LOW);
      }
      digitalWrite(bluePin[5], HIGH);
      break;
    default: //dead-zone, to eliminate blue light flickering between different leds
      activity = 0;
        for (int i = 0; i < ledNum; i++){
        digitalWrite(bluePin[i], LOW);
      }
      break;
  }

  Serial.println(millis() - lastDebounceTime);

  if (activity != prevActivity){
    updateLcd(activity);
    prevActivity = activity;
  }  
}

void blinkAllBlue(int times){
  for (int i = 0; i < ledNum; i++){
    digitalWrite(bluePin[i], HIGH);
    delay(120);
    digitalWrite(bluePin[i], LOW);
  }
  for (int i = 0; i < times; i++){
    for (int j = 0; j < ledNum; j++){
      digitalWrite(bluePin[j], HIGH);
    }
    delay(blueBlinkDelay);
    for (int k = 0; k < ledNum; k++){
      digitalWrite(bluePin[k], LOW);
    }
    delay(blueBlinkDelay);
  }
}

void updateLcd(int activity){
  switch (activity){
      case 0:
        lcd.home();
        lcd.print("                ");
        lcd.setCursor(0, 1);
        lcd.print("                ");
        break;
      case 1:
        lcd.home();
        lcd.print("Up bf the enemy ");
        lcd.setCursor(0, 1);
        lcd.print("Streak: ");
        lcd.setCursor(9, 1);
        lcd.print(streak[0]);
        break;
      case 2:
        lcd.home();
        lcd.print("Get after it    ");
        lcd.setCursor(0, 1);
        lcd.print("Streak: ");
        lcd.setCursor(9, 1);
        lcd.print(streak[1]);
        break;
      case 3:
        lcd.home();
        lcd.print("Hydrate or die  ");
        lcd.setCursor(0, 1);
        lcd.print("Streak: ");
        lcd.setCursor(9, 1);
        lcd.print(streak[2]);
        break;
      case 4:
        lcd.home();
        lcd.print("Sugarcoated lies");
        lcd.setCursor(0, 1);
        lcd.print("Streak: ");
        lcd.setCursor(9, 1);
        lcd.print(streak[3]);
        break;
      case 5:
        lcd.home();
        lcd.print("Back to the book");
        lcd.setCursor(0, 1);
        lcd.print("Streak: ");
        lcd.setCursor(9, 1);
        lcd.print(streak[4]);
        break;
      case 6:
        lcd.home();
        lcd.print("Gratitude       ");
        lcd.setCursor(0, 1);
        lcd.print("Streak: ");
        lcd.setCursor(9, 1);
        lcd.print(streak[5]);
        break;
  }
}