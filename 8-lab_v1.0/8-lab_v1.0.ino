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

const int MOTOR_STOP = 0;
const int MOTOR_FORWARD = 1;
const int MOTOR_BACKWARD = -1;

const int DRIVE_SPEED = 101;
const int STOP_SPEED = 0;
const int LOOP_DELAY_MS = 250;

const byte REGISTER_EMPTY = 0;

byte shiftRegisterState = REGISTER_EMPTY;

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

void setAllMotorsDirection(int direction)
{
  for (int i = FIRST_INDEX; i < MOTOR_COUNT; i++)
  {
    bitWrite(shiftRegisterState, MOTOR_A_BITS[i], direction == MOTOR_FORWARD);
    bitWrite(shiftRegisterState, MOTOR_B_BITS[i], direction == MOTOR_BACKWARD);
  }

  writeShiftRegister(shiftRegisterState);
}

void setAllMotorsSpeed(int speed)
{
  for (int i = FIRST_INDEX; i < MOTOR_COUNT; i++)
  {
    analogWrite(MOTOR_PWM_PINS[i], speed);
  }
}

int readDirection()
{
  if (digitalRead(STOP_PIN) == HIGH) return MOTOR_STOP;
  return (digitalRead(DIR_PIN) == HIGH) ? MOTOR_FORWARD : MOTOR_BACKWARD;
}

void drive(int direction)
{
  setAllMotorsDirection(direction);
  int speed = (direction == MOTOR_STOP) ? STOP_SPEED : DRIVE_SPEED;
  setAllMotorsSpeed(speed);
}

void setup()
{
  initPins();
  drive(MOTOR_STOP);
}

void loop()
{
  int direction = readDirection();
  drive(direction);
  delay(LOOP_DELAY_MS);
}
