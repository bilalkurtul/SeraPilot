#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
Adafruit_BME280 bme;constexpr int SOIL=34,PUMP=26,FAN=27;constexpr int DRY=3000,WET=1300;bool pump=false,fan=false;uint32_t last=0;
int moisture(int raw){return constrain(map(raw,DRY,WET,0,100),0,100);}
void setup(){Serial.begin(115200);pinMode(PUMP,OUTPUT);pinMode(FAN,OUTPUT);digitalWrite(PUMP,LOW);digitalWrite(FAN,LOW);analogReadResolution(12);Wire.begin();if(!bme.begin(0x76)){Serial.println("ERROR BME280 missing; outputs stay off");while(true){digitalWrite(PUMP,LOW);digitalWrite(FAN,LOW);delay(1000);}}Serial.println("ms,temp_c,humidity_pct,soil_raw,soil_pct,pump,fan");}
void loop(){float t=bme.readTemperature(),h=bme.readHumidity();int raw=analogRead(SOIL),m=moisture(raw);if(!isfinite(t)||!isfinite(h)){pump=fan=false;}else{if(m<35)pump=true;if(m>45)pump=false;if(t>30)fan=true;if(t<28)fan=false;}digitalWrite(PUMP,pump?HIGH:LOW);digitalWrite(FAN,fan?HIGH:LOW);if(millis()-last>=1000){last=millis();Serial.printf("%lu,%.2f,%.2f,%d,%d,%d,%d\n",(unsigned long)millis(),t,h,raw,m,pump,fan);}delay(20);}
