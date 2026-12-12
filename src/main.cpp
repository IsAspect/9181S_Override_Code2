/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Phateh                                                    */
/*    Created:      12/3/2026, 9:55:38 PM                                     */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/

#include "vex.h"

using namespace vex;

// A global instance of competition
competition Competition;

// define your global instances of motors and other devices here

motor leftFront = motor(PORT17, ratio6_1, true);
motor leftBack = motor(PORT19, ratio6_1, true);
motor rightFront = motor(PORT14, ratio6_1, false);
motor rightBack = motor(PORT3, ratio6_1, false);

motor claw = motor(PORT11, false);

motor lift1 = motor(PORT5, ratio36_1,  false);
motor lift2 = motor(PORT6, ratio36_1, false);


motor_group lift = motor_group(lift1, lift2);

motor_group left = motor_group(leftFront, leftBack);
motor_group right = motor_group(rightFront, rightBack);

controller Controller1 = controller();

/*---------------------------------------------------------------------------*/
/*                          Pre-Autonomous Functions                         */
/*                                                                           */
/*  You may want to perform some actions before the competition starts.      */
/*  Do them in the following function.  You must return from this function   */
/*  or the autonomous and usercontrol tasks will not be started.  This       */
/*  function is only called once after the V5 has been powered on and        */
/*  not every time that the robot is disabled.                               */
/*---------------------------------------------------------------------------*/

void pre_auton(void) {

  // All activities that occur before the competition starts
  // Example: clearing encoders, setting servo positions, ...
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              Autonomous Task                              */
/*                                                                           */
/*  This task is used to control your robot during the autonomous phase of   */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/

void autonomous(void) {
  // ..........................................................................
  // Insert autonomous user code here.
  // ..........................................................................
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/
int forwardaxis;
int horizontalaxis;
double slowleft;

// Claw function
void claw_control(void) {
  if (Controller1.ButtonL1.pressing()) {
    claw.spin(reverse);
  }
  else {
    claw.spin(forward, 35, pct);
  }
  }



// lift function
void lift_control() {
  if (Controller1.ButtonR1.pressing()) {
    lift.spin(forward);
  }
  else if (Controller1.ButtonR2.pressing()) {
    lift.spin(reverse);
  }
  else {
    lift.stop(hold);
  }
}

void deadzone() {
  if (abs(horizontalaxis) <= 10 and abs(forwardaxis) <= 10) {
    leftFront.stop(brake);
    rightFront.stop(brake);
    leftBack.stop(brake);
    rightBack.stop(brake);
  }

}


void usercontrol(void) {
  // User control code here, inside the loop
  while (1) {
    slowleft = 0.9;

    forwardaxis = Controller1.Axis3.position();
    horizontalaxis = Controller1.Axis1.position();

    leftFront.setVelocity((forwardaxis + horizontalaxis) * slowleft, pct);
    leftBack.setVelocity((forwardaxis + horizontalaxis) * slowleft, pct);
    rightFront.setVelocity(forwardaxis - horizontalaxis, pct);
    rightBack.setVelocity(forwardaxis - horizontalaxis, pct);

    
    leftFront.spin(forward);
    leftBack.spin(forward);
    rightFront.spin(forward);
    rightBack.spin(forward);

    claw_control();
    lift_control();
    deadzone();

    


    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}