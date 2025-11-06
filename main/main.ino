#include <TimerOne.h>
#include <U8glib.h>
 
unsigned long VIBRA_ON_BASE = 100000;
unsigned long VIBRA_OFF_BASE = 100000;

//const byte sck_oled
//const byte sda_oled
const byte trigger_pin = 4;
const byte echo_pin = 5;
const byte vibra1_pin = 9;
const float speed_of_sound_us = 0.000340;  // speed of sound in us

bool vibra1_on = false;

float last[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);


void toggleVibra1();
float computeDistance(float tof_us);
void DisparaPulsoUltrassonico();
void draw(int number);

void setup() {
  // IO pins configuration
  pinMode(trigger_pin, OUTPUT);
  pinMode(vibra1_pin, OUTPUT);
  digitalWrite(trigger_pin, LOW);

  pinMode(echo_pin, INPUT);

  // Serial port configuration
  Serial.begin(9600);

  Timer1.initialize(100000);
  Timer1.attachInterrupt(toggleVibra1);

  // Display config
  if ( u8g.getMode() == U8G_MODE_R3G3B2 ) {
    u8g.setColorIndex(255);     // white
  }
  else if ( u8g.getMode() == U8G_MODE_GRAY2BIT ) {
    u8g.setColorIndex(3);         // max intensity
  }
  else if ( u8g.getMode() == U8G_MODE_BW ) {
    u8g.setColorIndex(1);         // pixel on
  }
  else if ( u8g.getMode() == U8G_MODE_HICOLOR ) {
    u8g.setHiColorByRGB(255,255,255);
  }

  delay(100);
}


void loop() {
  // Envia pulso para o disparar o sensor
  float acc = 0;

  DisparaPulsoUltrassonico();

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
  float distance_in_cm = computeDistance(result_m) * 100;
  Serial.println(distance_in_cm);
  
  if (distance_in_cm <= 20) {
    VIBRA_OFF_BASE = 100000;
    VIBRA_ON_BASE = VIBRA_OFF_BASE / 1;
  } else if (distance_in_cm <= 60) {
    VIBRA_OFF_BASE = 200000;
    VIBRA_ON_BASE = VIBRA_OFF_BASE / 2;
  } else if (distance_in_cm <= 100) {
    VIBRA_OFF_BASE = 400000;
    VIBRA_ON_BASE = VIBRA_OFF_BASE / 3;
  } else {
    VIBRA_OFF_BASE = 600000;
    VIBRA_ON_BASE = VIBRA_OFF_BASE / 4;
  }

  char str[64];
  dtostrf(distance_in_cm, 6, 2, str);
  strcat(str, " cm");
  u8g.firstPage();
  do {
    draw(str);
  } while (u8g.nextPage());

  // delay before loop (to set the aprox. freq. of pulses)
  delay(100);
}

void toggleVibra1() {
  vibra1_on = !vibra1_on;
  analogWrite(vibra1_pin, vibra1_on ? 255 : 0);
  Timer1.setPeriod(vibra1_on ? VIBRA_ON_BASE : VIBRA_OFF_BASE);
}

// Computes the distance using the time of flight
// tof_us -> time of flight (us)
// Returns: distance to object (us)
float computeDistance(float tof_us) {
  float raw_estimate = (tof_us * speed_of_sound_us) / 2;
  float error_factor = 1.07;
  return raw_estimate * error_factor;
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

void draw(char *str) {
  u8g.setFont(u8g_font_8x13B);
  u8g.drawStr(5, 15, str);
}