//_____________________________________________________________________________________________
//  INCLUDE LIBRARIES
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>//servo
#include <I2C_RTC.h>//rtc module
//_____________________________________________________________________________________________
//  SET ADDRESSES
static DS3231 RTC;
Adafruit_PWMServoDriver hourHand = Adafruit_PWMServoDriver(0x40);
Adafruit_PWMServoDriver minuteHand = Adafruit_PWMServoDriver(0x41);
#define SERVO_FREQ 50 // Analog servos run at ~50 Hz updates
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
// const int servo_a[12][5] = {
//   {118,225,330,450,550},      //0
//   {118,225,330,440,550},      //1
//   {118,225,320,430,530},      //2
//   {118,215,330,440,550},      //3
//   {118,225,330,440,550},      //4
//   {118,215,310,420,530},      //5
//   {118,215,310,400,525},      //6
//   {118,215,310,410,540},      //7
//   {118,225,330,450,550},      //8
//   {118,215,315,420,550},      //9
//   {118,225,340,450,550},      //10
//   {118,205,305,410,530}       //11
// };

// const int servo_b[12][5] = {
//   {118,230,340,460,570},      //0
//   {118,230,340,450,570},      //1
//   {118,230,350,465,570},      //2
//   {118,234,340,450,560},      //3
//   {118,230,340,460,270},      //4
//   {118,226,335,450,575},      //5
//   {118,225,345,460,580},      //6
//   {118,225,345,460,575},      //7
//   {118,225,345,465,575},      //8
//   {118,225,325,430,560},      //9
//   {118,225,345,465,570},      //10
//   {118,225,345,480,580}       //11
// };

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
  RTC.begin();
  RTC.setHourMode(CLOCK_H12);//12h
  RTC.setTime(8,47,20);//hour,minute,second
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
  hours = RTC.getHours();
  minutes = RTC.getMinutes();
  printNum(hours/10, FIRSTDIGIT);
  printNum(hours%10, SECONDDIGIT);
  printNum(minutes/10, THIRDDIGIT);
  printNum(minutes%10, FOURTHDIGIT);
}


void loop() {
  //_____________________________________________________________________________________________
  //  CHECK FOR TIME CHANGE
  //  AND IF TIME CHANGES, UPDATE TIME
  if(hours != RTC.getHours()){
    hours = RTC.getHours();
    printNum(hours/10, FIRSTDIGIT);
    printNum(hours%10, SECONDDIGIT);
  }
  if(minutes != RTC.getMinutes()){
    minutes = RTC.getMinutes();
    printNum(minutes/10, THIRDDIGIT);
    printNum(minutes%10, FOURTHDIGIT);
  }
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
