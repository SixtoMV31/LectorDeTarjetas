const int buttonPin = 23;   
int buttonState = HIGH;     
int lastButtonState = HIGH; 
unsigned long pressedTime = 0;  
void setup() {
  Serial.begin(115200);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.println("Iniciando...");
}

void loop() {
  buttonState = digitalRead(buttonPin);

  if (buttonState == LOW && lastButtonState == HIGH) {
    pressedTime = millis();
  }
  else if (buttonState == HIGH && lastButtonState == LOW) {
    unsigned long pressDuration = millis() - pressedTime;

    if (pressDuration >= 3000) {
      Serial.println("Entrando en MODO CONFIGURACIÓN...");
    } 
    else if (pressDuration<3000){
      Serial.println("Modo normal ejecutándose...");
    }
  }

  lastButtonState = buttonState;
}