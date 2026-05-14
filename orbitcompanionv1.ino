#include <M5Unified.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <math.h>

const char* ssid = "Wifi Name";
const char* password = "Wifi Password";

int page = 0;
unsigned long lastRefresh = 0;

String nasaTitle = "Loading...";
String astronauts = "--";
String issLat = "--";
String issLon = "--";

float radarAngle = 0;

void bootScreen() {

  M5.Display.fillScreen(BLACK);

  M5.Display.setTextSize(2);
  M5.Display.setCursor(20,20);
  M5.Display.println("ZENTRIX");

  M5.Display.setTextSize(1);
  M5.Display.setCursor(18,50);
  M5.Display.println("SPACE COMPANION");

  for(int i=0;i<=100;i+=5){
    M5.Display.drawRect(15,90,100,10,WHITE);
    M5.Display.fillRect(17,92,i,6,GREEN);
    delay(40);
  }

  delay(500);
}

void connectWiFi(){

  M5.Display.fillScreen(BLACK);

  M5.Display.setCursor(0,20);
  M5.Display.println("Connecting");

  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED){
      M5.Display.print(".");
      delay(300);
  }
}

void getNASA(){

 HTTPClient http;

 http.begin(
 "https://api.nasa.gov/planetary/apod?api_key=DEMO_KEY"
 );

 if(http.GET()>0){

   DynamicJsonDocument doc(8192);

   deserializeJson(doc,http.getString());

   String t=
   doc["title"].as<String>();

   if(t.length()>0)
      nasaTitle=t;
 }

 http.end();
}

void getAstronauts(){

 HTTPClient http;

 http.begin(
 "http://api.open-notify.org/astros.json"
 );

 if(http.GET()>0){

   DynamicJsonDocument doc(4096);

   deserializeJson(doc,http.getString());

   astronauts=
   String((int)doc["number"]);
 }

 http.end();
}

void getISS(){

 HTTPClient http;

 http.begin(
 "http://api.open-notify.org/iss-now.json"
 );

 if(http.GET()>0){

   DynamicJsonDocument doc(4096);

   deserializeJson(doc,http.getString());

   issLat=
   doc["iss_position"]["latitude"]
   .as<String>();

   issLon=
   doc["iss_position"]["longitude"]
   .as<String>();
 }

 http.end();
}

void refreshData(){

 if(WiFi.status()!=WL_CONNECTED){
    WiFi.reconnect();
 }

 getNASA();
 getAstronauts();
 getISS();

 lastRefresh=millis();
}

void drawRadar(){

 int cx=68;
 int cy=70;
 int r=35;

 M5.Display.drawCircle(cx,cy,r,WHITE);
 M5.Display.drawCircle(cx,cy,25,WHITE);

 int x=
 cx+r*cos(radarAngle);

 int y=
 cy+r*sin(radarAngle);

 M5.Display.drawLine(
 cx,cy,x,y,GREEN);

 M5.Display.fillCircle(
 cx+12,
 cy-8,
 3,
 WHITE);

 radarAngle+=0.18;
}

void drawPage(){

 M5.Display.fillScreen(BLACK);

 M5.Display.setTextSize(1);

 M5.Display.setCursor(0,0);

 M5.Display.printf(
 "BAT:%d%% ",
 M5.Power.getBatteryLevel());

 M5.Display.printf(
 "SIG:%d",
 WiFi.RSSI());

 if(page==0){

   M5.Display.setTextSize(2);

   M5.Display.setCursor(
   10,18);

   M5.Display.println("NASA");

   M5.Display.drawLine(
   0,38,135,38,WHITE);

   M5.Display.setTextSize(1);

   M5.Display.setCursor(
   0,50);

   M5.Display.println(
   nasaTitle);
 }

 if(page==1){

   M5.Display.setTextSize(2);

   M5.Display.println("ISS");

   M5.Display.setTextSize(1);

   M5.Display.setCursor(
   0,50);

   M5.Display.print("LAT:");
   M5.Display.println(issLat);

   M5.Display.print("LON:");
   M5.Display.println(issLon);
 }

 if(page==2){

   drawRadar();
 }

 if(page==3){

   M5.Display.setTextSize(2);

   M5.Display.println("CREW");

   M5.Display.setCursor(
   45,60);

   M5.Display.println(
   astronauts);

   M5.Display.setTextSize(1);

   M5.Display.println(
   "Humans in Space");
 }

 if(page==4){

   M5.Display.setTextSize(2);

   M5.Display.println("UPTIME");

   M5.Display.setCursor(
   20,55);

   M5.Display.printf(
   "%lu s",
   millis()/1000);
 }

 if(page==5){

   M5.Display.setTextSize(1);

   M5.Display.setCursor(
   15,40);

   M5.Display.println(
   "SIDDHARTHA");

   M5.Display.println("");

   M5.Display.println(
   "MISSION ACTIVE");

   M5.Display.println(
   "ZENTRIX NODE");
 }
}

void setup(){

 auto cfg=M5.config();

 M5.begin(cfg);

 bootScreen();

 connectWiFi();

 refreshData();
}

void loop(){

 M5.update();

 if(M5.BtnA.wasPressed()){

   page++;

   if(page>5)
      page=0;
 }

 if(M5.BtnB.wasPressed()){

   refreshData();
 }

 if(millis()-lastRefresh
 >300000){

    refreshData();
 }

 drawPage();

 delay(50);
}