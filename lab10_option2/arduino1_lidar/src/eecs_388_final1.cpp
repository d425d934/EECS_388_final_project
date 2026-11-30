/******************************************************************************
 *   Header Includes
 *******************************************************************************/
#include <Arduino.h>
#include <stdint.h>
#include <stdio.h>

#include "eecs_388_lib.h"

/******************************************************************************
 *   Function: setup() - Initializes the Arduino System
 *      Pre condition: 
 *          Hardware must be properly connected (sensors, LEDS, etc.)
 *      Post condition: 
 *          Runs initialization calls one time on power up
 *          Input/Output (IO) pins are configured
 *******************************************************************************/
void setup() 
{
uart_init();

return;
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
uint16_t dist;              /* LIDAR distance data is 16 bits. */
static char last_distance_data;
static bool has_sent_distance_data = false;

while( 1 )
    { 
    /* 
        - read a data frame from the TFmini sensor
        
        - from Table 6, we know each LIDAR measurement sends 9 bytes
        - the function `ser_read()` can process 1 byte per function call

        - This if-statement below will read (and check) the first two bytes of a valid data frame
        - You will need to write code to read the subsequent bytes to get the distance data
        - You will need to process the data received from the sensor to get the correct distance value
    */
    if ('Y' == ser_read() && 'Y' == ser_read()) 
        {
        char distance_data;
        /* 
            
            - print the measured value to the console (i.e. the serial monitor) 
            - You can use ser_printf() or ser_printline() or ser_write()
            
            - Helpful guide for printing with variadic function similiar to printf()
            - https://en.cppreference.com/w/cpp/io/c/fprintf


			- Send the distance to Arduino2
        */
        uint8_t dist_L = ser_read();
        uint8_t dist_H = ser_read();
        uint8_t strength_L = ser_read();
        uint8_t strength_H = ser_read();
        uint8_t RSVD = ser_read();
        uint8_t quality = ser_read();
        uint8_t chksum = ser_read();

        dist = dist_L | (dist_H << 8);

        if (dist > 200){
            distance_data = 'G';
        } else if (dist > 100){
            distance_data = 'Y';
        } else if (dist > 60) {
            distance_data = 'R';
        } else {
            distance_data = 'U'; //U for urgent
        }
        ser_write(distance_data);
        // if (!has_sent_distance_data || distance_data != last_distance_data){
        //     ser_write(distance_data);
        //     last_distance_data = distance_data;
        //     has_sent_distance_data = true;
        // }
        }
        
    }

return;
}