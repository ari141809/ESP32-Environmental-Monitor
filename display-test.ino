#include <Wire.h> // required library whenever we use I2C protocol
#include <Adafruit_GFX.h> // Adafruit graphical library used for drawing
#include <Adafruit_SSD1306.h> // Specific library included when using the SSD1306 chip

// From the examples provided in the documentation for Adafruit_SSD1306.h and by looking at the datasheet for the device we see that the following
// variables must be defined for our specific device
#define SCREEN_WIDTH 128 // Display width
#define SCREEN_HEIGHT 64 // Display height
#define OLED_RESET -1 // Skips reset (we don't have a specific pin allocated for resetting the screen so we've told Adafruit to skip hardware reset)

// From the documentation, we learn that the following initializes an object called "display" with the following attributes
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // From the documentation, we learn that display.begin() initializes the display hardware
  // SSD1306_SWITCHCAPVCC tells the device to generate its own internal power as opposed to an external one, our device does this so no need to change it
  // 0x3C is the I2C address for our display, from my research, 128 x 64 resolution displays of this brand usually have this specific address
  // If the display fails, we display a faliure message and have an infinite loop there (error)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    // infinite loop to show error
    for(;;);
  }

  // clears any data from the screen buffer
  display.clearDisplay();

  // set text size
  display.setTextSize(2);

  // set text color
  display.setTextColor(SSD1306_WHITE);

  // begin writing at the left most part of the screen (x = 0) with 20 pixel spce from the top (y = 20)
  display.setCursor(0, 20);

  // print message and add line break at the end
  display.println("Hello");
  
  // print message and add line break at the end
  display.println("World!");

  // everything above this line just loads information into the memory, this command actually displays it
  display.display();
}

// there's nothing in the loop because this is a static program, we don't need anything to run many times
void loop() {
  // Nothing here
}
