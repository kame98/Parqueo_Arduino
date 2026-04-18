int TRIG = 9;
int ECHO = 10; 
int LED_VERDE = 6;
int LED_ROJO = 7;
int LED_AMARILLO = 5;
int BUZZER = 4;

long duracion;
int distancia;

bool alertaActiva = false;

void setup() {
  Serial.begin(9600);

  while (!Serial) {
    ;
  }

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED_AMARILLO, OUTPUT);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AMARILLO, HIGH);

  Serial.println("SISTEMA LISTO");
}

void sonarBuzzer(int tiempo) {
  digitalWrite(BUZZER, HIGH);
  delay(tiempo);
  digitalWrite(BUZZER, LOW);
}

void loop() {

  
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duracion = pulseIn(ECHO, HIGH);
  distancia = duracion * 0.034 / 2;

  Serial.print("DIST:");
  Serial.println(distancia);

 
  if (distancia < 20) {
    Serial.println("ALERTA: VEHICULO");
  }

  
  if (Serial.available()) {
    String comando = Serial.readStringUntil('\n');
    comando.trim();

    if (comando == "ACCESO_OK") {
      digitalWrite(LED_VERDE, HIGH);
      digitalWrite(LED_ROJO, LOW);
      digitalWrite(LED_AMARILLO, LOW);

      Serial.println("BIENVENIDO");

      delay(3000);

      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, LOW);
      digitalWrite(LED_AMARILLO, HIGH);
    }
    else if (comando == "ACCESO_DENEGADO") {
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, HIGH);
      digitalWrite(LED_AMARILLO, LOW);

      Serial.println("INTRUSO");
      sonarBuzzer(1000);

       delay(3000);

      // Regresar a estado de espera
      digitalWrite(LED_VERDE, LOW);
      digitalWrite(LED_ROJO, LOW);
      digitalWrite(LED_AMARILLO, HIGH);

    }
  }

  delay(800);
}