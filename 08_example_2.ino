// Arduino pin assignment
#define PIN_LED  9
#define PIN_TRIG 12   
#define PIN_ECHO 13   

// configurable parameters
#define SND_VEL 346.0
#define INTERVAL 25          
#define PULSE_DURATION 10    
#define _DIST_MIN 100.0      
#define _DIST_PEAK 200.0     
#define _DIST_MAX 300.0      

#define TIMEOUT ((INTERVAL / 2) * 1000.0) 
#define SCALE   (0.001 * 0.5 * SND_VEL)   

unsigned long last_sampling_time = 0;     

float brightness01_from_mm(float d) {
  if (d <= _DIST_MIN || d >= _DIST_MAX) return 0.0f;
  if (d <= _DIST_PEAK)  return (d - _DIST_MIN) / (_DIST_PEAK - _DIST_MIN);
  else                  return (_DIST_MAX - d) / (_DIST_MAX - _DIST_PEAK);
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);

  Serial.begin(57600);
  last_sampling_time = millis();     
}

void loop() {
  
  if (millis() < last_sampling_time + INTERVAL) return;
  last_sampling_time += INTERVAL;

  
  float distance = USS_measure(PIN_TRIG, PIN_ECHO);

  float b = brightness01_from_mm(distance);      
  int pwm = (int)round(255.0f * (1.0f - b));     
  pwm = constrain(pwm, 0, 255);
  analogWrite(PIN_LED, pwm);

  
  Serial.print("Min:");  Serial.print(_DIST_MIN, 0);
  Serial.print(",distance:");  Serial.print(distance, 1);
  Serial.print(",b:");  Serial.print(b, 2);
  Serial.print(",pwm:"); Serial.print(pwm);
  Serial.print(",Max:"); Serial.print(_DIST_MAX, 0);
  Serial.println();
}

float USS_measure(int TRIG, int ECHO) {
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(PULSE_DURATION);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, TIMEOUT) * SCALE; 
}
