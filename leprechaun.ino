#include <Servo.h>

#define PIN_SENSOR_TRIG   2
#define PIN_SENSOR_ECHO   3
#define PIN_BUZZER        4
#define PIN_BUTTON_RESET  5
#define PIN_SERVO_MOTOR   6

#define SERVO_ANGLE_LOCK    170
#define SERVO_ANGLE_UNLOCK  45
#define SERVO_RESET_LOCKOUT 5000

#define SENSOR_DISTANCE   3.5 // inches

Servo motor;

float duration = 0;
float distanceIN = 0;
bool lockedState = true;
int resetButton = HIGH;

void setup()
{
  Serial.begin( 9600 );

  motor.attach( PIN_SERVO_MOTOR );
  motor.write( SERVO_ANGLE_LOCK );
  delay( 250 );

  pinMode( PIN_SENSOR_TRIG,   OUTPUT );
  pinMode( PIN_SENSOR_ECHO,   INPUT );
  pinMode( PIN_BUZZER,        OUTPUT );
  pinMode( PIN_BUTTON_RESET,  INPUT_PULLUP );

  randomSeed( analogRead( A0 ) );
}

void loop()
{
  digitalWrite( PIN_SENSOR_TRIG, LOW );
  delayMicroseconds( 2 ); // ensure clean LOW state
  digitalWrite( PIN_SENSOR_TRIG, HIGH );
  delayMicroseconds( 10 ); // leave the trigger HIGH for a period
  digitalWrite( PIN_SENSOR_TRIG, LOW ); // ensure clean LOW state

  resetButton = !digitalRead( PIN_BUTTON_RESET );
  duration    = pulseIn( PIN_SENSOR_ECHO, HIGH ); // duration of roundtrip in microseconds
  distanceIN  = duration * 0.0135 / 2; // divide by 2 to get one way distance (0.0135 is speed of sound in inches per microsecond)

  Serial.println( String( "Distance: " ) + distanceIN );

  if ( lockedState && distanceIN < SENSOR_DISTANCE )
  {
    lockedState = false;

    motor.write( SERVO_ANGLE_UNLOCK );
    siren( PIN_BUZZER );
  }
  else if ( !lockedState && resetButton )
  {
    lockedState = true;

    motor.write( SERVO_ANGLE_LOCK );
    delay( SERVO_RESET_LOCKOUT ); // wait N seconds before allowing the sensor to be triggered again
  }
  else if ( resetButton )
  {
    randomLeprechaun( PIN_BUZZER );
  }
  else
  {
    delay( 100 ); // nothing happened, so just hang out for a few
  }
}

void siren(int buzzerPin) {
  for (int i = 0; i < 10; i++) {
    for (int freq = 800; freq < 1600; freq += 10) {
      tone(buzzerPin, freq);
      delay(3);
    }
    for (int freq = 1600; freq > 800; freq -= 10) {
      tone(buzzerPin, freq);
      delay(3);
    }
  }
  noTone(buzzerPin);
}

// Leprechaun jig - quick Irish dance rhythm
void leprechaunJig(int p) {
  int notes[] = {659, 784, 880, 784, 659, 784, 880, 1047,
                 988, 880, 784, 659, 587, 659, 784, 659};
  int durs[] =  {100, 100, 100, 100, 100, 100, 200, 200,
                 100, 100, 100, 100, 100, 100, 200, 300};
  for (int i = 0; i < 16; i++) {
    tone(p, notes[i]);
    delay(durs[i]);
    noTone(p);
    delay(20);
  }
  noTone(p);
}

// Gold coins jingling in a pot
void potOfGold(int p) {
  for (int i = 0; i < 10; i++) {
    int base = random(2000, 4000);
    tone(p, base); delay(30);
    tone(p, base + 500); delay(30);
    noTone(p);
    delay(random(30, 100));
  }
  // Big sparkling finish
  for (int f = 1500; f < 4000; f += 100) {
    tone(p, f); delay(10);
    noTone(p); delay(10);
  }
  noTone(p);
}

// Leprechaun giggle
void leprechaunGiggle(int p) {
  for (int i = 0; i < 4; i++) {
    for (int f = 800; f < 1200; f += 30) {
      tone(p, f); delay(3);
    }
    noTone(p); delay(40);
  }
  // Higher pitched cackle
  for (int i = 0; i < 3; i++) {
    for (int f = 1200; f < 1800; f += 40) {
      tone(p, f); delay(3);
    }
    noTone(p); delay(30);
  }
  // Trailing snicker
  for (int i = 0; i < 5; i++) {
    tone(p, 1000 + random(-100, 100));
    delay(40);
    noTone(p);
    delay(30 + i * 15);
  }
  noTone(p);
}

// Rainbow shimmer - magical ascending sparkle
void rainbowShimmer(int p) {
  for (int i = 0; i < 7; i++) {
    int base = 400 + i * 200;
    for (int j = 0; j < 3; j++) {
      tone(p, base + j * 100); delay(40);
      noTone(p); delay(20);
    }
    delay(50);
  }
  // Twinkle at the top
  for (int i = 0; i < 6; i++) {
    tone(p, random(2500, 3500)); delay(50);
    noTone(p); delay(50);
  }
  noTone(p);
}

// Sneaky leprechaun tiptoeing
void sneakyLeprechaun(int p) {
  for (int i = 0; i < 8; i++) {
    tone(p, 300); delay(40);
    noTone(p); delay(150);
    tone(p, 400); delay(40);
    noTone(p); delay(150 + random(-50, 50));
  }
  // Caught! scramble away
  for (int f = 400; f < 1500; f += 20) {
    tone(p, f); delay(3);
  }
  for (int i = 0; i < 6; i++) {
    tone(p, random(1000, 2000)); delay(30);
    noTone(p); delay(20);
  }
  noTone(p);
}

void randomLeprechaun(int p) {
  int pick = random(0, 5);
  switch (pick) {
    case 0: leprechaunJig(p);     break;
    case 1: potOfGold(p);         break;
    case 2: leprechaunGiggle(p);  break;
    case 3: rainbowShimmer(p);    break;
    case 4: sneakyLeprechaun(p);  break;
  }
}