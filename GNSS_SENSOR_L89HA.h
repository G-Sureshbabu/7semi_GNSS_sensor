#ifndef GNSS_SENSOR_L89HA_H
#define GNSS_SENSOR_L89HA_H
#include<Arduino.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>

// GNSS UART pins
#define GNSS_RX 18 //UART1 18 RX pin is conneted to TX pin of GNSS sensor
#define GNSS_TX 17 //UART1 17 TX pin is connected to RX pin of GNSS sensor

extern char date_array[20]; //date data will store in these array
extern char time_array[15]; //time array will store in these array
extern char Time_array_IST[15]; //date data will store in these array //for checking purpuse and need to implement
extern float current_lat; //current latitude value is stored in these variable
extern float current_long; //current longitude value is stored in these variable

#ifdef __cplusplus //here it checks the compiler is compiling as c++ which can able to override
extern "C" {     //it tells consider all the functions and variable declaration and run as C compilation. tells the C++ compiler not to mangle names.
#endif
//-------------------------- You only need extern "C" if you plan to call these functions from pure C files (.c).
//---------------------------If your entire project is .ino + .cpp, you can safely remove this block — but it doesn’t hurt to keep it.
void init_GNSS_sensor();
void get_GNSS_sensor_data();
void printISTTime(int hour, int minute, int second);
void print_data();//these function is used for checking purpuse;

#ifdef __cplusplus
}                   //closes that block — it tells the compiler:
#endif      //“Okay, done with the C-style declarations. if not done means it will leads compile all remaining files in c it gives undefined behaviour Resume normal C++ behavior.” 

#endif