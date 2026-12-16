const int DIR_PIN = 2;
const int STOP_PIN = A0;

const int MOTOR_LATCH_PIN = 12;
const int MOTOR_CLK_PIN = 4;
const int MOTOR_ENABLE_PIN = 7;
const int MOTOR_DATA_PIN = 8;

const int MOTOR_COUNT = 4;
const int FIRST_INDEX = 0;

const int MOTOR_PWM_PINS[MOTOR_COUNT] = {11, 3, 6, 5};
const byte MOTOR_A_BITS[MOTOR_COUNT] = {2, 1, 5, 0};
const byte MOTOR_B_BITS[MOTOR_COUNT] = {3, 4, 7, 6};

const int MAX_SPEED = 101;
const int MIN_SPEED = 0;

const int BRAKE_SPEED_STEP = 5;
const unsigned long BRAKE_STEP_MS = 30;
const unsigned long TIMER_RESET = 0;

const byte REGISTER_EMPTY = 0;

enum MoveDirection
{
  DIR_STOP = 0,
  DIR_FORWARD = 1,
  DIR_BACKWARD = -1
};

byte shiftRegisterState = REGISTER_EMPTY;
MoveDirection currentDirection = DIR_STOP;
int currentSpeed = MIN_SPEED;
unsigned long lastBrakeStepTime = TIMER_RESET;

void initPins()
{
  pinMode(DIR_PIN, INPUT);
  pinMode(STOP_PIN, INPUT);

  pinMode(MOTOR_LATCH_PIN, OUTPUT);
  pinMode(MOTOR_CLK_PIN, OUTPUT);
  pinMode(MOTOR_ENABLE_PIN, OUTPUT);
  pinMode(MOTOR_DATA_PIN, OUTPUT);

  for (int i = FIRST_INDEX; i < MOTOR_COUNT; i++)
  {
    pinMode(MOTOR_PWM_PINS[i], OUTPUT);
  }

  digitalWrite(MOTOR_LATCH_PIN, LOW);
  digitalWrite(MOTOR_CLK_PIN, LOW);
  digitalWrite(MOTOR_DATA_PIN, LOW);
  digitalWrite(MOTOR_ENABLE_PIN, LOW);
}

void writeShiftRegister(byte value)
{
  digitalWrite(MOTOR_LATCH_PIN, LOW);
  shiftOut(MOTOR_DATA_PIN, MOTOR_CLK_PIN, MSBFIRST, value);
  digitalWrite(MOTOR_LATCH_PIN, HIGH);
}

void setAllMotorsDirection(MoveDirection direction)
{
  for (int i = FIRST_INDEX; i < MOTOR_COUNT; i++)
  {
    bitWrite(shiftRegisterState, MOTOR_A_BITS[i], direction == DIR_FORWARD);
    bitWrite(shiftRegisterState, MOTOR_B_BITS[i], direction == DIR_BACKWARD);
  }

  writeShiftRegister(shiftRegisterState);
}

void setAllMotorsSpeed(int speed)
{
  currentSpeed = constrain(speed, MIN_SPEED, MAX_SPEED);

  for (int i = FIRST_INDEX; i < MOTOR_COUNT; i++)
  {
    analogWrite(MOTOR_PWM_PINS[i], currentSpeed);
  }
}

int getTargetSpeed(MoveDirection direction)
{
  return (direction == DIR_STOP) ? MIN_SPEED : MAX_SPEED;
}

MoveDirection readDirection()
{
  if (digitalRead(STOP_PIN) == HIGH) return DIR_STOP;
  return (digitalRead(DIR_PIN) == HIGH) ? DIR_FORWARD : DIR_BACKWARD;
}

void applyDirection(MoveDirection direction)
{
  currentDirection = direction;
  setAllMotorsDirection(direction);
  setAllMotorsSpeed(getTargetSpeed(direction));
}

void brakeOneStep(unsigned long now)
{
  if (now - lastBrakeStepTime < BRAKE_STEP_MS) return;

  lastBrakeStepTime = now;
  setAllMotorsSpeed(currentSpeed - BRAKE_SPEED_STEP);
}

void updateRobot(unsigned long now)
{
  MoveDirection desiredDirection = readDirection();

  if (desiredDirection == currentDirection)
  {
    setAllMotorsSpeed(getTargetSpeed(currentDirection));
    return;
  }

  if (currentSpeed > MIN_SPEED)
  {
    brakeOneStep(now);
    return;
  }

  applyDirection(desiredDirection);
}

void setup()
{
  initPins();
  applyDirection(DIR_STOP);
}

void loop()
{
  updateRobot(millis());
}
