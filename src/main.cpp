// main.cpp


//////// begin real code ///////////////

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <TinyGPS++.h>
#include <U8g2lib.h>
#include <Wire.h>

#define I2C_SDA_PIN 4
#define I2C_SCL_PIN 5

const int ChipSelect = 17;
String filename;
double s;


TinyGPSPlus gps;


void setup() {
  Serial.begin(9600);

  Serial.println("Beginning screen init");

  U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

  Wire.setSDA(I2C_SDA_PIN);
  Wire.setSCL(I2C_SCL_PIN);
  Wire.begin();

  if (!u8g2.begin()) {
    Serial.println("screen init failed");
    return;
  }
  Serial.println("screen init done");


  if (!SD.begin(ChipSelect)) {
    Serial.println("Failed!"); // todo add a hardware led error indicator
    return;
  }
  Serial.println("SD init done");

  Serial.println("GPS init begin");

  Serial1.setTX(0);
  Serial1.setRX(1); // optional; we're not talking to the gps module at all
  Serial1.begin(9600);

if (Serial1.available()) {
  const byte initGPS = Serial1.read();
  gps.encode(initGPS);
}

// create filename string here
filename = (gps.date.day() + "/" + gps.date.month() + "/" + gps.date.year() + "-" + gps.time.hour() + ":" + gps.time.minute());
}

// create the filename of [date][time_drive_started].csv
File spreadsheet;

void loop() {
  // display start new buffer
  u8g2.clearBuffer();					
  u8g2.setFont(u8g2_font_fub49_tn);	


  while (Serial1.available()) {
    byte gpsData = Serial1.read();
    gps.encode(gpsData);
  }

  // code to get the speed from the GPS module
  if (gps.speed.isValid()) {
    velociraptor = gps.speed.mph();
    Serial.print("Speed (mph): ");
    Serial.print(velociraptor, 1);
    u8g2.drawStr(0, 0, to_string(velociraptor));
    u8g2.sendBuffer();

    // begin spreadsheet thigns
    spreadsheet = SD.open(filename + ".csv",  FILE_WRITE);

    // construct some data to write to the SD card
    String dataToWrite = (gps.time.hour() + gps.time.minute() + gps.time.second() + "," + velociraptor); // csv will use a comma deliminator
    spreadsheet.println(dataToWrite);

    // close the file to save changes and not fill up RAM, which I probably have plenty of anyways
    // safety for particularly long drives
    SD.close();
  }

  Serial.println("---");
  delay(500);


  // TODO
  ///// detect some sort of poweroff
  // calculate average speed
  // save spreadsheet?
}