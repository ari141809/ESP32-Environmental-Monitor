#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BME280.h> // including an additional BME280 device specific library

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
// creating the object bme which represents the sensor similar to the one above. 
// after looking at examples provided by the documentation, I realized that it doesn't take any
// parameters and uses the I2C default settings.
Adafruit_BME280 bme;

void setup() {
  // Here, we initialize a USB serial communication between the ESP32 and our computer
  // I noticed that the example in the documentation uses 9600 but after doing some more research,
  // I noticed that the modern default is 115200 which is faster as well
  Serial.begin(115200);
  
  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for(;;);
  }
  
  // Initialize BME280
  // This is similar to the OLED initialization above with a few small differences.
  // the command bme.begin(0x76) initializes the sensor. the address 0x76 is the I2C address of the BME280
  // some other devices use different addresses like 0x77
  if (!bme.begin(0x76)) {
    // The line below uses Serial to print an error message in the Serial Monitor of the computer within the IDE
    Serial.println("Could not find BME280 sensor!");
    // The following will show an error message on the OLED display
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("BME280 Error!");
    display.display();
    for(;;);
  }

  // prints if initialization is successfull
  Serial.println("BME280 found!");
}

void loop() {
  // Initialize variables
  // The functions themselves are used in the examples provided by the documentation
  // but I had to dig in the datasheet to find the format of the data that is presented which is as follows:
  // Reads temperature in celcius
  float temp = bme.readTemperature();
  // reads relative humidity as a percentage
  float humidity = bme.readHumidity();
  // reads pressure in Pascals, division by 100.0F converts it to hecto pascals (hPa) which si a more common unit
  // for measuring atmospheric pressure
  float pressure = bme.readPressure() / 100.0F;
  
  // Display on OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(0, 0);
  display.print("Temp: ");
  display.print(temp);
  display.println(" C");
  
  display.setCursor(0, 20);
  display.print("Humidity: ");
  display.print(humidity);
  display.println(" %");
  
  display.setCursor(0, 40);
  display.print("Pressure: ");
  display.print(pressure);
  display.println(" hPa");
  
  display.display();
  
  delay(2000);  // Update every 2 seconds
}
