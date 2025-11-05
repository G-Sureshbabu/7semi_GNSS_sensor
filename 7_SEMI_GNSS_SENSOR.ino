
#include"GNSS_SENSOR_L89HA.h"

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  init_GNSS_sensor();
}

void loop() {
  // put your main code here, to run repeatedly:
  get_GNSS_sensor_data();
  
}
