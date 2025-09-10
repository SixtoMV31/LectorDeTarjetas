#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Preferences.h>  //este es para poder guardar en la memoria del ESP32

//PINES DEL BOTON
const int buttonPin = 23;
int buttonState = HIGH;
int lastButtonState = HIGH;
unsigned long tiempoPresionado = 0;


//Configuracion del access point
const char* ssid = "ESP32-Access-Point";
const char* password = "123456789";

AsyncWebServer server(80);
Preferences preferences;

String NAME_WIFI = "";
String PASSWORD_WIFI = "";
String NUMBER_IP = "";
String NUMBER_PORT = "";
const char* PARAM_NAME_RED = "nameRed";
const char* PARAM_PASSWORD_RED = "passwordRed";
const char* PARAM_IP = "ipRed";
const char* PARAM_PORT = "numPuerto";


const char index_html[] PROGMEM = R"rawliteral(
  <!DOCTYPE html>
<html lang='en'>
<head>
    <style>
        body{background-color: #a0c9c6;}.cuadro{display: flex;flex-direction: column;justify-content: center;align-items: center;background-color: #63858e;padding: 20px;border: 1px solid rgb(0, 0, 0);max-width: 600px;width: 80%;margin: 0 auto;border-radius: 20px;}.input-box{
          font-family: sans-serif;font-size: 20px;display: flex;justify-content: space-between;align-items: center;width: 100%;border: 2px solid rgb(5, 6, 8);padding: 5px;margin: 10px 0;border-radius: 20px;}.input-box label{color: #000000;margin-right: 10px;}
        .input-box input{background-color: #a0c9c6;color: #000000;border: 1px solid black;padding: 3px;border-radius: 20px;}.guardar button{background-color: #a0c9c6;width: 100px;height: 40px;font-size: 20px;border-radius: 10px;}
    </style>
    <meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>ESP32</title></head><body><div class='cuadro'><h1>Configuracion del lector</h1> <br><form action='/get'><div class='input-box'><label>Ingrese el nombre de la red </label> <br><input name='nameRed' class='text' ></div><div class='input-box'><label>Ingrese la contraseña</label>
    <br><input name='passwordRed' class='password'></div><div class='input-box'><label> Ingrese IP</label><input name='ipRed' type='tex'></div><div class='input-box'><label>Ingrese el numero de puerto</label><input name='numPuerto' class='txt'></div><div class='guardar'><button type='submit'>Guardar</button></div></form></div></body></html>
)rawliteral";
//Nos manda que la pagina no esta funcionando
void notFound(AsyncWebServerRequest* request) {
  request->send(404, "text/plain", "Not found");
}
void starConfigMode(){
  Serial.println("--- >MODO CONFIGURACION <---");
  WiFi.mode(WIFI_AP);  // el AP es para convertir el ESP32 en un punto de acceso
  WiFi.softAP(ssid, password); //Pasamos como parametro el nombre de nuestro punto de acceso y nuestra contraseña
  IPAddress IP = WiFi.softAPIP();
  Serial.print("Nombre de la red: "); Serial.println(ssid);
  Serial.print("Contraseña: "); Serial.println(password);
  Serial.print("IP del servidor: "); Serial.println(IP);
  Serial.println("Ve a: http://192.168.4.1");
   server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(200, "text/html", index_html);
  });

  server.on("/get", HTTP_GET, [](AsyncWebServerRequest* request) {
    if (request->hasParam(PARAM_NAME_RED)) NAME_WIFI=request->getParam(PARAM_NAME_RED)->value();//Recibimos el nombre de nuestra red desde la pagina de configuracion
    if (request->hasParam(PARAM_PASSWORD_RED)) PASSWORD_WIFI=request->getParam(PARAM_PASSWORD_RED)->value();//Recibimos la contraseña de nuestra red desde la pagina de configuracion
    if (request->hasParam(PARAM_IP)) NUMBER_IP=request->getParam(PARAM_IP)->value();//Recibimos el ip desde la pagina de configuracion
    if (request->hasParam(PARAM_PORT)) NUMBER_PORT=request->getParam(PARAM_PORT)->value();//Recibimos el puerto desde la pagina de configuracion
    preferences.begin("mi_config", false);//Guardamos las variables que recibimos en la memoria del ESP32
    preferences.putString("wifi_name", NAME_WIFI);
    preferences.putString("wifi_pass", PASSWORD_WIFI);
    preferences.putString("ip_addr", NUMBER_IP);
    preferences.putString("port", NUMBER_PORT);
    preferences.end(); //Finalizamos la insersion de datos

    request->send(200, "text/html", "Datos Guardados <br><a href=\"/\">Volver a </a>");
    Serial.println("Datos Guardados Correctamente"); //Redirigimos a una pagina donde dice que los datos se guardaron correctamente
    Serial.print("Reiniciando en 3 segundos....");
    delay(30000);
    ESP.restart();
  });
  server.onNotFound(notFound);
  server.begin();
}

void modoNormal(){
  preferences.begin("mi_config",true);
  NAME_WIFI=preferences.getString("wifi_name","");
  PASSWORD_WIFI=preferences.getString("wifi_pass","");
  NUMBER_IP=preferences.getString("ip_addr","");
  NUMBER_PORT=preferences.getString("port","");
  preferences.end();
  Serial.println("Datos guardados en memoria");
  Serial.print("SSID: "); Serial.println(NAME_WIFI);
  Serial.print("PASSWORD: "); Serial.println(PASSWORD_WIFI);
  Serial.print("DIRECCION IP: "); Serial.println(NUMBER_IP);
  Serial.print("PUERTO: "); Serial.println(NUMBER_PORT);

  Serial.print("INTENTANDO CONECTAR");
  WiFi.mode(WIFI_STA); //Configuramos el ESP32 como modo STACION  que es para conectarnos a una red
  WiFi.begin(NAME_WIFI,PASSWORD_WIFI);
  while(WiFi.status()!= WL_CONNECTED){
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nConectando a la Red");
}

void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.println("ESP32 listo. Mantén el botón >3s para entrar en configuración.");
}

void loop() {
  buttonState= digitalRead(buttonPin);
  if (buttonState==LOW && lastButtonState == HIGH){
    tiempoPresionado=millis();
  }
  else if (buttonState== HIGH && lastButtonState==LOW){
    unsigned long pressDuration=millis()-tiempoPresionado;
    if (pressDuration>=3000){
      starConfigMode();
    }
    else{
      modoNormal();
    }
  }
  lastButtonState=buttonState;
}
