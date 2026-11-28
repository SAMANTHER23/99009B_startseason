#pragma once
using namespace vex;

#define blue3inch_robot // you can define multiple robots with different motor configs

#ifdef blue3inch_robot
#define LEFT_PORT1 11//top to bottom
#define LEFT_PORT2 12
#define LEFT_PORT3 -13
#define RIGHT_PORT1 -20
#define RIGHT_PORT2 -19
#define RIGHT_PORT3 18
#define INERTIAL_PORT PORT16
const int INERTIAL_SCALE = 360;
const float WHEEL_DIAMETER = 2.75;
const float GEAR_RATIO = 1.0/3.0;

#define TOGGLE_PORT 3
#define GRABBER_PORT 17
#define LIFT_PORT1 2
#define LIFT_PORT2 -7
const int NUMBER_OF_MOTORS = 10;  // total number of motors on the robot used to check for motor health
const int DRIVE_MODE = 1; // double arcade   
const float DRIVE_FACTOR = 5/6.0;  // used for arcade drive to scale down the speed when the robot is going fast, to make it easier to control
const float LIFT_FACTOR = 1000;  // the max lift position in degrees, used to scale down the drive speed when lift is up
#endif


#ifdef fourMotor_robot
#endif

extern motor_group liftMotor;
extern motor grabberMotor;
extern motor toggleMotor;

// ------------------------------------------------------------------------
//              Standard setup
// ------------------------------------------------------------------------

// A global instance of the brain used for printing to the V5 Brain screen.
extern brain Brain;
extern controller controller1;
// Forward declaration of the Drive class.
class Drivetrain;
// A global instance of the Drive class.
extern Drivetrain chassis;
extern int drive_mode;


void additionalSetupDriver();
void additionalSetupAuton();
void setChassisDefaults();
void quickTestCode();
void changeDriveMode();
void usercontrol();

void setupButtonMapping();

