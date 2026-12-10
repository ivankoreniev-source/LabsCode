#include <Servo.h>

const int SERVO_PIN = 10;
const int DEMUX_PIN_COUNT = 8;
const int DEMUX_PINS[DEMUX_PIN_COUNT] = {2, 3, 4, 5, 6, 7, 8, 9};
const int ACTIVE_STATE = LOW;

const int FIRST_INDEX = 0;
const int MIN_POSITION = 0;
const int MAX_POSITION = 7;
const int NO_POSITION = -1;

const float MIN_ANGLE = 0.0;
const float MAX_ANGLE = 180.0;
const float STEP_ANGLE = (MAX_ANGLE - MIN_ANGLE) / (MAX_POSITION - MIN_POSITION);

const int SERIAL_RATE = 9600;
const int LOOP_DELAY = 50;

Servo servoMotor;
int lastPosition = NO_POSITION;

void initPins()
{
  for (int i = FIRST_INDEX; i < DEMUX_PIN_COUNT; i++)
  {
    pinMode(DEMUX_PINS[i], INPUT);
  }
}

void initServo()
{
  servoMotor.attach(SERVO_PIN);
}

int readDemuxPosition()
{
  for (int i = FIRST_INDEX; i < DEMUX_PIN_COUNT; i++)
  {
    if (digitalRead(DEMUX_PINS[i]) == ACTIVE_STATE)
    {
      return i;
    }
  }

  return NO_POSITION;
}

int calculateServoAngle(int position)
{
  int validPosition = constrain(position, MIN_POSITION, MAX_POSITION);
  return round(validPosition * STEP_ANGLE) + MIN_ANGLE;
}

void setServoPosition(int position)
{
  int angle = calculateServoAngle(position);
  servoMotor.write(angle);
}

void printPosition(int position)
{
  Serial.println(position);
}

void setup()
{
  initPins();
  initServo();
  Serial.begin(SERIAL_RATE);
}

void loop()
{
  int position = readDemuxPosition();

  if (position != NO_POSITION && position != lastPosition)
  {
    setServoPosition(position);
    printPosition(position);
    lastPosition = position;
  }

  delay(LOOP_DELAY);
}
