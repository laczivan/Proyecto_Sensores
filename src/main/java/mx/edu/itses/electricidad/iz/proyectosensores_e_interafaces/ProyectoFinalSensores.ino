#include <DHT.h>
#include <Keypad.h>

//dht11
#define PIN_SENSOR_DHT11 2
#define TIPO_SENSOR_DHT11 DHT11
DHT Objeto_DHT(PIN_SENSOR_DHT11, TIPO_SENSOR_DHT11);

//ir
const int PIN_SENSOR_IR_PROXIMIDAD = 3;
//pa que jale
String EAX = "";//estado anterio x joy
String EAY = "";//estado anterio y joy
String EAP = "";//estado anterior pulsador joy
// Teclado Matricial 4x4
const byte NUMERO_FILAS = 4;
const byte NUMERO_COLUMNAS = 4;
char Mapa_Teclas[NUMERO_FILAS][NUMERO_COLUMNAS] = {
  { '1', '2', '3', 'K' },
  { '4', '5', '6', 'F' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};
byte Pines_Filas_Teclado[NUMERO_FILAS] = { 7, 6, 5, 4 };
byte Pines_Columnas_Teclado[NUMERO_COLUMNAS] = { 13, 12, 11, 10 };
Keypad Objeto_Teclado = Keypad(makeKeymap(Mapa_Teclas), Pines_Filas_Teclado, Pines_Columnas_Teclado, NUMERO_FILAS, NUMERO_COLUMNAS);

//joystick
const int PIN_JOYSTICK_VALOR_X = A0;
const int PIN_JOYSTICK_VALOR_Y = A1;
const int PIN_JOYSTICK_PULSADOR = A2;

float Temperatura_Valor = 0.0;
float Humedad_Valor = 0.0;
int Joystick_ValorX = 512;
int Joystick_ValorY = 512;
int Joystick_Pulsador_Estado = LOW;

bool Estado_Alerta_IR = false;

const String CLAVE_CORRECTA = "123D";
String Clave_Ingresada = "";
bool Sistema_Desbloqueado = false;

void setup() {
  Serial.begin(9600);
  Objeto_DHT.begin();
  pinMode(PIN_SENSOR_IR_PROXIMIDAD, INPUT);
  pinMode(PIN_JOYSTICK_PULSADOR, INPUT);
  delay(2000);
  Serial.flush();

  Solicitar_Contrasena();
  Serial.println("Iniciando monitoreo");
}

void loop() {
  if (!Sistema_Desbloqueado) return;

  Leer_Valores_Sensores();
  Logica_Alarma_IR();
  Enviar_Datos_A_Java();
  Enviar_Joystick_A_Java();

  delay(100);
}

void Solicitar_Contrasena() {
  Serial.println("Ingrese 4 caracteres (123D):");

  while (!Sistema_Desbloqueado) {
    char Tecla_Presionada = Objeto_Teclado.getKey();

    if (Serial.available() > 0) {
      char incomingByte = Serial.read();
      Clave_Ingresada += incomingByte;
    }

    if (Tecla_Presionada != NO_KEY) {
      Clave_Ingresada += Tecla_Presionada;
    }

    if (Clave_Ingresada.length() == CLAVE_CORRECTA.length()) {
      if (Clave_Ingresada == CLAVE_CORRECTA) {
        Sistema_Desbloqueado = true;
        Serial.println("CC");
      } else {
        Serial.println(Clave_Ingresada);
        Clave_Ingresada = "";
        Serial.println("IN");
      }
    }

    delay(50);
  }
}

void Leer_Valores_Sensores() {
  Humedad_Valor = Objeto_DHT.readHumidity();
  Temperatura_Valor = Objeto_DHT.readTemperature();

  if (isnan(Humedad_Valor) || isnan(Temperatura_Valor)) return;

  Joystick_ValorX = analogRead(PIN_JOYSTICK_VALOR_X);
  Joystick_ValorY = analogRead(PIN_JOYSTICK_VALOR_Y);
  Joystick_Pulsador_Estado = digitalRead(PIN_JOYSTICK_PULSADOR);
}

void Logica_Alarma_IR() {
  Estado_Alerta_IR = (digitalRead(PIN_SENSOR_IR_PROXIMIDAD) == LOW);
}

void Enviar_Datos_A_Java() {
  if (Temperatura_Valor < 20) {
    Serial.println("TB");
  } else if (Temperatura_Valor >= 20.1 && Temperatura_Valor <= 22) {
    Serial.println("TN");
  } else {
    Serial.println("TA");
  }

  Serial.println(Estado_Alerta_IR ? "IP" : "IA");
}
//const int jcmin = 400;
//const int jcmax = 600;
void Enviar_Joystick_A_Java() {
String ex = "";
String ey = "";
String ep = "";
  if (Joystick_ValorX < 400) {
  Serial.println("JXI");
  } else if (Joystick_ValorX > 600) {
  Serial.println("JXD");
  }

  if (Joystick_ValorY < 400) {
    Serial.println("JYA");
  } else if (Joystick_ValorY > 600) {
    Serial.println("JYAB");
  }
//pulsadsor
  //if (Joystick_Pulsador_Estado == HIGH) {
    //Serial.println("JHIGH");
  //} else {
   // Serial.println("JLOW");
  //}
  if(Joystick_Pulsador_Estado == HIGH){
    ep = "JHIGH";
  }else{
    ep= "JLOW";
  }

 if (ex != "" && ex != EAX) {
    Serial.println(ex);
    EAX = ex;
  }
  if (ey != "" && ey != EAY) {
    Serial.println(ey);
    EAY = ey;
  }

  if (ep != EAP) {
    Serial.println(ep);
    EAP = ep;
  }

}