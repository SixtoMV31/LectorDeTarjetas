

const int buttonPin=23
const char* ssid = "ESP32-Access-Point";
const char* password = "123456789";

AsyncWebServer server(80);
Preferences preferences;  // esto es para manejar la memoria


// REPLACE WITH YOUR NETWORK CREDENTIALS





}

void setup() {
  Serial.begin(115200);
  preferences.begin("mi_config", false);
  NAME_WIFI = preferences.getString("wifi_name", "");
  PASSWORD_WIFI = preferences.getString("wifi_pass", "");
  NUMBER_IP = preferences.getString("ip_addr", "");
  NUMBER_PORT = preferences.getString("port", "");
  preferences.end();

  delay(100);
  //WiFi.mode(WIFI_STA); esto es cuando queremos conectarnos a una red
  //WiFi.begin(ssid, password);

  

  //if (WiFi.waitForConnectResult() != WL_CONNECTED) {
  // Serial.println("WiFi Failed!");
  // return;
  //}
  //Serial.println();
  //Serial.print("IP Address: ");
  //Serial.println(WiFi.localIP());


  // Send web page with input fields to client
 

  // Send a GET request to <ESP_IP>/get?input1=<inputMessage>
  
    //esto es para guardar en la memoria del esp32
    
}

void loop() {
  /* static unsigned long ultimo_print = 0;
  if (millis() - ultimo_print > 5000) {
    Serial.println("--- Configuración actual ---");
    Serial.println("WiFi: " + NAME_WIFI);
    Serial.println("IP: " + NUMBER_IP);
    Serial.println("Puerto: " + NUMBER_PORT);
    ultimo_print = millis();
  }*/
}