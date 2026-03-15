#include <GxEPD2_BW.h>
#include <SPI.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <esp_wpa2.h>
#include <WiFiClientSecure.h>

// EPAPER SCREEN PINS
#define EPD_CS   15
#define EPD_DC   27
#define EPD_RST  26
#define EPD_BUSY 25
#define SPI_MOSI 14
#define SPI_CLK  13

GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> epaper(
  GxEPD2_750_T7(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY)
);

const char* ssid = "";
const char* username = "";
const char* password = "";

const char* appsScript = "";

WiFiClientSecure client;
HTTPClient http;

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
  updateBoard();
  esp_sleep_enable_timer_wakeup(600 * 1000000);
  esp_deep_sleep_start();
}

void updateBoard()
{
  int currentIndex = 0;
  int indicies[] = {0, 0, 0, 0};
  String eventData[] = {"", "", "", "", ""};

  String payload = "";
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  client.setInsecure();

  http.begin(client, appsScript);

  int httpCode = http.GET();

  if (httpCode > 0)
  {
    payload = http.getString();
    Serial.println(payload);
  }
  else
  {
    Serial.println(httpCode);
  }

  http.end();


  for(int i = 0; i < payload.length(); i++)
  {
    if (payload.charAt(i) == ',')
    {
      indicies[currentIndex] = i;
      currentIndex++;
    }
  }
  
  for(int i = 0; i < 4; i++)
  {
    Serial.println(indicies[i]);
  }

  eventData[0] = payload.substring(0, indicies[0]);
  eventData[1] = payload.substring(indicies[0] + 2, indicies[1]);
  eventData[2] = payload.substring(indicies[1] + 2, indicies[2]);
  eventData[3] = payload.substring(indicies[2] + 2, indicies[3]);
  eventData[4] = payload.substring(indicies[3] + 2);


  do
  {
    epaper.fillScreen(GxEPD_WHITE);
    epaper.setCursor(50, 50);
    epaper.write("Event: ");
    epaper.write(eventData[0].c_str());
    epaper.setCursor(50, 80);
    epaper.write("Date: ");
    epaper.write(eventData[1].c_str());
    epaper.setCursor(50, 110);
    epaper.write("Time: ");
    epaper.write(eventData[2].c_str());
    epaper.setCursor(50, 140);
    epaper.write("Time: ");
    epaper.write(eventData[3].c_str());
    epaper.setCursor(50, 170);
    epaper.write("Time: ");
    epaper.write(eventData[4].c_str());
  }
  while(epaper.nextPage());

  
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
