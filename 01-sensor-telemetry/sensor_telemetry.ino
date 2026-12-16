const int pinR = 11, pinG = 10, pinB = 9;
const int pinBuzzer = 8;
unsigned long tiempoAnterior = 0;
const long intervalo = 200;
const float distanciaSegura = 50.0;
const float distanciaPeligro = 20.0;
bool estadoAlarma = false;
class SensorDistancia {
  private:
  int pinTrigger;
  int pinEcho;
  String ubicacion;
  float distanciaCm;

  public:
  SensorDistancia(int p1, int p2, String ubi) {
    pinTrigger = p1;
    pinEcho = p2;
    ubicacion = ubi;
  }
  void iniciar(){
    pinMode(pinTrigger, OUTPUT);
    pinMode(pinEcho, INPUT);
  }
  float leerCm(){
    digitalWrite(pinTrigger, LOW);
    delayMicroseconds(2);
    digitalWrite(pinTrigger, HIGH);
    delayMicroseconds(10);
    digitalWrite(pinTrigger, LOW);
    long duracion = pulseIn(pinEcho, HIGH);
    return distanciaCm = (duracion * 0.034) / 2.0;
  }
  float lectura(){
    float sumatoria = 0;
    for (int i = 0; i < 5; i++){
      sumatoria += leerCm();
    }
    return sumatoria / 5;
  }
  String getUbi(){
    return ubicacion;
  }
};
SensorDistancia sensores[3] = {SensorDistancia(2, 3, "izquierdo"),SensorDistancia(4, 5, "derecho"),SensorDistancia(6, 7, "frontal")};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++){
    sensores[i].iniciar();
}
  pinMode(pinBuzzer, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinR, OUTPUT);
}

void loop() {
  unsigned long tiempoActual = millis();
  float distanciaMinima = 9999.0;
  for (int i = 0; i < 3; i++){
    float LecturaSensor = sensores[i].lectura();
    if (LecturaSensor < distanciaMinima){
      distanciaMinima = LecturaSensor;
    }
    Serial.print("| ");
    Serial.print(sensores[i].getUbi());
    Serial.print(": ");
    Serial.print(LecturaSensor);
    Serial.print(" cm ");
  }
  if (distanciaMinima > distanciaSegura){
    digitalWrite(pinG, HIGH);
    digitalWrite(pinB, LOW);
    digitalWrite(pinR, LOW);
    noTone(8);
    Serial.print("-> seguro");
  }
  else if (distanciaMinima <= distanciaSegura && distanciaMinima >= distanciaPeligro){
    digitalWrite(pinG, HIGH);
    digitalWrite(pinB, LOW);
    digitalWrite(pinR, HIGH);
    noTone(8);
    Serial.print("-> peligro cercano");
  }
  else {
    digitalWrite(pinG, LOW);
    digitalWrite(pinB, LOW);
    if (tiempoActual - tiempoAnterior >= intervalo) {
  tiempoAnterior = tiempoActual;
  estadoAlarma = !estadoAlarma;

  if (estadoAlarma) {
    digitalWrite(pinR, HIGH);
    tone(pinBuzzer, 1000);
  } else {
    digitalWrite(pinR, LOW);
    noTone(pinBuzzer);
  }
  Serial.print("->peligro ");
    }
  }
  Serial.println();
}
