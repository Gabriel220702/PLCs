// Pines del puente H para controlar el motorreductor
const int in3 = 7;  // Pin IN3 del puente H
const int in4 = 8;  // Pin IN4 del puente H

// Pines para las señales del Mega
const int redColorPin = 3;       // Pin para el color rojo
const int greenColorPin = 4;     // Pin para el color verde
const int blueColorPin = 5;      // Pin para el color azul

// Pin para indicar que el motor ha detenido
const int motorStoppedPin = 6;   // Pin de señal al Arduino Mega

// Pines de confirmación para el Arduino Mega
const int unoRedSignal = 1;      // Señal para activar el servo rojo
const int unoBlueSignal = 2;     // Señal para activar el servo azul

void setup() {
  // Configurar los pines del puente H como salida
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Configurar los pines de señal del Mega como entrada
  pinMode(redColorPin, INPUT);
  pinMode(greenColorPin, INPUT);
  pinMode(blueColorPin, INPUT);

  // Configurar el pin motorStoppedPin como salida
  pinMode(motorStoppedPin, OUTPUT);

  // Configurar los pines de confirmación para el Mega
  pinMode(unoRedSignal, OUTPUT);
  pinMode(unoBlueSignal, OUTPUT);

  // Asegurarse de que el motor esté apagado al inicio
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  digitalWrite(motorStoppedPin, LOW); // Inicialmente apagado
}

void loop() {
  // Leer las señales del Mega
  int redColor = digitalRead(redColorPin);             // Señal para color rojo
  int greenColor = digitalRead(greenColorPin);         // Señal para color verde
  int blueColor = digitalRead(blueColorPin);           // Señal para color azul

  // Si un color es detectado, encender el motor y mover los servos
  if (redColor == HIGH || greenColor == HIGH || blueColor == HIGH) {
    // Activar el motor en un sentido
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);

    // Enviar señal de confirmación al Mega para mover el servo correspondiente
    if (redColor == HIGH) {
      digitalWrite(unoRedSignal, HIGH);  // Mover servo rojo
      delay(2000);  // Mantener la señal durante 2 segundos
      digitalWrite(unoRedSignal, LOW);
    }

    if (blueColor == HIGH) {
      digitalWrite(unoBlueSignal, HIGH); // Mover servo azul
      delay(2000);  // Mantener la señal durante 2 segundos
      digitalWrite(unoBlueSignal, LOW);
    }

    // Mantener el motor encendido durante 4 segundos
    delay(4000);

    // Apagar el motor
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);

    // Enviar señal al Arduino Mega que el motor se ha detenido
    digitalWrite(motorStoppedPin, HIGH);
    delay(100);  // Mantener la señal durante 100 ms
    digitalWrite(motorStoppedPin, LOW);
  }
}
