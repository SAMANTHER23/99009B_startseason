#ifdef __APPLE__
#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS 1
#include_next <ctype.h>
#endif
#include "vex.h"

// ----------------------------------------------------------------------------
//             helper Functions
// ----------------------------------------------------------------------------

void getWallCup()
{

}

// ----------------------------------------------------------------------------
//             Auton Functions
// ----------------------------------------------------------------------------

//find easier way to set up the bot
void scorePreload(){
//toggle
  toggleMotor.spin(forward, 8, volt);
  wait(790, msec);
  toggleMotor.stop();
  //go to goal
  chassis.turn(30, 6);//issue may be cause when turning-->when not correct angle it will try to recorrect itself so when the wall is there it hits/\.
  liftMotor.spin(forward, 8, volt);
  wait(330, msec);//may be cause of issue, but when the pause happened, it was longer and lift was down.
  liftMotor.stop(hold);
  chassis.drive(22, 6);
  //put pin in
  liftMotor.spin(reverse, 7, volt);
  wait(400, msec);
  //go back and release pin
  liftMotor.stop(coast);
  wait(300, msec);
  liftMotor.stop(hold);
  grabberMotor.spin(forward, 4, volt);
  chassis.drive(-4, 4);
  grabberMotor.stop();
  
}

void left_auton(){ 
  chassis.setHeading(90);
  //toggle
  toggleMotor.spin(forward, 8, volt);//rememeber to test w/ the pins and cups on field.
  wait(790, msec);
  toggleMotor.stop();
  //drive to goal
  chassis.drive(-18, 6);
  chassis.turn(180, 6);
  liftMotor.spin(forward, 8, volt);
  wait(350, msec);
  liftMotor.stop(hold);
  chassis.drive(5, 4);
  //score
  liftMotor.spin(reverse, 6, volt);
  wait(450, msec);
  liftMotor.stop(coast);
  wait(200, msec);
  liftMotor.stop(hold);
  grabberMotor.spin(forward, 4, volt); 
  chassis.drive(-5, 3);
  grabberMotor.stop();

}

void right_auton(){ 
  chassis.setHeading(0);
  scorePreload();
  //start getting extra pin+cup
  chassis.drive(-8);
  chassis.turn(63);//need to think->what if the beginning position is not perfect? 
  //since it is a certain degree it should be fine, but is setup is wrong and preload scores the pin, then it will be off. so maybe make it a little more flexible.
  //go to pincup 
  chassis.drive(20);
  liftMotor.spin(reverse, 10, volt);
  wait(90, msec);
  liftMotor.stop(coast);
  //pickup pincup
  grabberMotor.spin(reverse, 6, volt);
  chassis.drive(10, 2);
  //align with goal
  wait(30, msec);
  chassis.drive(10);
  grabberMotor.stop();
  chassis.turn(-90);
  //drive towards goal
  liftMotor.spin(forward, 10, volt);
  wait(450, msec);
  liftMotor.stop(hold);
  chassis.drive(18);
  //quickly drop and pull back from goal
  wait(100, msec);
  liftMotor.spin(reverse, 6, volt);//may need to be slower...
   wait(200, msec);//cannot be 100 because it will be too fast.
  liftMotor.stop(coast);
  wait(100, msec);//should be good from here.
  chassis.drive(-5);

}

void right_again(){
  chassis.setHeading(0);
  scorePreload();
}



void skills(){
  chassis.setHeading(0);
  chassis.drive(20, 6);
}



// Runs the selected autonomous routine.
void runAutonItem() {
  switch (currentAutonSelection) {
  case 0:
   left_auton();
    break;  
  case 1:
    right_auton();
    break;  
  case 2:
    skills();
    break;
  case 3:
    right_again();
    break;
  }
}

// The names of the autonomous routines to be displayed in the menu.
char const * autonMenuText[] = {
  "Left",
  "Right",
  "Skills",
  "right no extra"
};



// ----------------------------------------------------------------------------
//                 Menu Display
// ----------------------------------------------------------------------------
int autonNum;                         // Total number of autons, automatically calculated based on the size of the autonMenuText array.
int currentAutonSelection = 0;        // Current auton selection.
bool autonTestMode = false;           // Indicates if in test mode.
bool exitAutonMenu = false;           // Flag to exit the autonomous menu.
bool endGameTimerEnabled = false;      // Flag to indicate if endgame timer is enabled.
const int END_GAME_SECONDS = 85;      // Endgame reminder starts at 85 seconds.

// This function is called when the autonomous period starts.
void autonomous(void) {
  // Exits the autonomous menu.
  exitAutonMenu = true;
  endGameTimerEnabled = true;

  additionalSetupAuton();

  // Runs the selected autonomous routine.
  runAutonItem();
}

int teamColor = 0; // 0: off, 1: red, 2: blue
void changeTeamColor() {
//  if (!autonTestMode) return; //uncomment the line of code for the final code in case accidentally press button
  controller1.rumble("-");
  teamColor = (teamColor + 1) % 3;
  if (teamColor == 0) printControllerScreen("No color selected");
  else if (teamColor == 1) printControllerScreen("Team red");
  else if (teamColor == 2) printControllerScreen("Team blue");
  showMotorTemperature();
}

// Prints the selected autonomous routine to the Brain and Controller screens.
void printMenuItem() {
  // Clears the Brain screen.
  if (teamColor == 1) 
  {
    Brain.Screen.clearScreen(color::red);
  }
  else if (teamColor == 2) 
  {
    Brain.Screen.clearScreen(color::blue);
  }
  else
  {
    Brain.Screen.clearScreen(color::black);
  }
  // Sets the cursor to the second row, second column.
  Brain.Screen.setCursor(2, 2);
  currentAutonSelection = currentAutonSelection % autonNum;

  // Prints the selected autonomous routine name.
  Brain.Screen.print("%s", autonMenuText[currentAutonSelection]);
  printControllerScreen(autonMenuText[currentAutonSelection]);
}

// Displays the autonomous menu on the Brain screen.
void showAutonMenu() {
  autonNum = sizeof(autonMenuText) / sizeof(autonMenuText[0]);

  Brain.Screen.setFont(mono40);
  printMenuItem();

  // This loop runs until the autonomous menu is exited.
  while (!exitAutonMenu) {
    if (Brain.Screen.pressing()) {
      // Waits until the finger is lifted from the screen.
      while (Brain.Screen.pressing()) {
        wait(20, msec);
      }

      if (Brain.Screen.yPosition() < 120)
      {
        // Cycles through the autonomous routines.
        currentAutonSelection = (currentAutonSelection + 1) % autonNum;
        controller1.rumble(".");
      }
      else 
      {
        changeTeamColor();
      }
      printMenuItem();
    }
    // This wait prevents the loop from using too much CPU time.
    wait(50, msec);
  }
  Brain.Screen.setFont(mono20);
}

// This function is a thread that runs in the background to remind the driver of the end game.
void endgameTimer() {
  // Waits until the end game starts.
  while (Brain.Timer.time(sec) < END_GAME_SECONDS) {
    wait(500, msec);
  }
  if (endGameTimerEnabled)
  {
    printControllerScreen("end game");
    controller1.rumble("-");
  }

  // Checks motor health every 60 seconds during drive practice.
  while(true)
  {
    wait(60, seconds);
   // if (!autonTestMode) checkMotors(NUMBER_OF_MOTORS);
  }
}

void exitAuton()
{
  exitAutonMenu = true;
    // Clears the Brain timer.
  Brain.Timer.clear();
    // Starts the end game timer thread.
  thread endgameTimer_thread = thread(endgameTimer);
}

bool setupinertialSensor() {
  wait(100, msec);
  if (!chassis.inertialSensor.installed()) {
    printControllerScreen("inertial failure", true);
    return false;  
  }

  chassis.inertialSensor.calibrate(3);
  // Waits until the inertial sensor is calibrated.
  while (chassis.inertialSensor.isCalibrating()) {
    wait(100, msec);
  }
  // Rumbles the controller to indicate that the inertial sensor is calibrated.
  printControllerScreen("gyro calibrated");
  controller1.rumble(".");

  chassis.setGyroScale(INERTIAL_SCALE);
  return true;
}

void loadConfigParameters()
{
  // Load parameters from the SD card.
  if (Brain.SDcard.isInserted()) {
    if (Brain.SDcard.exists("parameters.txt")) {  
      // Open the file for reading.
      uint8_t  myReadBuffer[1000];  
      Brain.SDcard.loadfile("parameters.txt", myReadBuffer, sizeof(myReadBuffer));
      wait(0.5, seconds);

      char line_buffer[256];
      char* buffer_ptr = (char*)myReadBuffer;
      char* line_end;

      // Process the buffer line by line.
      while ((line_end = strchr(buffer_ptr, '\n')) != nullptr) {
          // Copy the current line into the line_buffer.
          int line_len = line_end - buffer_ptr;
          strncpy(line_buffer, buffer_ptr, line_len);
          line_buffer[line_len] = '\0';

          // Find the position of the '=' character.
          char* equals_sign = strchr(line_buffer, '=');
          if (equals_sign != nullptr) {
              // Null-terminate the key part of the string.
              *equals_sign = '\0';
              
              // Extract the key and value strings.
              char* key = trim_whitespace(line_buffer);
              char* value_str = trim_whitespace(equals_sign + 1);

              // Check if the line is for 'auton' or 'drive_mode'.
              if (strcmp(key, "auton") == 0) {
                  currentAutonSelection = atoi(value_str);
              } else if (strcmp(key, "drive_mode") == 0) {
                  drive_mode = atoi(value_str);
              }
              else if (strcmp(key, "color_sort") == 0) {
                  teamColor = atoi(value_str);
                  if(teamColor!=0) printControllerScreen(teamColor==1?"team red":"team blue");
                  wait(0.5, seconds);
              }
          }
          
          // Move the pointer to the start of the next line.
          buffer_ptr = line_end + 1;
      }
    }
  }
}

void saveConfigParameters()
{
  // Save parameters to the SD card.
  if (Brain.SDcard.isInserted()) {    
    // Create the parameter string with current values.
    char parameter_buffer[256];
    sprintf(parameter_buffer, "auton = %d\ndrive_mode = %d\ncolor_sort = %d\n", currentAutonSelection, drive_mode, teamColor);
    
    // Save the parameters to the SD card.
    int32_t result = Brain.SDcard.savefile("parameters.txt", (uint8_t*)parameter_buffer, strlen(parameter_buffer));
    
    if (result < 0) {
      printControllerScreen("save failed");
    }
    wait(0.5, seconds);
  } 
} 

// This function is called before the autonomous period starts.
void pre_auton() {
  // Sets up the inertial sensor.
  bool inertialSensorSetupSuccess = setupinertialSensor();

  bool motorsSetupSuccess = true;
  // Checks the motors.
  motorsSetupSuccess = checkMotors(NUMBER_OF_MOTORS);
  // Set the parameters for the chassis.
  setChassisDefaults();
  // Load parameters from the SD card.
  if (drive_mode >= 0) loadConfigParameters();
  // Shows the autonomous menu.
  if(inertialSensorSetupSuccess && motorsSetupSuccess) 
  {
    showAutonMenu();
    registerAutonTestButtons();
  }
}

// ----------------------------------------------------------------------------
//                 For Testing Autonomous and Configuration
// ----------------------------------------------------------------------------

void autonTestButtonCheck()
{
    // Enter auton test mode if Button A is held down within 5 seconds of driver control.
  while (Brain.Timer.time(sec) < 5 && !autonTestMode) {
    if (controller1.ButtonA.pressing())
    {
      wait(500, msec);
      if (controller1.ButtonA.pressing())
      {
        controller1.rumble("-");
        printControllerScreen("Test mode: ON");
        waitUntil(!controller1.ButtonA.pressing());
        showAutonMenu();
        autonTestMode = true;
        wait(1, seconds);
        break;
      }
    }
    wait(50, msec);
  }
  while(true)
  {
    if (autonTestMode) 
    {
      if(controller1.ButtonRight.pressing())
      {
        waitUntil(!controller1.ButtonRight.pressing());
        controller1.rumble(".");
        // Scroll through the auton menu.
        currentAutonSelection = (currentAutonSelection + 1) % autonNum;
        saveConfigParameters();
        showAutonMenu();
      }
      if(controller1.ButtonA.pressing() && drive_mode >=0)
      {
        waitUntil(!controller1.ButtonA.pressing());
        // Run the selected autonomous routine for testing and display the run time.
        controller1.rumble(".");
        double t1 = Brain.Timer.time(sec);
        runAutonItem(); 
        double t2 = Brain.Timer.time(sec);
        char timeMsg[30];
        sprintf(timeMsg, "run time: %.1f", t2-t1);
        printControllerScreen(timeMsg);
        chassis.stop(coast);
      }
    } 
    wait(100, msec);
  }
}

// Check the controller button press for autonomous testing.
void registerAutonTestButtons()
{
  if (!endGameTimerEnabled)
  {
    thread autonTestButtonThread = thread(autonTestButtonCheck);
  }
}



