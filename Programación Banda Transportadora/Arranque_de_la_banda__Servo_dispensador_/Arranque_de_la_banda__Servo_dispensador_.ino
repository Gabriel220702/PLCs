#include <Servo.h>

// Pines para los LEDs
int redLed = 11;
int greenLed = 10;
int blueLed = 12;

// Pines para los servos
int redServoPin = 3;   // Servo para el LED rojo
int blueServoPin = 4;  // Servo para el LED azul
int mainServoPin = 5;  // Servo principal

// Pines para el sensor ultrasónico
int trigPin = 40;      // Pin TRIG del ultrasónico
int echoPin = 41;      // Pin ECHO del ultrasónico

// Pines de entrada desde el PLC
int plcRedSignal = 51;  // Señal del PLC para activar el servo rojo
int plcBlueSignal = 53; // Señal del PLC para activar el servo azul

// Pin del relé
int relayPin = 9;      // Relé activado por el sensor ultrasónico

// Creación de los objetos Servo
Servo redServo;
Servo blueServo;
Servo mainServo;

// Variables para el sensor ultrasónico
long duration;
int distance;
unsigned long lastMeasurementTime = 0; // Almacenar el último tiempo de medición
const long interval = 50; // Intervalo entre lecturas del ultrasónico

void setup() {
  // Configurar los pines de los LEDs como salida
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(blueLed, OUTPUT);

  // Configurar los pines del PLC como entrada
  pinMode(plcRedSignal, INPUT);
  pinMode(plcBlueSignal, INPUT);

  // Configurar el ultrasónico
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Configurar el relé como salida
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Inicialmente apagado

  // Inicializar la comunicación serial
  Serial.begin(9600);

  // Inicializar los servos
  redServo.attach(redServoPin);
  blueServo.attach(blueServoPin);
  mainServo.attach(mainServoPin);

  // Movimiento inicial del servo principal
  mainServo.write(180);  // Mueve el servo principal a 180°
  delay(2000);           // Espera 2 segundos
  mainServo.write(0);    // Regresa el servo principal a 0°
  delay(2000);           // Espera 2 segundos para estabilizar

  // Asegurarse de que los otros servos estén en la posición inicial
  redServo.write(0);
  blueServo.write(0);
}

void loop() {
  // Actualización de la lectura del sensor ultrasónico sin bloqueos
  if (millis() - lastMeasurementTime >= interval) {
    lastMeasurementTime = millis(); // Actualiza el tiempo de la última medición

    // Enviar pulso TRIG
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Medir la duración del pulso ECHO
    duration = pulseIn(echoPin, HIGH);
    distance = duration * 0.034 / 2; // Distancia en cm

    // Si el objeto está a menos de 10 cm, activar el relé
    if (distance > 0 && distance <= 10) {
      digitalWrite(relayPin, HIGH);  // Activa el relé
      delay(1000);                  // Mantiene el relé activado por 1 segundo
      digitalWrite(relayPin, LOW);   // Apaga el relé
    }
  }

  // Esperar hasta recibir datos por el puerto serie
  if (Serial.available() > 0) {
    String color = Serial.readStringUntil('\n');  // Leer hasta un salto de línea
    color.trim();  // Eliminar espacios en blanco

    // Controlar los LEDs dependiendo del color recibido
    if (color == "red") {
      digitalWrite(redLed, HIGH);  // Enciende el LED rojo
      digitalWrite(greenLed, LOW); // Apaga el LED verde
      digitalWrite(blueLed, LOW);  // Apaga el LED azul
    } else if (color == "green") {
      digitalWrite(redLed, LOW);   // Apaga el LED rojo
      digitalWrite(greenLed, HIGH); // Enciende el LED verde
      digitalWrite(blueLed, LOW);  // Apaga el LED azul
    } else if (color == "blue") {
      digitalWrite(redLed, LOW);   // Apaga el LED rojo
      digitalWrite(greenLed, LOW); // Apaga el LED verde
      digitalWrite(blueLed, HIGH); // Enciende el LED azul
    } else if (color == "off") {
      // Apagar todos los LEDs
      digitalWrite(redLed, LOW);
      digitalWrite(greenLed, LOW);
      digitalWrite(blueLed, LOW);
    }
  }

  // Activar los servos dependiendo de las señales del PLC
  if (digitalRead(plcRedSignal) == HIGH) {
    redServo.write(90);          // Mueve el servo rojo a 90 grados
    delay(500);                 // Mantener la posición durante 0.5 segundos
    redServo.write(0);           // Regresar el servo a la posición inicial
  }

  if (digitalRead(plcBlueSignal) == HIGH) {
    blueServo.write(90);         // Mueve el servo azul a 90 grados
    delay(500);                 // Mantener la posición durante 0.5 segundos
    blueServo.write(0);          // Regresar el servo a la posición inicial
  }
}
