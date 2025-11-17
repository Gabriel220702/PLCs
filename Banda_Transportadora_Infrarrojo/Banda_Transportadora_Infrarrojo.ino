#include <Servo.h>

// Pines para los LEDs
int redLed = 11;
int greenLed = 10;
int blueLed = 12;

// Pines para los servos
int redServoPin = 3;   // Servo para el LED rojo
int blueServoPin = 4;  // Servo para el LED azul
int mainServoPin = 5;  // Servo principal

// Pines de entrada desde el Arduino Uno (señales de confirmación)
int unoRedSignal = 51;  // Señal del Arduino Uno para activar el servo rojo
int unoBlueSignal = 53; // Señal del Arduino Uno para activar el servo azul

// Pin para recibir la señal de que el motor se detuvo
int motorStoppedPin = 52; // Pin de señal del motor detenido desde el Arduino Uno

// Creación de los objetos Servo
Servo redServo;
Servo blueServo;
Servo mainServo;

void setup() {
  // Configurar los pines de los LEDs como salida
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(blueLed, OUTPUT);

  // Configurar los pines del Arduino Uno como entrada
  pinMode(unoRedSignal, INPUT);
  pinMode(unoBlueSignal, INPUT);

  // Configurar el pin motorStoppedPin como entrada
  pinMode(motorStoppedPin, INPUT);

  // Inicializar la comunicación serial
  Serial.begin(9600);

  // Inicializar los servos
  redServo.attach(redServoPin);
  blueServo.attach(blueServoPin);
  mainServo.attach(mainServoPin);

  // Movimiento inicial del servo principal
  mainServo.write(0);  // Mueve el servo principal a 0°
  delay(2000);
  mainServo.write(180);  // Mueve el servo principal a 180°
  delay(2000);           // Espera 2 segundos
  mainServo.write(0);    // Regresa el servo principal a 0°
  delay(2000);           // Espera 2 segundos para estabilizar

  // Asegurarse de que los otros servos estén en la posición inicial
  redServo.write(0);
  blueServo.write(0);
}

void loop() {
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

  // Verificar si la señal de confirmación de color rojo desde el Arduino Uno está activa
  if (digitalRead(unoRedSignal) == HIGH) {
    redServo.write(90);          // Mueve el servo rojo a 90 grados
    delay(3000);                 // Mantener la posición durante 1 segundo
    redServo.write(0);           // Regresar el servo a la posición inicial
  }

  // Verificar si la señal de confirmación de color azul desde el Arduino Uno está activa
  if (digitalRead(unoBlueSignal) == HIGH) {
    blueServo.write(90);         // Mueve el servo azul a 90 grados
    delay(3000);                 // Mantener la posición durante 1 segundo
    blueServo.write(0);          // Regresar el servo a la posición inicial
  }

  // Verificar si el motor ha detenido (señal de confirmación del Arduino Uno)
  if (digitalRead(motorStoppedPin) == HIGH) {
    // Activar el mainServo cuando el motor se detiene
    mainServo.write(180);   // Mover el servo principal
    delay(2000);            // Mantener la posición durante 2 segundos
    mainServo.write(0);     // Regresar el servo principal a 0°
  }
}
