                    /******************************************************************************
 *   Header Includes
 *******************************************************************************/
#include <Arduino.h>
#include <stdint.h>
#include <stdio.h>

#include "eecs_388_lib.h"

/******************************************************************************
 *   Constant definitions
 *******************************************************************************/

/*ServoMotor constants*/
#define SERVO_PULSE_MAX (2400)    /* 2400 us */
#define SERVO_PULSE_MIN (544)     /* 544 us */
#define SERVO_PERIOD    (20000)   /* 20000 us (20ms) */
#define MIN_ANGLE       (0)       /* degrees */
#define MAX_ANGLE       (180)     /* degrees */
/******************************************************************************
 *   Local function prototypes
 *******************************************************************************/
static void auto_brake();
static void steering(int pos);
static void parking();

//keep track of state (park or drive on present and past)
bool park_mode = false;
bool last_mode = HIGH;

/******************************************************************************
 *   Function: auto_brake() - Auto Brake
 *      Pre condition: 
 *          None
 *      Post condition: 
 *          Checks the LiDAR distance and configures LEDs
 *******************************************************************************/
static void auto_brake()
{
    // Task-2: 
    // Your code goes here (Use Lab 2 & 4 for reference)
    // Check the project document to understand the task
char distance_data = ser_read();

if (distance_data == 'G'){
  gpio_write(GPIO_13, OFF);
  gpio_write(GPIO_12, ON);
  gpio_write(GPIO_11, OFF);
} else if (distance_data == 'Y'){
  gpio_write(GPIO_13, ON);
  gpio_write(GPIO_12, ON);
  gpio_write(GPIO_11, OFF);
} else if (distance_data == 'R'){
  gpio_write(GPIO_13, ON);
  gpio_write(GPIO_12, OFF);
  gpio_write(GPIO_11, OFF);
} else if (distance_data == 'U'){
  gpio_write(GPIO_12, OFF);
  gpio_write(GPIO_11, OFF);

  while (distance_data == 'U'){
    gpio_write(GPIO_13, ON);
    delay_ms(50);
    gpio_write(GPIO_13, OFF);
    delay_ms(50);
    distance_data = ser_read();
    parking();
    if (park_mode) break;
  }
}
}


/******************************************************************************
 *   Function: steering() - Steering
 *      Pre condition: 
 *          None
 *      Post condition: 
 *          Control the servomotor with GPIO_6
 *******************************************************************************/
static void steering(int pos)
{
    // Task-4: 
    // Your code goes here (Use Lab 05 for reference)
    // Check the project document to understand the task
    uint32_t on_width = 10 * pos + SERVO_PULSE_MIN;
    gpio_write(GPIO_6, ON);
    delay_us(on_width);
    gpio_write(GPIO_6, OFF);
    delay_us(16000);
    delay_us(4000 - on_width);
    return;
    
}



//Parking function
static void parking() {
  if (digitalRead(GPIO_9) == LOW && last_mode != LOW){
    park_mode = !park_mode;
    
  }
  last_mode = digitalRead(GPIO_9);
}
/******************************************************************************
 *   Function: setup() - Initializes the Arduino System
 *      Pre condition: 
 *          Hardware must be properly connected (BMP180 sensors, etc.)
 *      Post condition: 
 *          Runs initialization calls one time on power up
 *          UART is initialized for ser_printf()
 *          I2C is initialized for communication with BMP180
 *          calib_data is filled with calibration data from BMP180
 *******************************************************************************/
void setup() 
{
uart_init();     // Initialize UART for serial output

//Setup Auto-break LEDs for Distance
gpio_mode(GPIO_13, GPIO_OUTPUT); //RED
gpio_mode(GPIO_12, GPIO_OUTPUT); //GREEN
gpio_mode(GPIO_11, GPIO_OUTPUT); //BLUE

//Setup GPIO_6 for PWM output
gpio_mode(GPIO_6, GPIO_OUTPUT);

//Setup GPIO_9 for Parking input
gpio_mode(GPIO_9, INPUT_PULLUP);

ser_printf("System Initialized");
}

/******************************************************************************
 *   Function: loop() - Main execution loop
 *      Pre condition: 
 *          setup() has been executed and system is initialized
 *      Post condition: 
 *          Performs a single iteration of the system's function
 *          Repeates indefinetely unless the board is reset or powered off
 *******************************************************************************/
void loop() 
{
// Task-4: 
// Setup simulated code for the angles from the lab sheet
int angle_values[11] = {10, 25, 75, 45, 100, 40, 125, 15, 150, 50, 170};
int angle;

// Task-1&2:
// Receive data from arudino1 for the distance and setup the LEDs

//  Task-4:
if (park_mode == false){
  for (int i = 0; i < 11; i++)
  {
    if (park_mode) break;
  // Here, we set the angle to 180 if the prediction from the DNN is a positive angle
  // and 0 if the prediction is a negative angle.
  // This is so that it is easier to see the movement of the servo.
  // You are welcome to pass the angle values directly to the steering function.
  // If the servo function is written correctly, it should still work,
  // only the movements of the servo will be more subtle
  for (int j = 0; j < 50; j++){
    parking();
    if (park_mode) break;
    auto_brake();
    angle = angle_values[i];
    steering(angle);
  }
}
} else {
  gpio_write(GPIO_13, OFF);
  gpio_write(GPIO_11, OFF);
  gpio_write(GPIO_12, ON);
  parking();
}

}
