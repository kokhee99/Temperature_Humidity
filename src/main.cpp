#include <Wire.h>	//Library for handling I2C protocol for both sensor and display
#include "Grove_Temperature_And_Humidity_Sensor.h"	//Library specifically for Grove DHT20 sensor
#include <U8g2lib.h>	//Powerful OLED graphics library supporting many displays

#define DHTTYPE DHT20	//Specifies using DHT20 sensor
DHT dht(DHTTYPE);		//Creates temperature & humidity sensor object

//Creates OLED object for 128x64 display : u8g2
//U8G2_R0: No rotation
//F_HW_I2C: Full frame buffer, hardware I2C
//U8X8_PIN_NONE: No reset pin needed
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/U8X8_PIN_NONE);

void setup() {
  Serial.begin(115200);		// Set data transmission speed 115200bit/s
  delay(100);		// Wait for serial to stabilize

  Wire.begin();		// Initialize I2C bus
  dht.begin();		// Initialize DHT20 sensor
  u8g2.begin();		// Initialize OLED display
  u8g2.enableUTF8Print(); 	// Enable UTF-8 for degree symbol (°)
}
void loop() {
  float temp_hum_val[2] = { 0 };	// [0]=humidity, [1]=temperature

  int retries = 3;		//Loop retries up to 3 times if sensor read fails
  
  //Returns true if reading fails, false if successful
  while (retries-- && dht.readTempAndHumidity(temp_hum_val)) {	
    delay(100);		// Wait 100ms between retries if reading fails
  }

  if (retries >= 0) {  		// If retries didn't go below 0, reading succeeded
    float temperature = temp_hum_val[1];	// Extract temperature (°C)
    float humidity = temp_hum_val[0];	// Extract humidity (%)

    Serial.print("Temp: ");	//Example output: Temp: 25.3 °C, Humidity: 58.2 %	
    Serial.print(temperature);
    Serial.print(" °C, Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    u8g2.clearBuffer();	// Clear display buffer 	

    // Header text (centered)
    u8g2.setFont(u8g2_font_ncenB10_tr);	// Font: Nimbus Century Bold 10pt
    u8g2.setCursor((128 - u8g2.getStrWidth("NUS UTC2738")) / 2, 12);
    u8g2.print("NUS UTC2738");

   // "T" icon
    u8g2.setFont(u8g2_font_fub14_tr);	// Font: Futura Bold 14pt
    u8g2.setCursor(0, 40);		// X=0, Y=40
    u8g2.print("T");  			// Print T icon

    // Temperature Reading (Large)
    u8g2.setFont(u8g2_font_fub14_tr);	// Font: Futura Bold 14pt
    u8g2.setCursor(32, 40);		// X=32, Y=40	
    u8g2.print(temperature, 1);		// 1 decimal place (e.g., 25.3)
    u8g2.print("°C"); 			// Degree symbol + C

    // Droplet icon (from Open Iconic font)
    u8g2.setFont(u8g2_font_open_iconic_thing_2x_t);	// Icon font (2x size)
    u8g2.setCursor(0, 64);	// X=0, Y=64
    u8g2.print((char)0x48); 	// Droplet icon (hex value 0x48 = 'H')
    
    // Humidity Reading (Large)
    u8g2.setFont(u8g2_font_fub14_tr);
    u8g2.setCursor(32, 64);
    u8g2.print(humidity, 1);	// 1 decimal place
    u8g2.print("%");
    u8g2.sendBuffer();	// Transfer buffer to actual display
  } else {
    Serial.println("Failed to read from DHT20 sensor.");
  }

  delay(1000);	// Update every 1 second
}

