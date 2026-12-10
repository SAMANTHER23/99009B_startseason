#pragma once
#include "rgb-template/drivetrain.h"

void getWallCup();
void left_auton();
void right_auton();
void right_again();
void scorePreload();
void skills();
void scoreLeft();
// ------------------------------------------------------------------------
//               standard auton functions and variables
// ------------------------------------------------------------------------
void pre_auton();
void autonomous();
void exitAuton();

void registerAutonTestButtons();

extern int currentAutonSelection;
extern bool autonTestMode;
extern bool endGameTimerEnabled;

extern int teamColor;
void changeTeamColor();
void saveConfigParameters();


