#include <Servo.h>
Servo myservo;
int pos = 0;
//Flag para controlar el apagado del fuego
boolean fuego = false;
//conexiones sensores de flama
int fs_izq = 13;
int fs_centro = 12;
int fs_derecha = 11;

//Conexiones de motor Izquierda
int in1 = 5;  // pin 2 del L293D
int in2 = 4;  // pin 7 del L293D  

//Conexiones de motor Derecha
//int enB = 3;
int in3 = 3; // pin 10 del L293D
int in4 = 2; // pin 15 del L293D

int demora = 500;

// Bomba de agua (por mientras se simula como un led porque no existe la bomba de agua en el proteus)
int bomba_agua_pin = 6;

int anguloServo = 180;

void setup()
{
  //establecer pines de sensores como entrada
  pinMode(fs_izq, INPUT);
  pinMode(fs_centro, INPUT);
  pinMode(fs_derecha, INPUT);

  //Establecer todos los pines del motor como salida
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  //Establecemos que el pin del servo
  myservo.attach(10);
  myservo.write(anguloServo);

  //Establecemos el pin de la bomba de agua
  pinMode(bomba_agua_pin,OUTPUT);
  
  //Apagamos los motores - estado inicial 
  ApagarMotor();

}

void loop()
{
  myservo.write(anguloServo);   

  if (digitalRead(fs_izq) == 0 && digitalRead(fs_derecha) == 0 && digitalRead(fs_centro) == 0)  //Si el fuego no es detectado por ninguno de lo sensores
  {
    //No se mueve el robot
    ApagarMotor();

  } else if (digitalRead(fs_centro) == 1)  //Si el fuego esta al frente
  {
    //El robot se mueve hacia al frente
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);

    fuego = true;

  } else if (digitalRead(fs_izq) == 1)  //Si el fuego esta a la izquierda 
  {
    //EL robot se mueve a la izquierda
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);

  } else if (digitalRead(fs_derecha) == 1) //Si el fuego esta a la derecha 
  {
    //EL robot se mueve a la derecha
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
  }
  delay(demora);  //Bajamos la velocidad del robot

  while (fuego == true) {
    apagarFuego();
  }
}

void ApagarMotor(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void apagarFuego() {
  delay(demora);
  ApagarMotor();
  digitalWrite(bomba_agua_pin, HIGH);
  delay(demora);

  for (pos = 50; pos <= 130; pos += 1) {
    myservo.write(pos);
    delay(10);
  }
  for (pos = 130; pos >= 50; pos -= 1) {
    myservo.write(pos);
    delay(10);
  }
  digitalWrite(bomba_agua_pin, LOW);

  myservo.write(anguloServo);
  fuego = false;
}