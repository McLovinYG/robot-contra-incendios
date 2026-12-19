/*
  Robot autónomo contra incendios — versión mejorada
  ---------------------------------------------------
  Detecta fuego con 3 sensores de llama, se orienta hacia él,
  avanza y lo apaga con bomba de agua y servo que barre el chorro.

  Mejoras respecto a la versión original:
  1. Patrulla: si no detecta fuego, avanza despacio y gira cada
     cierto tiempo buscando, en vez de quedarse quieto.
  2. Velocidad por PWM: pin 9 conectado a ENA y ENB del L293D
     (quitar el puente a 5 V de los enables). Velocidad lenta en
     patrulla, media al girar y alta al ir hacia el fuego.
  3. Bomba orientada: el servo apunta hacia el lado del sensor
     que detecta (izquierda 50°, centro barrido 50-130°,
     derecha 130°) y la bomba también actúa en los laterales.
  4. Parada de seguridad: motores parados mientras bombea,
     tiempo máximo de bombeo por ciclo, relectura de sensores
     antes de repetir y parada total si el fuego persiste tras
     varios ciclos (evita quemar la bomba en seco).
  5. Sin bloqueos largos: la patrulla usa millis(), no delay().

  Tabla de pines
  --------------
  D13  Sensor de llama izquierdo        (entrada digital)
  D12  Sensor de llama central          (entrada digital)
  D11  Sensor de llama derecho          (entrada digital)
  D5   L293D IN1  motor izquierdo
  D4   L293D IN2  motor izquierdo
  D3   L293D IN3  motor derecho
  D2   L293D IN4  motor derecho
  D9   L293D ENA + ENB (PWM velocidad)  [nuevo en esta versión]
  D10  Servomotor de la manguera
  D6   Bomba de agua (en Proteus se simula con un LED)
*/

#include <Servo.h>

Servo servoManguera;

// --- Pines ---
const int SENSOR_IZQ    = 13;
const int SENSOR_CENTRO = 12;
const int SENSOR_DER    = 11;
const int IN1 = 5, IN2 = 4;   // motor izquierdo
const int IN3 = 3, IN4 = 2;   // motor derecho
const int ENABLE_PWM = 9;     // ENA y ENB del L293D
const int PIN_SERVO = 10;
const int PIN_BOMBA = 6;

// --- Velocidades PWM (0-255) ---
const int VEL_PATRULLA = 120;
const int VEL_GIRO     = 160;
const int VEL_FUEGO    = 220;

// --- Seguridad ---
const unsigned long MAX_BOMBEO_MS = 4000;  // bombeo máximo por ciclo
const int MAX_CICLOS_APAGADO = 5;          // tras esto, parada total

// --- Patrulla ---
const unsigned long PATRULLA_AVANCE_MS = 3000;
const unsigned long PATRULLA_GIRO_MS   = 700;
unsigned long inicioFasePatrulla = 0;
bool patrullaGirando = false;
bool giroPatrullaIzquierda = true;

int ciclosApagado = 0;
bool paradaSeguridad = false;

// Prototipos
void patrullar();
void apagarFuego(int anguloMin, int anguloMax);
void avanzar(int velocidad);
void girarIzquierda(int velocidad);
void girarDerecha(int velocidad);
void pararMotores();

void setup() {
  pinMode(SENSOR_IZQ, INPUT);
  pinMode(SENSOR_CENTRO, INPUT);
  pinMode(SENSOR_DER, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENABLE_PWM, OUTPUT);
  pinMode(PIN_BOMBA, OUTPUT);
  digitalWrite(PIN_BOMBA, LOW);

  servoManguera.attach(PIN_SERVO);
  servoManguera.write(90);  // manguera al frente

  pararMotores();
  inicioFasePatrulla = millis();
}

void loop() {
  if (paradaSeguridad) {          // fuego persistente: no insistir
    pararMotores();
    digitalWrite(PIN_BOMBA, LOW);
    return;
  }

  bool izq    = digitalRead(SENSOR_IZQ) == HIGH;
  bool centro = digitalRead(SENSOR_CENTRO) == HIGH;
  bool der    = digitalRead(SENSOR_DER) == HIGH;

  if (centro) {
    // Fuego al frente: avanzar y apagar con barrido completo
    avanzar(VEL_FUEGO);
    delay(400);
    apagarFuego(50, 130);
  } else if (izq && !der) {
    // Fuego a la izquierda: girar hacia él y apuntar la manguera
    girarIzquierda(VEL_GIRO);
    delay(300);
    apagarFuego(40, 80);
  } else if (der && !izq) {
    girarDerecha(VEL_GIRO);
    delay(300);
    apagarFuego(100, 140);
  } else if (izq && der) {
    // Fuego amplio: tratar como frontal
    avanzar(VEL_FUEGO);
    delay(400);
    apagarFuego(50, 130);
  } else {
    ciclosApagado = 0;            // sin fuego: contador a cero
    patrullar();
  }
}

// Sin fuego: avanza despacio y gira de vez en cuando buscando.
void patrullar() {
  unsigned long ahora = millis();
  if (!patrullaGirando) {
    avanzar(VEL_PATRULLA);
    if (ahora - inicioFasePatrulla >= PATRULLA_AVANCE_MS) {
      patrullaGirando = true;
      inicioFasePatrulla = ahora;
    }
  } else {
    if (giroPatrullaIzquierda) girarIzquierda(VEL_GIRO);
    else                       girarDerecha(VEL_GIRO);
    if (ahora - inicioFasePatrulla >= PATRULLA_GIRO_MS) {
      patrullaGirando = false;
      giroPatrullaIzquierda = !giroPatrullaIzquierda;
      inicioFasePatrulla = ahora;
    }
  }
}

// Apaga barriendo la manguera entre dos ángulos, con límites.
void apagarFuego(int anguloMin, int anguloMax) {
  pararMotores();                              // seguridad
  ciclosApagado++;
  if (ciclosApagado > MAX_CICLOS_APAGADO) {    // no quemar la bomba
    paradaSeguridad = true;
    return;
  }

  unsigned long inicio = millis();
  digitalWrite(PIN_BOMBA, HIGH);
  for (int pos = anguloMin; pos <= anguloMax; pos++) {
    servoManguera.write(pos);
    delay(10);
    if (millis() - inicio >= MAX_BOMBEO_MS) break;
  }
  for (int pos = anguloMax; pos >= anguloMin; pos--) {
    servoManguera.write(pos);
    delay(10);
    if (millis() - inicio >= MAX_BOMBEO_MS) break;
  }
  digitalWrite(PIN_BOMBA, LOW);
  servoManguera.write(90);
  delay(300);  // pausa para releer sensores en el siguiente ciclo
}

// --- Movimiento (dirección original + velocidad PWM) ---
void avanzar(int velocidad) {
  analogWrite(ENABLE_PWM, velocidad);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void girarIzquierda(int velocidad) {
  analogWrite(ENABLE_PWM, velocidad);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, LOW);
}

void girarDerecha(int velocidad) {
  analogWrite(ENABLE_PWM, velocidad);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void pararMotores() {
  analogWrite(ENABLE_PWM, 0);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, LOW);
}
