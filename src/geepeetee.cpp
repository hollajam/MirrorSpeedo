// geepeetee.cpp

// this is essentially a text file, but whatever
// there's a bunch of stolen code in here

/////////////////  WORKING DISPLAY CODE /////////////////
// #include <Arduino.h>
// #include <U8g2lib.h>
// #include <Wire.h>

// // I2C0 bus
// #define I2C_SDA_PIN 4
// #define I2C_SCL_PIN 5

// // the vibes are strong

// // Fallback I2C constructor if using an I2C variant
// // SCL -> BLUE; SDA -> GREEN
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// void setup() {
//   Serial.begin(9600);


//   Wire.setSDA(I2C_SDA_PIN);
//   Wire.setSCL(I2C_SCL_PIN);
//   Wire.begin();

//   u8g2.begin();
// }

// void loop() {
//   u8g2.clearBuffer();					
//   u8g2.setFont(u8g2_font_ncenB08_tr);	
//   u8g2.drawStr(0, 24, "Hello World!");	
//   u8g2.sendBuffer();					
//   delay(1000);
// }


//////////// GPS MODULE WORKING CODE  07/29/26    ///////////////////
 
// #include <Arduino.h>
// #include <TinyGPS++.h>


// TinyGPSPlus gps;

// void setup(){
//   Serial.begin(9600);

//   Serial1.setTX(0);
//   Serial1.setRX(1);
//   Serial1.begin(9600);
// }

// void loop(){
//   // Read from UART device, print to USB Serial
//   while (Serial1.available()) {
//     byte c = Serial1.read();
//     Serial.write(c);
//     gps.encode(c);
//   }

//   static unsigned long lastPrint = 0;
//   if (millis() - lastPrint > 500) {
//     lastPrint = millis();

//     if (gps.speed.isValid()) {
//       Serial.print("Speed (mph): ");
//       Serial.print(gps.speed.mph(), 2);
//     }
//     Serial.println("---");
//   }
// }



///////////////////// WORKIGN SD MODULE CODE 07/29/26 //////////////////
// #include <Arduino.h>
// #include <SPI.h>
// #include <SD.h>

// const int chipSelect = 17;


// void setup() {
//   Serial.begin(115200);
//   while (!Serial) delay(10);

//   Serial.print("Initializing SD card...");

//   // For SPI0 (default): just pass the CS pin
//   if (!SD.begin(chipSelect)) {
//     Serial.println("failed!");
//     return;
//   }
//   Serial.println("done.");

//   File myFile = SD.open("test.txt", FILE_WRITE);
//   if (myFile) {
//     myFile.println("Hello from Pico");
//     myFile.close();
//     Serial.println("Wrote test.txt");
//   } else {
//     Serial.println("Error opening test.txt");
//   }
// }

// void loop() {}
