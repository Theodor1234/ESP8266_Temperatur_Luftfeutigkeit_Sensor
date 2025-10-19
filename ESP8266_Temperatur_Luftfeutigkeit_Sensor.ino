#include <DHT.h>

#include <DallasTemperature.h>
#include <OneWire.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>


const char* ssid = "FRITZ!Box Fon WLAN 7240";
const char* password = "5508233192871788";


#define ONE_WIRE_BUS D4

#define DHTPIN0 D1
#define DHTPIN1 D2
#define DHTPIN2 D3
#define DHTPIN4 D5
#define DHTPIN5 D6
#define DHTPIN6 D7
#define DHTPIN7 D8

#define DHTTYPE DHT22


OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature DS18B20(&oneWire);

HTTPClient sender;
WiFiClient wifiClient;

DHT dht0(DHTPIN0, DHTTYPE);
DHT dht1(DHTPIN1, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE);
DHT dht4(DHTPIN4, DHTTYPE);
DHT dht5(DHTPIN5, DHTTYPE);
DHT dht6(DHTPIN6, DHTTYPE);
DHT dht7(DHTPIN7, DHTTYPE);

String ID = "2";

float temp, hum, temperature;


void setup() {
  Serial.begin(74880);
  delay(500);
  Serial.print("start");

  DS18B20.begin();
  dht0.begin();
  dht1.begin();
  dht2.begin();
  dht4.begin();
  dht5.begin();
  dht6.begin();
  dht7.begin();
  

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.print("Connect to Wifi ");

  WiFi.begin(ssid, password);
  delay(500);
  
  for (int i = 0; i <40 && WiFi.status() != WL_CONNECTED; i++ ){
    Serial.println(WiFi.status());
    if (WiFi.status() == WL_NO_SHIELD) {
      Serial.println("WL_NO_SHIELD");
    }
    if (WiFi.status() == WL_IDLE_STATUS) {
      Serial.println("WL_IDLE_STATUS");
    }
    if (WiFi.status() == WL_NO_SSID_AVAIL) {
      Serial.println("WL_NO_SSID_AVAIL");
    }
    if (WiFi.status() == WL_SCAN_COMPLETED) {
      Serial.println("WL_SCAN_COMPLETED");
    }
    if (WiFi.status() == WL_CONNECT_FAILED) {
      Serial.println("WL_CONNECT_FAILED");
    }
    if (WiFi.status() == WL_CONNECTION_LOST) {
      Serial.println("WL_CONNECTION_LOST");
    }
    if (WiFi.status() == WL_DISCONNECTED) {
      Serial.println("WL_DISCONNECTED");
    }

    delay(500);
    Serial.println(i);

  }



  //delay(4000);
  Serial.println(WiFi.status());
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void senden(String Name, float Wert, bool IstTemperatur) {

  String controller;
  String stringwert = String(Wert, 3);

  if (IstTemperatur == true) {
    controller = "addTemperature";
  } else {
    controller = "addHumidity";
  }

  String URL = "http://192.168.178.20:5005/api/HomeKitLog/" + controller + "?accessoryName=" + Name + "&value=" + stringwert + "&source=Theotest"+ID;


  if (sender.begin(wifiClient, URL)) {

    Serial.println(URL);

    int httpCode = sender.GET();
    Serial.println(httpCode);

    if (httpCode > 0) {

      if (httpCode == 200) {

        String payload = sender.getString();
        // Hier kann mit dem Wert weitergearbeitet werden
        // ist aber nicht unbedingt notwendig
        Serial.println(payload);
        digitalWrite(LED_BUILTIN, HIGH);
        delay(100);
        digitalWrite(LED_BUILTIN, LOW);
      } else {
        // Falls HTTP-Error
        Serial.print("HTTP-Error: " +  String(httpCode));

      }
    } else {
      Serial.printf("[HTTP] GET... failed, error: %s\n", sender.errorToString(httpCode).c_str());
    }
    sender.end();

  }
}

void loop() {
  byte i;
  byte j;
  DeviceAddress addr;
  String Device;

  Serial.println(".");


  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);
    digitalWrite(LED_BUILTIN, LOW);
    for (j = 0;  j < DS18B20.getDeviceCount(); j++) {


      DS18B20.getAddress(addr, j);
      String name;
      // Adress-Bytes als Hexadezimalwerte ausgeben
      for (i = 0; i < sizeof(DeviceAddress); i++) {
        //Serial.write(' ');

        if (addr[i] < 16) {
          //Serial.print("0");  // ggf. führende Null ergänzen
          name = name + "0";
        }

        //Serial.println(addr[i], HEX);
        name = name + addr[i];
      }



      DS18B20.requestTemperatures();
      //Serial.print("; Temperatur: ");
      //Serial.print(DS18B20.getTempC(addr), 1);
      //Serial.println(" °C");
      DS18B20.requestTemperatures();

      senden(name, DS18B20.getTempC(addr),  true);



    }
    Serial.println("");
    Serial.println("");
    Serial.println("");
    Serial.println("");
    Serial.println("");
    Serial.println("");
    Serial.println("");
    Serial.println("_________________________________________________________________________");

    if ( dht7.readTemperature() > 0 ) {
      Serial.println("0: " + String(dht7.readTemperature(),2));
      senden("Temperatur"+ID+"Sensor0", dht7.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor0", dht7.readHumidity(),  false);
      Serial.println("_________________");
    }
    
    if ( dht6.readTemperature() > 0 ) {
      Serial.println("1: " + String(dht6.readTemperature(),2));
      senden("Temperatur"+ID+"Sensor1", dht6.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor1", dht6.readHumidity(),  false);
      Serial.println("_________________");
    }
    if ( dht5.readTemperature() > 0 ) {
      Serial.println("2: " + String(dht5.readTemperature(),2));
      senden("Temperatur"+ID+"Sensor2", dht5.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor2", dht5.readHumidity(),  false);
      Serial.println("_________________");
    }

    if ( dht4.readTemperature() > 0 ) {
      Serial.println("3: " + String(dht4.readTemperature(),2));
      senden("Temperatur"+ID+"Sensor3", dht4.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor3", dht4.readHumidity(),  false);
      Serial.println("_________________");
    }

    if ( dht2.readTemperature() > 0 ) {
      Serial.println("4: " + String(dht2.readTemperature(),2));
      senden("Temperatur"+ID+"Sensor4", dht2.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor4", dht2.readHumidity(),  false);
      Serial.println("_________________");
    }

    if ( dht1.readTemperature() > 0 ) {
      Serial.println("5: " + String(dht1.readTemperature()));
      senden("Temperatur"+ID+"Sensor5", dht1.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor5", dht1.readHumidity(),  false);
      Serial.println("_________________________");
    }

    if ( dht0.readTemperature() > 0 ) {
      Serial.println("6: " + String(dht0.readTemperature()));
      senden("Temperatur"+ID+"Sensor6", dht0.readTemperature(),  true);
      senden("Luftfeutigkeit"+ID+"Sensor6", dht0.readHumidity(),  false);
      Serial.println("_________________");
    }

  }
  

digitalWrite(LED_BUILTIN, HIGH);
  //ESP.deepSleep(30e6);
    delay(300*1000);
  Serial.println("deepSleepend");
  

}
