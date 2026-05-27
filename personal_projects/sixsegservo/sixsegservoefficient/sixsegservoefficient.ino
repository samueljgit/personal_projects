//_____________________________________________________________________________________________
//  INCLUDE LIBRARIES
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>//servo
#include <RTClib.h>//adafruit rtc module
#include <avr/sleep.h> //to use sleep mode on arduino
//_____________________________________________________________________________________________
//  SET ADDRESSES
RTC_DS3231 rtc; // instantiation using Adafruit library
Adafruit_PWMServoDriver hourHand = Adafruit_PWMServoDriver(0x40);
Adafruit_PWMServoDriver minuteHand = Adafruit_PWMServoDriver(0x41);
#define SERVO_FREQ 50 // Analog servos run at ~50 Hz updates
//______________________________________________________________________________________
//  SET UP ALARM PIN AND VARIABLES AND OE_PIN
//  - - - - - - - - - - - - - -
// The Arduino pin connected to the SQW pin on the DS3231
#define WAKE_PIN 2
#define OE_PIN 3
//  This needs to be volatile so the compiler doesn't over-simplify
//  this variable depends on the input from WAKE_PIN
volatile bool alarmFired = false;
//_____________________________________________________________________________________________
// SET CONSTANTS
const int FIRSTDIGIT = 0;
const int SECONDDIGIT = 6;
const int THIRDDIGIT = 12;
const int FOURTHDIGIT = 18;

const int MIN = 0;
const int MIDMIN = 1;
const int MID = 2;
const int MIDMAX = 3;
const int MAX = 4;
//_____________________________________________________________________________________________
// SERVO ADJUSTMENT MATRICES

const int servo_a[12][5] = {
  {110,216,328,450,548},      //0 DONE
  {122,210,328,442,543},      //1 DONE
  {140,240,346,454,555},      //2 DONE
  {120,219,330,442,552},      //3 DONE
  {126,225,337,453,562},      //4 DONE
  {118,215,312,420,537},      //5 DONE
  {117,214,308,400,523},      //6 DONE
  {122,215,317,420,556},      //7 DONE
  {107,215,325,445,547},      //8 DONE
  {120,216,320,425,557},      //9 DONE
  {130,233,347,457,560},      //10 DONE
  {118,207,310,415,545}       //11 DONE
};

const int servo_b[12][5] = {
  {111,215,332,460,565},      //0 DONE
  {140,250,365,483,598},      //1 DONE
  {121,230,352,472,580},      //2 DONE
  {120,234,350,460,570},      //3 DONE
  {114,232,343,463,579},      //4 DONE
  {106,214,323,445,561},      //5 DONE
  {125,235,360,475,590},      //6 DONE
  {141,245,370,485,598},      //7 DONE
  {119,228,344,468,581},      //8 DONE
  {122,225,328,436,573},      //9 DONE
  {121,225,351,467,577},      //10 DONEISH
  {102,212,330,470,569}       //11 DONE
};

//_____________________________________________________________________________________________
//  set global variables
int hours;
int minutes;
//_____________________________________________________________________________________________

void setup() {

  //_____________________________________________________________________________________________
  // START RTC MODULE
  if (!rtc.begin()) {
    while (1) delay(10);
  }
  
  // If the clock lost power, set it to compilation time
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  //______________________________________________________________________________________
  // SET UP RTC AND ALARMS

  // Power saving and pin setup
  rtc.disable32K();                 // Disable the 32kHz pin to save power
  rtc.writeSqwPinMode(DS3231_OFF);  // Stop normal oscillating, set to interrupt mode
  pinMode(WAKE_PIN, INPUT_PULLUP);
  pinMode(OE_PIN, OUTPUT);
  digitalWrite(OE_PIN, LOW);

  // clear previous alarms
  rtc.clearAlarm(1);
  rtc.clearAlarm(2);
  rtc.disableAlarm(2); // We only need Alarm 1

  // Set Alarm1 to trigger every minute
  rtc.setAlarm1(DateTime(2000, 1, 1, 0, 0, 0), DS3231_A1_Second);
  //_____________________________________________________________________________________________
  // START SERVO CONTROLLER 1
  hourHand.begin();
  hourHand.setOscillatorFrequency(27000000);
  hourHand.setPWMFreq(SERVO_FREQ);  // Analog servos run at ~50 Hz updates
  //_____________________________________________________________________________________________
  // START SERVO CONTROLLER 2
  minuteHand.begin();
  minuteHand.setOscillatorFrequency(27000000);
  minuteHand.setPWMFreq(SERVO_FREQ);  // Analog servos run at ~50 Hz updates
  //_____________________________________________________________________________________________
  // GRAB AND DISPLAY INITIAL DATA FROM RTC
  delay(10); 
  
  // Fetch time object from Adafruit library
  DateTime current_time = rtc.now();
  
  // Calculate 12-hour format manually
  hours = current_time.hour() % 12;
  if (hours == 0) {
    hours = 12;
  }
  minutes = current_time.minute();

  printNum(hours/10, FIRSTDIGIT);
  printNum(hours%10, SECONDDIGIT);
  printNum(minutes/10, THIRDDIGIT);
  printNum(minutes%10, FOURTHDIGIT);
}


void loop() {
  //______________________________________________________________________________________
  // 1. GO TO SLEEP UNTIL ARDUINO IS WOKEN UP
  goToSleep();

  
  // --- ARDUINO WAKES UP HERE ---


  //______________________________________________________________________________________
  // 2. CHECK IF WAKE-UP WAS FROM ALARM.
  if(alarmFired){
    alarmFired = false; // Reset the flag immediately

    //_____________________________________________________________________________________________
    //  PERFORM AWAKE TASK
    //_____________________________________________________________________________________________
    //  UPDATE TIME
    DateTime current_time = rtc.now();
    
    int currentHour = current_time.hour() % 12;
    if (currentHour == 0) {
      currentHour = 12;
    }
    int currentMinute = current_time.minute();

    if(hours != currentHour){
      hours = currentHour;
      printNum(hours/10, FIRSTDIGIT);
      printNum(hours%10, SECONDDIGIT);
    }
    if(minutes != currentMinute){
      minutes = currentMinute;
      printNum(minutes/10, THIRDDIGIT);
      printNum(minutes%10, FOURTHDIGIT);
    }

    rtc.clearAlarm(1);
    
  }

  delay(100); // Small pause to prevent overloading the I2C line
  //_____________________________________________________________________________________________
}


//_____________________________________________________________________________________________
//  PRINTNUM FUNCTION
//  WHEN CALLED, 
//  1: THE NUMBER AND LOCATION ARE SENT TO THE FUNCTION
//  2: DIGIT[6] IS FILLED WITH DATA TO HOLD THE NUMBER
//  3: DIGIT[6] IS THEN PRINTED IN ITS PROPER LOCATION
//_____________________________________________________________________________________________
//  1: PRINTNUM RECEIVES NUMBER AND LOCATION
void printNum(int number, int location){
  //_____________________________________________________________________________________________
  // 2: NUMBER IS USED TO STORE POSITION INFO TO DIGIT[6] 
  int digit[6];
  if (number == 0){             // 0
    digit[0] = MIN;
    digit[1] = MID;
    digit[2] = MIN;
    digit[3] = MIN;
    digit[4] = MID;
    digit[5] = MIN;
  }

  if (number == 1){           // 1
    digit[0] = MAX;
    digit[1] = MIDMAX;
    digit[2] = MIDMAX;
    digit[3] = MIN;
    digit[4] = MIN;
    digit[5] = MIN;
  }

  if (number == 2){             // 2
    digit[0] = MID;
    digit[1] = MAX;
    digit[2] = MIN;
    digit[3] = MID;
    digit[4] = MID;
    digit[5] = MID;
  }

  if (number == 3){             // 3
    digit[0] = MID;
    digit[1] = MAX;
    digit[2] = MID;
    digit[3] = MAX;
    digit[4] = MID;
    digit[5] = MID;
  }

  if (number == 4){             // 4
    digit[0] = MIN;
    digit[1] = MAX;
    digit[2] = MID;
    digit[3] = MAX;
    digit[4] = MIN;
    digit[5] = MIN;
  }

  if (number == 5){            // 5
    digit[0] = MIN;
    digit[1] = MID;
    digit[2] = MID;
    digit[3] = MAX;
    digit[4] = MID;
    digit[5] = MID;
  } 

  if (number == 6){             // 6
    digit[0] = MIN;
    digit[1] = MID;
    digit[2] = MID;
    digit[3] = MAX;
    digit[4] = MAX;
    digit[5] = MID;
  }

  if (number == 7){             // 7
    digit[0] = MID;
    digit[1] = MAX;
    digit[2] = MAX;
    digit[3] = MAX;
    digit[4] = MIN;
    digit[5] = MIN;
  }

  if (number == 8){             // 8
    digit[0] = MIN;
    digit[1] = MID;
    digit[2] = MIDMAX;
    digit[3] = MIDMAX;
    digit[4] = MID;
    digit[5] = MIN;
  }

  if (number == 9){           // 9
    digit[0] = MIN;
    digit[1] = MID;
    digit[2] = MID;
    digit[3] = MIN;
    digit[4] = MID;
    digit[5] = MIN;
  }
  //_____________________________________________________________________________________________
  //  3: DIGIT[6] IS PRINTED IN THE REQUESTED LOCATION
  //_____________________________________________________________________________________________
  //  CHECK WHICH SERVO CONTROLLER DIGIT IS ON
  //_____________________________________________________________________________________________
  //  FIRSTDIGIT AND SECONDDIGIT ARE ON CONTROLLER 1
  if (location == FIRSTDIGIT || location == SECONDDIGIT){
    //         == (0)                    == (6)
    //_____________________________________________________________________________________________
    //  UPDATE ALL 6 SERVOS FROM SERVONUM TO SERVONUM + 6
    //  SERVONUM IS THE LOCATION OF THE FIRST SERVO IN THE DIGIT
    for (int servoNum = location, iteration = 0; servoNum<location+6; servoNum++){
      hourHand.setPWM(servoNum, 0, servo_a[servoNum][digit[iteration]]);
      iteration++;
      delay(200);
    }
  }
  //_____________________________________________________________________________________________
  //  THIRDDIGIT AND FOURTHDIGIT ARE ON CONTROLLER 2
  if (location == THIRDDIGIT || location == FOURTHDIGIT){
    //         == (12)                   == (18)
    //_____________________________________________________________________________________________
    //  UPDATE ALL 6 SERVOS FROM SERVONUM TO SERVONUM + 6
    //  SERVONUM IS THE LOCATION OF THE FIRST SERVO IN THE DIGIT
    for(int servoNum = location-12, iteration = 0; servoNum<location-6; servoNum++){
      minuteHand.setPWM(servoNum, 0, servo_b[servoNum][digit[iteration]]);
      iteration++;
      delay(200);
    }
  }
}

// Function to handle the safe shutdown and wake-up
void goToSleep() {

  // ACTIVATE OE_PIN TO TURN OFF SERVOS BEFORE ENTERING SLEEP MODE  
  digitalWrite(OE_PIN, HIGH);
  delay(10);

  hourHand.sleep();
  minuteHand.sleep();

  sleep_enable();
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);

  // Attach the interrupt to listen for the RTC just before sleeping
  attachInterrupt(digitalPinToInterrupt(WAKE_PIN), onAlarm, FALLING);

  // This command puts the Arduino to sleep
  sleep_cpu();

  // --- THE CPU PAUSES HERE ---
  // When the SQW pin drops to 0V, the onAlarm() function runs, and then the code resumes here.

  sleep_disable();
  
  // Detach the interrupt immediately so electrical noise doesn't trigger it while we are working
  detachInterrupt(digitalPinToInterrupt(WAKE_PIN));
  
  hourHand.wakeup();
  minuteHand.wakeup();
  delay(5);

  digitalWrite(OE_PIN, LOW);
}

// The Interrupt Service Routine (ISR)
// Keep this as short as possible! Never put Serial.print() or delay() in here.
void onAlarm() {
  alarmFired = true;
}

