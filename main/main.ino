
const byte trigger_pin = 4;
const byte echo_pin = 5;
const float speed_of_sound_us = 0.000340;      // speed of sound in us

float last[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };


float computeDistance (float tof_us);


void setup() {
  // IO pins configuration
  pinMode(trigger_pin, OUTPUT);
  digitalWrite(trigger_pin, LOW);
  
  pinMode(echo_pin, INPUT);
  
  // Serial port configuration
  Serial.begin(9600);

  delay(100);
}


void loop() {
  // Envia pulso para o disparar o sensor
  DisparaPulsoUltrassonico();

  float acc = 0;

  // Mede o tempo de duração do sinal no pino de leitura(us)
  float time_of_flight = pulseIn(echo_pin, HIGH);

  for (int i = 0; i < 9; i++) {
    last[i] = last[i + 1];
    acc = last[i];
  }
  last[9] = time_of_flight;
  acc = last[9];
  float result_m = acc;
  
  // Distance in centimeters
  Serial.println(computeDistance(result_m) * 100);

  // delay before loop (to set the aprox. freq. of pulses)
  delay(100);
}


// Computes the distance using the time of flight
// tof_us -> time of flight (us)
// Returns: distance to object (us)
float computeDistance (float tof_us) {
  return (tof_us * speed_of_sound_us) / 2;
}


// Funçao para enviar o pulso de trigger
void DisparaPulsoUltrassonico() {
  // Para fazer o HC-SR04 enviar um pulso ultrassonico, nos temos
  // que enviar para o pino de trigger um sinal de nivel alto
  // com pelo menos 10us de duraçao
  digitalWrite(trigger_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger_pin, LOW);
}
