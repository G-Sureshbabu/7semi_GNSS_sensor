#include"GNSS_SENSOR_L89HA.h"
char date_array[20]; //date data will store in these array
char Time_array_IST[15]; //date data will store in these array //for checking purpuse and need to implement
char time_array[15]; //time array will store in these array

float current_lat = 0.0; //current latitude value is stored in these variable
float current_long = 0.0; //current longitude value is stored in these variable
//------------------ Checking purpuse------------------//
bool flag_TTFF = false; //These flag is used for checking the Time to first fix 
unsigned long start_time = 0;
unsigned long lastValue = 0; //these is used for log data every 1second (because 1Hz for ODR -> 7Semi_Gnss_sensor L89HA)

// Create GPS object
TinyGPSPlus gps; //creating object to decode NMEA data for the TinyGPSPlus library
HardwareSerial GNSS_Serial(1); //harware UART1 initializing

void init_GNSS_sensor()
{
  GNSS_Serial.begin(9600, SERIAL_8N1, GNSS_RX, GNSS_TX); //UART1 initialzing,default baudrate 9600 and 1hz output data rate
  start_time = millis(); //storing the initialization time
}
int flag = 0; //these is for checking purpuse
void get_GNSS_sensor_data()
{
  while(GNSS_Serial.available()>0)
  {
    gps.encode(GNSS_Serial.read());
    //need to print raw data on serial monitor enable below code
    /*
     char c = GNSS_Serial.read();
    Serial.write(c);         // Echo raw NMEA
    gps.encode(c);           // Feed to TinyGPS++
    */
    //Serial.println("Hello1");
  } 
  //for every 1 second log data
  if((millis()-lastValue) >= 1000)
  {
    lastValue = millis();
    //----------------------checking Time to first fix (TTFF) -------------------//
    if((gps.location.isValid() ) && (flag_TTFF == false))
    {
      //checking TTFF based on location on valid 
      //these if conditon will work for 1 time only.
      unsigned long fix_time = millis() - start_time;
      Serial.printf("\n GNSS Fix\n");
      Serial.printf("Time to fix: %.2f seconds\n", fix_time / 1000.0);
      Serial.printf("Lat: %.6f\n", gps.location.lat());
      Serial.printf("Long: %.6f\n", gps.location.lng());
      flag_TTFF = true;
    }
    //checking location filed is valid
    if(gps.location.isValid())
    {
      // if(gps.location.isUpdated())
      // {
      //   current_lat = gps.location.lat();
      //   current_long = gps.location.lng();
      //   Serial.printf("Lat: %.6f\n",current_lat);
      //   Serial.printf("Lng: %.6f\n",current_long);          //for later checking purpuse it has commented.
      // }
      // else
      // {
      //   current_lat = gps.location.lat();
      //   current_long = gps.location.lng();
      //   Serial.printf("Lat: %.6f\n",current_lat);
      //   Serial.printf("Lng: %.6f\n",current_long);
      // }
      current_lat = gps.location.lat();
      current_long = gps.location.lng();
      // Serial.printf("Lat: %.6f\n",current_lat);
      // Serial.printf("Lng: %.6f\n",current_long);
      //checking date filed is valid
      if(gps.date.isValid())
      {
        sprintf(date_array, "%02d:%02d:%04d", gps.date.day(), gps.date.month(), gps.date.year());
        // Serial.printf("updated Date: %s\n", date_array); //these just for checking //iam thinking during night check it will be using
        
      }
      //checking time filed is valid
      if(gps.time.isValid())
      {
        sprintf(time_array,"%02d:%02d:%02d",gps.time.hour(),gps.time.minute(),gps.time.second());
        // Serial.printf("Time: %s\n",time_array);
        // Convert and print IST
        printISTTime(gps.time.hour(), gps.time.minute(), gps.time.second());
        flag = 1;
      }
      //------ below 2 lines for checking purpuse only ------//
      Serial.printf("Sate: %d\n", gps.satellites.value());
      Serial.printf("HDOP: %.2f\n", gps.hdop.hdop());
      

    }

  }
  if(flag == 1)
  {
    print_data();
    flag = 0;
  }
}
void printISTTime(int hour, int minute, int second) {
  // Add 5 hours and 30 minutes to UTC
  minute += 30;
  hour += 5;

  if (minute >= 60) {
    minute -= 60;
    hour += 1;
  }

  if (hour >= 24) {
    hour -= 24;
    // Optional: handle date rollover if needed
  }
  sprintf(Time_array_IST,"%02d:%02d:%02d",hour,minute,second);
  // Serial.print("Time (IST): ");
  // Serial.printf("%02d:%02d:%02d\n", hour, minute, second);
}
void print_data()
{
  //----- The below 5 lines is used for checking purpuse -----//
  Serial.printf("Lat: %.6f\n",current_lat);
  Serial.printf("Lng: %.6f\n",current_long);
  Serial.printf("updated UTC Date: %s\n", date_array); 
  Serial.printf(" UTC Time: %s\n",time_array);//these will print UTC time
  Serial.printf("IST Time : %s\n",Time_array_IST); // these will print the IST time.
}