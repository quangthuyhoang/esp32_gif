/*
 * This ESP32 code is created by esp32io.com
 *
 * This ESP32 code is released in the public domain
 *
 * For more detail (instruction and wiring diagram), visit https://esp32io.com/tutorials/esp32-oled
 */
#include <SD.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Button2.h"

#define SCREEN_WIDTH 128 // OLED width,  in pixels
#define SCREEN_HEIGHT 64 // OLED height, in pixels
#define BUTTON_PIN 27 // BUTTON COUNTER PIN
#define BUTTON_PIN_2 26 // BUTTON COUNTER PIN UP
unsigned long lastCount = 0;
const char* menuOptions[] = {"Menu Item 1", "Menu Item 2"};
int selectedOption = 1;

// create an OLED display object connected to I2C
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
// ezButton upButton(BUTTON_PIN);  // create ezButton object that attach to the ESP32 pin GPIO27
// ezButton downButton(BUTTON_PIN_2);  // create ezButton object that attach to the ESP32 pin GPIO2
Button2 upButton;  // create Button2 object that attach to the ESP32 pin GPIO27
Button2 downButton;  // create Button2 object that attach to the ESP32 pin GPIO2

void pressedUp(Button2& btn) {
/*
 callback handler for button2 press 
*/
    Serial.println("pressed up");
    selectedOption = (selectedOption - 1 + 2) % 2;
    oled.clearDisplay(); // clear display
    oled.setCursor(0, 10);
    Serial.println(selectedOption);

    oled.println("esp32io.com <---"); // set text
    oled.println("Menu Item 2"); // set text
    
    oled.display();  
}
void pressedDown(Button2& btn) {
/*
 callback handler for button2 press 
*/
    Serial.println("pressed down");
    selectedOption = (selectedOption - 1 + 2) % 2;

    oled.clearDisplay(); // clear display
    oled.setCursor(0, 10);
    Serial.println(selectedOption);

    oled.println("esp32io.com"); // set text
    oled.println("Menu Item 2 <---"); // set text
    
    oled.display();  
}

void setup() {
  Serial.begin(115200);

  // initialize OLED display with I2C address 0x3C
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("failed to start SSD1306 OLED"));
    while (1);
  }
  
  Serial.println("OLED begun");

  // Show image buffer on the display hardware.
  // Since the buffer is intialized with an Adafruit splashscreen
  // internally, this will display the splashscreen.
  oled.display();
  delay(1000);
  
  Serial.println("IO test");
  oled.clearDisplay(); // clear display

  oled.setTextSize(1);         // set text size
  oled.setTextColor(WHITE);    // set text color
  oled.setCursor(0, 10);       // set position to display
  oled.println("esp32io.com"); // set text
  oled.println("Menu Item 2"); // set text
  oled.display();              // display on OLED

  upButton.begin(BUTTON_PIN_2);
  downButton.begin(BUTTON_PIN);
  upButton.setTapHandler(pressedUp);
  downButton.setTapHandler(pressedDown);
}

void loop() {
  upButton.loop(); // MUST call the loop() function first
  downButton.loop(); // MUST call the loop() function first

}
