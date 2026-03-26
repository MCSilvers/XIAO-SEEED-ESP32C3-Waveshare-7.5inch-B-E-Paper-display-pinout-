#include <SPI.h>
#include <GxEPD2_3C.h>
#include <Fonts/FreeMonoBold18pt7b.h>
// Correct GPIO mapping for XIAO ESP32-C3
static const int EPD_CS   = 20;  // D7
static const int EPD_DC   = 6;   // D4
static const int EPD_RST  = 7;   // D5
static const int EPD_BUSY = 5;   // D3
static const int EPD_PWR  = 2;   // D0
static const int EPD_SCK  = 8;   // D8
static const int EPD_MOSI = 10;  // D10
SPIClass hspi(FSPI);
// Exact driver for your panel
GxEPD2_3C<GxEPD2_750c_GDEY075Z08, GxEPD2_750c_GDEY075Z08::HEIGHT> display(
 GxEPD2_750c_GDEY075Z08(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY)
);
static void epdPowerOn()
{
 pinMode(EPD_PWR, OUTPUT);
 digitalWrite(EPD_PWR, HIGH);
 delay(300);
}
static void epdPowerOff()
{
 digitalWrite(EPD_PWR, LOW);
 delay(100);
}
void drawCenteredText(const char* text, int16_t y, uint16_t color)
{
 int16_t tbx, tby;
 uint16_t tbw, tbh;
 display.setTextColor(color);
 display.getTextBounds(text, 0, y, &tbx, &tby, &tbw, &tbh);
 int16_t x = (display.width() - tbw) / 2;
 display.setCursor(x, y);
 display.print(text);
}
void setup()
{
 Serial.begin(115200);
 delay(1500);
 Serial.println("ITCommons display test");
 epdPowerOn();
 hspi.begin(EPD_SCK, -1, EPD_MOSI, EPD_CS);
 display.epd2.selectSPI(hspi, SPISettings(500000, MSBFIRST, SPI_MODE0));
 display.init(115200, true, 2, false);
 // Horizontal / landscape
 display.setRotation(0);   // if upside down, change to 2
 display.setFullWindow();
 display.firstPage();
 do
 {
   display.fillScreen(GxEPD_WHITE);
   display.setFont(&FreeMonoBold18pt7b);
   drawCenteredText("ITCommons is open", 180, GxEPD_BLACK);
   drawCenteredText("ITCommons is closed", 320, GxEPD_RED);
 }
 while (display.nextPage());
 Serial.println("Refresh done");
 delay(5000);
 display.hibernate();
 epdPowerOff();
 Serial.println("Sleeping");
}
void loop() {}