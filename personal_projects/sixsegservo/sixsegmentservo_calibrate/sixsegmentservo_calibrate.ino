//_____________________________________________________________________________________________
//  INCLUDE LIBRARIES
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>//servo
//_____________________________________________________________________________________________
//  SET ADDRESSES
Adafruit_PWMServoDriver hourHand = Adafruit_PWMServoDriver(0x40);
Adafruit_PWMServoDriver minuteHand = Adafruit_PWMServoDriver(0x41);
#define SERVO_FREQ 50 // Analog servos run at ~50 Hz updates
//_____________________________________________________________________________________________
// SET CONSTANTS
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

void setup() {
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
  for (int servoNum = 0; servoNum < 12; servoNum++){
    hourHand.setPWM(servoNum, 0, servo_a[servoNum][0]);
    minuteHand.setPWM(servoNum, 0, servo_b[servoNum][0]);
    delay (100);
  }
  delay(10); 
}


void loop() {
  static int servoNum = 11;
  minuteHand.setPWM(servoNum, 0, servo_b[servoNum][0]);
  for (int position = 0; position < 5; position++){
    minuteHand.setPWM(servoNum, 0, servo_b[servoNum][position]);
    delay (1500);
  }
    for (int position = 4; position >= 0; position--){
    minuteHand.setPWM(servoNum, 0, servo_b[servoNum][position]);
    delay (1500);
  }

  // for (int servoNum = 0; servoNum < 12; servoNum++){
  //   hourHand.setPWM(servoNum, 0, servo_a[servoNum][0]);
  //   minuteHand.setPWM(servoNum, 0, servo_b[servoNum][0]);
  //   delay (500);
  // }
  // delay (5000);
  //   for (int servoNum = 0; servoNum < 12; servoNum++){
  //   hourHand.setPWM(servoNum, 0, servo_a[servoNum][2]);
  //   minuteHand.setPWM(servoNum, 0, servo_b[servoNum][2]);
  //   delay (500);
  // }
}