#include "vex.h"
using namespace vex;
brain Brain;
controller controller1 = controller(primary);

// ------------------------------------------------------------------------
//              helper functions
// ------------------------------------------------------------------------

void moveLift(int voltage)
{
  liftMotor.spin(forward, voltage, volt);
  if (voltage == 0) 
  {
    liftMotor.stop(hold);
  }
}
//im just avpoinding work lmao lowkery 
void showLiftPosition() {
  int p = liftMotor.position(degrees);
  char msg[30];
  sprintf(msg, "lift position: %d", p);
  printControllerScreen(msg);
}

void resetLift() {
  liftMotor.setPosition(0, degrees);
  liftMotor.stop(coast);
}



// ------------------------------------------------------------------------
//              Button controls
// ------------------------------------------------------------------------

void buttonUpAction() {
  moveLift(10);
  waitUntil(!controller1.ButtonUp.pressing());
  moveLift(0);
  showLiftPosition();
}

void buttonDownAction() {
  moveLift(-5);
  waitUntil(!controller1.ButtonDown.pressing());
  moveLift(0);
  showLiftPosition();
}

void buttonR2Action() {
  toggleMotor.spin(forward, 8, volt);
  wait(160, msec);
  toggleMotor.stop();
}


void buttonL1Action (){
  // toggle claw open/close
  grabberMotor.spin(reverse, 11, volt);
  waitUntil(!controller1.ButtonL1.pressing());
  grabberMotor.stop();
  // or running grabber intake/outtake
}

void buttonL2Action (){
  grabberMotor.spin(forward, 3, volt);
  waitUntil(!controller1.ButtonL2.pressing());
  grabberMotor.stop();
}

void buttonR1Action (){
  toggleMotor.spin(forward, 8, volt);
  waitUntil(!controller1.ButtonR1.pressing());
  toggleMotor.stop();
  }

bool drivetrainBrakeOn = false;
void buttonBAction (){
  drivetrainBrakeOn = !drivetrainBrakeOn;
  if (drivetrainBrakeOn == true){
    chassis.stop(hold);
  }
  else {
    chassis.stop(coast);
  }
}

void setupButtonMapping() {

  controller1.ButtonUp.pressed(buttonUpAction);
  controller1.ButtonDown.pressed(buttonDownAction);
  controller1.ButtonLeft.pressed(resetLift);

  controller1.ButtonL1.pressed(buttonL1Action);
  controller1.ButtonL2.pressed(buttonL2Action);
  controller1.ButtonR1.pressed(buttonR1Action);
  controller1.ButtonR2.pressed(buttonR2Action);

  controller1.ButtonA.pressed(quickTestCode);
  controller1.ButtonB.pressed(buttonBAction);
//  controller1.ButtonX.pressed(changeDriveMode);
}

void additionalSetupAuton() {// does action right when auton starts for all autons
}

void additionalSetupDriver() {// does action right when driver starts
}


// ------------------------------------------------------------------------
//               Robot configuration
// ------------------------------------------------------------------------

motor leftMotor1 = motor(numberToPort(LEFT_PORT1), ratio6_1, port_true(LEFT_PORT1));
motor leftMotor2 = motor(numberToPort(LEFT_PORT2), ratio6_1, port_true(LEFT_PORT2));
motor leftMotor3 = motor(numberToPort(LEFT_PORT3), ratio18_1, port_true(LEFT_PORT3));

motor rightMotor1 = motor(numberToPort(RIGHT_PORT1), ratio6_1, port_true(RIGHT_PORT1));
motor rightMotor2 = motor(numberToPort(RIGHT_PORT2), ratio6_1, port_true(RIGHT_PORT2));
motor rightMotor3 = motor(numberToPort(RIGHT_PORT3), ratio18_1, port_true(RIGHT_PORT3));


//uses middle motor encoder for position bc first one is 5.5 watt
Drivetrain chassis(
  //Left Motors:
  motor_group(leftMotor2, leftMotor1, leftMotor3),
  //Right Motors:
  motor_group(rightMotor2, rightMotor1, rightMotor3),
  //Inertial Sensor:
  inertial(INERTIAL_PORT)
);


// ------------------------------------------------------------------------
//        Other subsystems: motors, sensors and helper functions definition
// ------------------------------------------------------------------------
motor grabberMotor = motor(numberToPort(GRABBER_PORT), ratio18_1, port_true(GRABBER_PORT));
motor liftMotor1 = motor(numberToPort(LIFT_PORT1), ratio36_1, port_true(LIFT_PORT1));
motor liftMotor2 = motor(numberToPort(LIFT_PORT2), ratio36_1, port_true(LIFT_PORT2));
motor_group liftMotor = motor_group(liftMotor1, liftMotor2);
motor toggleMotor = motor(numberToPort(TOGGLE_PORT), ratio18_1, port_true(TOGGLE_PORT));

void setChassisDefaults()
{
  // Set drivetrain parameters if needed: state of drivetrain, defult wheel parameter, pid parameters, etc.
  chassis.setWheelSettings( WHEEL_DIAMETER, GEAR_RATIO);
 // chassis.setDistanceSensors(1, distance(FRONT_DISTANCE_PORT));
 // chassis.setDistanceSensors(3, distance(BACK_DISTANCE_PORT));
}

// ------------------------------------------------------------------------
//             Drive mode 
// ------------------------------------------------------------------------
// 0: double arcade drive, 1: single aracde, 2: tank drive
// -1: mecanum drive
int drive_mode = DRIVE_MODE;
void changeDriveMode(){
  controller1.rumble("-");
  drive_mode = (drive_mode +1)%3;
    switch (drive_mode) {
    case 0:
      printControllerScreen("Single Arcade");
      break;
    case 1:
      printControllerScreen("Double Arcade");
      break;
    case 2:
      printControllerScreen("Tank Drive");
      break;
    }
    saveConfigParameters();
  showMotorTemperature();
}


// This is the user control function.
// It is called when the driver control period starts.
void usercontrol(void) {
  // Exits the autonomous menu.
  exitAuton();
  additionalSetupDriver();

  double throttle;
  double turn;
  double leftSpeed, rightSpeed;
  double currentSpeedPercentage;

  // This loop runs forever, controlling the robot during the driver control period.
  while (1) {
    float speedAdjust = 1- liftMotor.position(deg) / LIFT_FACTOR;
    if (speedAdjust > 1) speedAdjust = 1;
    if (speedAdjust < 0.3) speedAdjust = 0.3;
    switch (drive_mode) {  
    case 1: // double arcade
      throttle = controller1.Axis2.position() * speedAdjust;
      turn = controller1.Axis4.position() * sqrt(speedAdjust);
      currentSpeedPercentage = fabs(chassis.getVelocity());
      if (currentSpeedPercentage > 60) throttle = throttle*DRIVE_FACTOR;
      chassis.controlArcade(throttle, turn);
      break;
    case 0: // single arcade
      throttle = controller1.Axis3.position() * speedAdjust;
      turn = controller1.Axis4.position() * sqrt(speedAdjust);
      currentSpeedPercentage = fabs(chassis.getVelocity());
      if (currentSpeedPercentage > 60) throttle = throttle*DRIVE_FACTOR;
      chassis.controlArcade(throttle, turn);
      break;
    case 2: // tank drive
      leftSpeed = controller1.Axis3.position() * speedAdjust;
      rightSpeed = controller1.Axis2.position() * speedAdjust;
      chassis.controlTank(leftSpeed, rightSpeed);    
      break;
    case -1: // mecanum drive
      chassis.controlMecanum(controller1.Axis1.position(), controller1.Axis2.position(), controller1.Axis3.position(), controller1.Axis4.position(), leftMotor2, leftMotor3, rightMotor2, rightMotor3); 
    }
    if(!endGameTimerEnabled){
      Brain.Screen.setCursor(10, 1);
      Brain.Screen.print("Heading : %.1f    ", chassis.getHeading());
    }
    // This wait prevents the loop from using too much CPU time.
    wait(20, msec);
   } 
}



// ------------------------------------------------------------------------
//              Quick Test Code
// ------------------------------------------------------------------------

// Add any code here for quick testing during driver control.
void quickTestCode()
{
   // Disable button if in auton test mode or in competition mode.
  if (autonTestMode  || endGameTimerEnabled) return; 
  wait(300, msec);
  if (controller1.ButtonA.pressing()) return; // Only trigger single press.
  additionalSetupAuton();
  controller1.rumble("-");
  chassis.stop(brake);
  chassis.drivetrainNeedsStopped = false;
  showMotorTemperature();
  double t1 = Brain.Timer.time(sec);
  printControllerScreen("Running test...");
  // Write code here:


  chassis.setHeading(0);

    chassis.turn(30, 6);//issue caused from resistance of the wall-->drivetrain when turning. 
  //sometmes the res is more and others less-->test for times (most 5 sec least around 3.5) 
  liftMotor.spin(forward, 8, volt);
  wait(330, msec);
  liftMotor.stop(hold);
  chassis.drive(20, 6);
  //put pin in
  liftMotor.spin(reverse, 7, volt);
  wait(200, msec);
  //go back and release pin
  liftMotor.stop(coast);
  wait(200, msec);
  liftMotor.stop(hold);
  grabberMotor.spin(forward, 4, volt);
  chassis.drive(-4, 4);
  grabberMotor.stop();

  chassis.drive(-9);//check this
  chassis.turn(63);//need to think->what if the beginning position is not perfect? it changes everytime
  //cannot be 65 or 64-->both a wee bit off
  //go to pincup 
  chassis.drive(20, 6);
  liftMotor.spin(reverse, 10, volt);
  wait(90, msec);
  liftMotor.stop(coast);
  //pickup pincup
  grabberMotor.spin(reverse, 6, volt);
  chassis.drive(11, 2);
  //align with goal
  wait(30, msec);
  chassis.drive(10);
  chassis.turn(-90);
  grabberMotor.stop();
  //drive towards goal
  liftMotor.spin(forward, 10, volt);
  wait(450, msec);
  liftMotor.stop(hold);
  chassis.drive(17);
  //quickly drop and pull back from goal
  wait(100, msec);
  liftMotor.spin(reverse, 4, volt);
  wait(200, msec);
  liftMotor.stop(coast);
  grabberMotor.spin(forward, 4, volt);
  chassis.drive(-5);
  grabberMotor.stop();
  


  







  



  double t2 = Brain.Timer.time(sec);
  char timeMsg[30];
  sprintf(timeMsg, "run  time: %.1f", t2-t1);
  printControllerScreen(timeMsg);
  chassis.stop(hold);
  wait(500, msec);
  chassis.stop(coast); 
 // showMotorTemperature();
  additionalSetupDriver();
}
