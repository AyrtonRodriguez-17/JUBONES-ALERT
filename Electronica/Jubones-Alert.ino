/*
  ==========================================
       SISTEMA DE MONITOREO DEL RIO JUBONES
       MICROCONTROLADOR: ESP32
       VERSION ADAPTADA PARA WOKWI
  ==========================================

  COMPONENTES:
  - Sensor ultrasonico HC-SR04
  - LED verde
  - LED amarillo
  - LED rojo
  - Buzzer

  IMPORTANTE:
  - WiFi de Wokwi: Wokwi-GUEST
  - Contrasena WiFi: vacia
  - Canal: 6
  - Reemplaza los tres valores de Firebase por tus credenciales
    ACTUALIZADAS. No compartas este archivo con las credenciales.
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>
#include <ESP32Servo.h>
#include <OneWire.h>
#include <DallasTemperature.h>
// ==========================================
// 1. CONFIGURACION WIFI PARA WOKWI
// ==========================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

bool conectarWiFi() {

  Serial.println("\n========== PRUEBA WIFI ==========");

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);

  Serial.println("Buscando Wokwi-GUEST...");

  WiFi.begin("Wokwi-GUEST", "", 6);

  unsigned long inicio = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - inicio < 30000) {

    Serial.print("Estado WiFi: ");
    Serial.println(WiFi.status());

    delay(1000);
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WIFI CONECTADO");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());

    return true;
  }

  Serial.println("ERROR: NO SE PUDO CONECTAR");
  Serial.print("Codigo de error: ");
  Serial.println(WiFi.status());

  return false;
}
// ==========================================
// 2. CONFIGURACION DE FIREBASE
// ==========================================

// Introduce aqui tus credenciales ACTUALIZADAS.

const char* API_KEY = "#";
const char* EMAIL_ESP32 = "#";
const char* PASSWORD_ESP32 = "#";

const char* FIREBASE_DATABASE =
  "https://monitoreoriojubones-default-rtdb.firebaseio.com";

String idToken = "";
String localId = "";

// ==========================================
// 3. VARIABLES DEL SISTEMA
// ==========================================

float distancia = 0;
float nivelAgua = 0;
float distanciaTanqueBomba = 0;
float nivelTanqueBomba = 0;
String estado = "";

// Sensor de temperatura DS18B20
const int PIN_TEMPERATURA = 4;

OneWire oneWire(PIN_TEMPERATURA);
DallasTemperature sensorTemperatura(&oneWire);

float temperaturaAgua = 0;

// Sensor de turbidez (simulado con potenciometro)
const int PIN_TURBIDEZ = 34;
int lecturaTurbidez = 0;
float turbidez = 0;
String estadoTurbidez = "";

// Umbrales del nivel del agua
const float ALTURA_REFERENCIA = 40.0;

const float UMBRAL_NORMAL = 10.0;
const float UMBRAL_PRECAUCION = 20.0;
const float UMBRAL_ALERTA = 30.0;

// Automatizacion de compuerta y bomba
bool bombaEncendida = false;
const int SERVO_PIN = 13;
const int BOMBA_PIN = 23; // Salida hacia driver/MOSFET o LED de simulacion
const int TRIG_BOMBA = 19;
const int ECHO_BOMBA = 21;
const float ALTURA_TANQUE_BOMBA = 40.0; // AJUSTAR a la altura real del tanque
const float NIVEL_ALTO_BOMBA = 25.0;    // Enciende la bomba
const float NIVEL_BAJO_BOMBA = 15.0;     // Apaga la bomba
const int SERVO_CERRADO = 0;
const int SERVO_ABIERTO = 90;
Servo compuerta;

// ==========================================
// 4. AUTENTICACION CON FIREBASE
// ==========================================

bool autenticarFirebase() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Sin WiFi: no se puede autenticar");
    return false;
  }

  WiFiClientSecure clienteSeguro;
  clienteSeguro.setInsecure();

  HTTPClient http;

  String url =
    "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword?key=";
  url += API_KEY;

  if (!http.begin(clienteSeguro, url)) {
    Serial.println("No se pudo iniciar la conexion HTTPS con Firebase");
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  StaticJsonDocument<256> documento;
  documento["email"] = EMAIL_ESP32;
  documento["password"] = PASSWORD_ESP32;
  documento["returnSecureToken"] = true;

  String datos;
  serializeJson(documento, datos);

  int codigo = http.POST(datos);
  String respuestaHTTP = http.getString();

  if (codigo == 200) {
    DynamicJsonDocument respuesta(2048);
    DeserializationError error = deserializeJson(respuesta, respuestaHTTP);

    if (!error) {
      idToken = respuesta["idToken"].as<String>();
      localId = respuesta["localId"].as<String>();

      if (idToken.length() > 0) {
        Serial.println("Firebase: autenticacion exitosa");
        Serial.println("ESP32 identificado correctamente");
        http.end();
        return true;
      }
    }

    Serial.println("Firebase respondio, pero no se pudo leer el token");
  } else {
    Serial.print("Error de autenticacion. Codigo HTTP: ");
    Serial.println(codigo);
    Serial.println(respuestaHTTP);
  }

  http.end();
  return false;
}

// ==========================================
// 5. OBTENER FECHA Y HORA
// ==========================================

String obtenerFechaHora() {
  struct tm tiempo;

  if (!getLocalTime(&tiempo, 5000)) {
    return "Fecha no disponible";
  }

  char fechaHora[25];

  strftime(
    fechaHora,
    sizeof(fechaHora),
    "%d/%m/%Y %H:%M:%S",
    &tiempo
  );

  return String(fechaHora);
}

// ESTADO DEL SISTEMA DE ILUMINACION
bool lucesEncendidas = false;
String estadoIluminacion = "DIA";

// ==========================================
// 6. ENVIAR DATOS A FIREBASE
// ==========================================

bool enviarDatosFirebase() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Sin WiFi: no se pueden enviar los datos");
    return false;
  }

  // Si la autenticacion inicial fallo, se vuelve a intentar.
  if (idToken == "") {
    Serial.println("No hay token. Reintentando autenticacion...");
    if (!autenticarFirebase()) {
      Serial.println("ESP32 no esta autenticado");
      return false;
    }
  }

  String fechaHora = obtenerFechaHora();

  StaticJsonDocument<512> documento;

  documento["distancia"] = distancia;
  documento["nivel_agua"] = nivelAgua;
  documento["estado"] = estado;
  documento["fecha_hora"] = fechaHora;
  documento["ultima_actualizacion"] = fechaHora;
  documento["nivel_tanque_bomba"] = nivelTanqueBomba;
  documento["temperatura_agua"] = temperaturaAgua;
  documento["turbidez"] = turbidez;
  documento["estado_turbidez"] = estadoTurbidez;
  documento["estado_compuerta"] = (nivelAgua >= UMBRAL_NORMAL) ? "ABIERTA" : "CERRADA";
  documento["estado_bomba"] = bombaEncendida ? "ENCENDIDA" : "APAGADA";
 documento["estado_iluminacion"] = estadoIluminacion;
 documento["luces_encendidas"] = lucesEncendidas;
 
  String datos;
  serializeJson(documento, datos);

  // Actualizar los datos actuales en Realtime Database.
  WiFiClientSecure clienteSeguro;
  clienteSeguro.setInsecure();

  HTTPClient http;

  String url = String(FIREBASE_DATABASE) +
    "/rio_jubones.json?auth=" + idToken;

  if (!http.begin(clienteSeguro, url)) {
    Serial.println("No se pudo iniciar HTTPS para actualizar los datos");
    return false;
  }

  http.addHeader("Content-Type", "application/json");

  int codigo = http.PATCH(datos);
  String respuestaHTTP = http.getString();

  if (codigo == 200) {
    Serial.println("Datos actuales actualizados correctamente");
    http.end();

    // Guardar una nueva medicion en el historial.
    WiFiClientSecure clienteHistorial;
    clienteHistorial.setInsecure();

    HTTPClient httpHistorial;

    String urlHistorial = String(FIREBASE_DATABASE) +
      "/rio_jubones/historial.json?auth=" + idToken;

    if (!httpHistorial.begin(clienteHistorial, urlHistorial)) {
      Serial.println("No se pudo iniciar HTTPS para el historial");
      return false;
    }

    httpHistorial.addHeader("Content-Type", "application/json");

    int codigoHistorial = httpHistorial.POST(datos);
    String respuestaHistorial = httpHistorial.getString();

    if (codigoHistorial == 200 || codigoHistorial == 201) {
      Serial.println("Medicion guardada en el historial");
      httpHistorial.end();
      return true;
    }

    Serial.print("Error al guardar historial. Codigo HTTP: ");
    Serial.println(codigoHistorial);
    Serial.println(respuestaHistorial);

    httpHistorial.end();
    return false;
  }

  Serial.print("Error al enviar datos. Codigo HTTP: ");
  Serial.println(codigo);
  Serial.println(respuestaHTTP);

  // Un token vencido o invalido se descarta para reautenticar
  // en el siguiente ciclo.
  if (codigo == 401 || codigo == 403) {
    idToken = "";
    Serial.println("Token rechazado. Se intentara autenticar nuevamente.");
  }

  http.end();
  return false;
}

// ==========================================
// 7. CONFIGURACION DE PINES
// ==========================================

const int TRIG = 5;
const int ECHO = 18;

const int LED_VERDE = 25;
const int LED_AMARILLO = 26;
const int LED_ROJO = 27;

const int BUZZER = 14;

// =====================================
// SISTEMA DE ILUMINACIÓN AUTOMÁTICA
// =====================================
#define LDR_PIN 35
#define RELE_LUCES_PIN 22

// ==========================================
// 8. CONFIGURACION INICIAL
// ==========================================

void setup() {
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);
  pinMode(RELE_LUCES_PIN, OUTPUT);

  digitalWrite(RELE_LUCES_PIN, HIGH);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);

  pinMode(BUZZER, OUTPUT);
  pinMode(TRIG_BOMBA, OUTPUT);
  pinMode(ECHO_BOMBA, INPUT);
  pinMode(BOMBA_PIN, OUTPUT);
  digitalWrite(BOMBA_PIN, LOW);

  compuerta.setPeriodHertz(50);
  compuerta.attach(SERVO_PIN, 500, 2400);
  compuerta.write(SERVO_CERRADO);

// Inicializar sensor de temperatura
sensorTemperatura.begin();
Serial.println("Sensor DS18B20 iniciado");

  Serial.println("================================");
  Serial.println(" SISTEMA DE MONITOREO DEL RIO");
  Serial.println("          JUBONES");
  Serial.println("================================");

  if (conectarWiFi()) {
    Serial.println("Internet disponible");

    configTime(-5 * 3600, 0, "pool.ntp.org");

    Serial.println("Sincronizando fecha y hora...");

    struct tm tiempo;
    if (getLocalTime(&tiempo, 10000)) {
      Serial.println(&tiempo, "%d/%m/%Y %H:%M:%S");
    } else {
      Serial.println("No se pudo obtener la fecha y hora");
    }

    Serial.println("Autenticando con Firebase...");

    if (autenticarFirebase()) {
      Serial.println("Conexion con Firebase exitosa");
    } else {
      Serial.println("No se pudo autenticar con Firebase");
    }
  } else {
    Serial.println("Sistema funcionando sin Internet");
  }

  delay(1000);
}

// ==========================================
// 10. MEDIR DISTANCIA
// ==========================================

float medirDistancia(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long tiempo = pulseIn(echoPin, HIGH, 30000);

  if (tiempo == 0) {
    return -1;
  }

  float resultado = tiempo * 0.0343 / 2;
  return resultado;
}

// ==========================================
// 11. CONTROL AUTOMATICO DE COMPUERTA Y BOMBA
// ==========================================

void controlarCompuerta() {
  // NORMAL: compuerta cerrada. PRECAUCION/ALERTA/CRITICO: abierta.
  if (nivelAgua < UMBRAL_NORMAL) {
    compuerta.write(SERVO_CERRADO);
    Serial.println("COMPUERTA: CERRADA (rio en NORMAL)");
  } else {
    compuerta.write(SERVO_ABIERTO);
    Serial.println("COMPUERTA: ABIERTA (rio sobre NORMAL)");
  }
}

void controlarBomba() {
  distanciaTanqueBomba = medirDistancia(TRIG_BOMBA, ECHO_BOMBA);

  if (distanciaTanqueBomba < 0 || distanciaTanqueBomba > ALTURA_TANQUE_BOMBA) {
    bombaEncendida = false;
    digitalWrite(BOMBA_PIN, LOW);
    Serial.println("SENSOR 2: MEDICION NO VALIDA - BOMBA APAGADA POR SEGURIDAD");
    return;
  }

  nivelTanqueBomba = ALTURA_TANQUE_BOMBA - distanciaTanqueBomba;

  // Histéresis: enciende en nivel alto y no apaga hasta llegar al nivel bajo.
  if (!bombaEncendida && nivelTanqueBomba >= NIVEL_ALTO_BOMBA) {
    bombaEncendida = true;
  } else if (bombaEncendida && nivelTanqueBomba <= NIVEL_BAJO_BOMBA) {
    bombaEncendida = false;
  }

  digitalWrite(BOMBA_PIN, bombaEncendida ? HIGH : LOW);

  Serial.print("Nivel tanque bomba: ");
  Serial.print(nivelTanqueBomba);
  Serial.println(" cm");
  Serial.print("BOMBA: ");
  Serial.println(bombaEncendida ? "ENCENDIDA" : "APAGADA");
}

// ==========================================
// 11. APAGAR INDICADORES
// ==========================================

void apagarAlertas() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARILLO, LOW);
  digitalWrite(LED_ROJO, LOW);

  noTone(BUZZER);
}

// ==========================================
// 12. CLASIFICAR NIVEL DEL AGUA
// ==========================================

void clasificarNivel() {
  apagarAlertas();

  if (nivelAgua < UMBRAL_NORMAL) {
    estado = "NORMAL";
    digitalWrite(LED_VERDE, HIGH);
  }
  else if (nivelAgua < UMBRAL_PRECAUCION) {
    estado = "PRECAUCION";
    digitalWrite(LED_AMARILLO, HIGH);
  }
  else if (nivelAgua < UMBRAL_ALERTA) {
    estado = "ALERTA";
    digitalWrite(LED_ROJO, HIGH);
    tone(BUZZER, 1000);
  }
  else {
    estado = "CRITICO";
    digitalWrite(LED_ROJO, HIGH);
    tone(BUZZER, 2000);
  }
}

// ==========================================
// 13. MOSTRAR INFORMACION
// ==========================================

void mostrarInformacion() {
  Serial.println("--------------------------------");

  Serial.print("Distancia del sensor: ");
  Serial.print(distancia);
  Serial.println(" cm");

  Serial.print("Nivel del agua: ");
  Serial.print(nivelAgua);
  Serial.println(" cm");

  Serial.print("ESTADO DEL RIO: ");
  Serial.println(estado);

  Serial.println("--------------------------------");
}

// ==========================================
// 14. PROGRAMA PRINCIPAL
// ==========================================

void loop() {
  // SENSOR 1: nivel del rio principal
  distancia = medirDistancia(TRIG, ECHO);

  if (distancia < 0 || distancia > ALTURA_REFERENCIA) {
    apagarAlertas();
    compuerta.write(SERVO_CERRADO); // Cierre seguro si falla el sensor principal
    Serial.println("SENSOR 1: MEDICION NO VALIDA - COMPUERTA CERRADA");
  } else {
    nivelAgua = ALTURA_REFERENCIA - distancia;
    clasificarNivel();
    mostrarInformacion();
    controlarCompuerta();
  }

  // SENSOR 2: nivel del tanque de la bomba
  controlarBomba();

// SENSOR 3: temperatura del agua
leerTemperatura();

// SENSOR 4: turbidez del agua
leerTurbidez();

// SISTEMA DE ILUMINACIÓN AUTOMÁTICA
controlarLuces();

  // Firebase recibe las lecturas y estados de ambos subsistemas.
  if (distancia >= 0 && distancia <= ALTURA_REFERENCIA &&
      distanciaTanqueBomba >= 0 && distanciaTanqueBomba <= ALTURA_TANQUE_BOMBA) {
    enviarDatosFirebase();
  } else {
    Serial.println("Firebase: se omite el envio porque una medicion no es valida");
  }

  delay(2000);
}
// Leer temperatura del agua
void leerTemperatura() {

  sensorTemperatura.requestTemperatures();

  temperaturaAgua = sensorTemperatura.getTempCByIndex(0);

  Serial.print("Temperatura del agua: ");
  Serial.print(temperaturaAgua);
  Serial.println(" °C");
}
// Leer turbidez del agua
void leerTurbidez() {
  lecturaTurbidez = analogRead(PIN_TURBIDEZ);

  turbidez = (lecturaTurbidez / 4095.0) * 100.0;

  if (turbidez < 30) {
    estadoTurbidez = "LIMPIA";
  }
  else if (turbidez < 70) {
    estadoTurbidez = "MODERADA";
  }
  else {
    estadoTurbidez = "TURBIA";
  }

  Serial.print("Turbidez del agua: ");
  Serial.print(turbidez, 1);
  Serial.print("% - Estado: ");
  Serial.println(estadoTurbidez);
}
// =====================================
// CONTROL AUTOMÁTICO DE ILUMINACIÓN
// =====================================
void controlarLuces() {

  int estadoLDR = digitalRead(LDR_PIN);

  if (estadoLDR == HIGH) {

    // NOCHE: ENCENDER LUCES
    digitalWrite(RELE_LUCES_PIN, HIGH);
    lucesEncendidas = true;
    estadoIluminacion = "NOCHE";

    Serial.println("NOCHE: LUCES ENCENDIDAS");

  } else {

    // DIA: APAGAR LUCES
    digitalWrite(RELE_LUCES_PIN, LOW);
    lucesEncendidas = false;
    estadoIluminacion = "DIA";

    Serial.println("DIA: LUCES APAGADAS");
  }
}