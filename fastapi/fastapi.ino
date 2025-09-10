#include <WiFi.h> // son las librerias que se ocupan para conectar el esp32 a wifi
#include <HTTPClient.h> //libreria utilizada para poder hacer las consultas

const char* SSID = "TESALIA_LAB";
//const char* SSID = "FastNet-2.4";  //esto es el nombre de la red  la que estas conectado OJO si tienes entre 5g y 2.4 utiliza la 2.4
//const char* PASSWORD = "1234567890"; // contraseña de tu red wifi
const char* PASSWORD = "tes@li4&";
const String SERVER ="http://192.168.80.115:8000/guardar-alumnos"; // esto es la ip local de tu computadora, si no sabes cual es ingresa al
//CMD y coloca ipconfig, 800 es el puerto en el cual esta corriendo el api, guardar alumnos es el nombre de tu Post en python
unsigned long tiempo=0; // estamos inicializando un tiempo en 0
unsigned long tiempoEspera = 10000; // cada 10 segundos envia una consulta

void initWiFi() {
  WiFi.mode(WIFI_STA); // esto es para poner el wifi en modo estacion y pueda conectarse
  WiFi.begin(SSID, PASSWORD); //le pasa como parametros la contraseña y el nombre de la red 
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.'); // aqui intentamos hacer la conexion cada segundo si ni logra conectarse cuelve a intentar
    delay(1000);
  }
  Serial.println("\nConectado a la red WiFi!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP()); //si logra conectarse nos manda el mensaje que se conecto junto con nuestra direccion Ip del ESP32
}

void setup() {
  Serial.begin(115200);
  initWiFi();  
}

void loop() {
  if ((millis() - tiempo ) > tiempoEspera){ // si pasa mas de 10 segundos entra a nuestro segundo If
    if (WiFi.status()==WL_CONNECTED){
      WiFiClient client; //estos son funciones de nuestra libreria 
      HTTPClient http;
      http.begin(client,SERVER);
      http.addHeader("Content-Type", "application/json"); //estamos mandando la consulta tipo json
      String httpRequestData = "{\"nombre\":\"Parce\"}"; //el dato que estamos enviando es nombre:rogelio
      
      int httpResponseCode=http.POST(httpRequestData); //se hace la consulta de tipo Post con el json como parametro
      if (httpResponseCode > 0) { //si el response es mayor a 0 quiere decir que la consulta se realizo y nos devolvera el json con los datos
        String response = http.getString();
        Serial.println("Respuesta: " + response);
        Serial.println("Código: " + String(httpResponseCode));
      } else {
        Serial.println("Error: " + String(httpResponseCode)); //de lo contrario nos mandara un error 
      }
      http.end(); // Cerramos la consulta, siempre es importante cerrarla para evitar futuros conflictos
    }
    else {
      Serial.println("Wifi disconected");
    }
    tiempo=millis();
  }
}
