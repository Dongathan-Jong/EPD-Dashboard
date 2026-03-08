#include <GxEPD2_BW.h>
#include <SPI.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <esp_wpa2.h>

#define EPD_CS   15
#define EPD_DC   27
#define EPD_RST  26
#define EPD_BUSY 25
#define SPI_MOSI 14
#define SPI_CLK  13

GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> epaper(
  GxEPD2_750_T7(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY)
);

const char* ssid = 
const char* username =
const char* password = 

void setup() 
{
  Serial.begin(115200);


  SPI.begin(SPI_CLK, -1, SPI_MOSI, EPD_CS);

  epaper.init(115200, true, 2, false);

  epaper.setRotation(0);
  epaper.setFont(&FreeMonoBold9pt7b);
  epaper.setTextColor(GxEPD_BLACK);
  epaper.setFullWindow();
  epaper.firstPage();

  connectingToWifi();
}

void loop()
{
  rectangle1();
  delay(15000);
  rectangle2();
  delay(15000);
}

void connectingToWifi()
{
  do
  {
    epaper.fillScreen(GxEPD_WHITE);
    epaper.setCursor(100,100);
    epaper.write("Connecting to WiFi");
  }
  while(epaper.nextPage());

  WiFi.disconnect(true);
  WiFi.mode(WIFI_STA);

  esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)username, strlen(username));
  esp_wifi_sta_wpa2_ent_set_username((uint8_t *)username, strlen(username));
  esp_wifi_sta_wpa2_ent_set_password((uint8_t *)password, strlen(password));

  esp_wifi_sta_wpa2_ent_enable();

  WiFi.begin(ssid);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Connected!");

  do
  {
    epaper.fillScreen(GxEPD_WHITE);
    epaper.setCursor(100,100);
    epaper.write("Connected to WiFi!");
  }
  while(epaper.nextPage());
  
}

void rectangle1()
{
  do
  {
    epaper.fillScreen(GxEPD_WHITE);
    epaper.fillRect(50,50,700,380, GxEPD_BLACK);
  }
  while(epaper.nextPage());
  epaper.hibernate();
}

void rectangle2()
{
  do
  {
    epaper.fillScreen(GxEPD_WHITE);
    epaper.fillRect(100,100,600,280, GxEPD_BLACK);
  }
  while(epaper.nextPage());
  epaper.hibernate();
}
