const int DATA_PIN = 2;
const int LATCH_PIN = 3;
const int CLOCK_PIN = 4;

const int MATRIX_SIZE = 8;
const int FIRST_INDEX = 0;
const int MSB_INDEX = 7;
const int LSB_INDEX = 0;

const int CENTER_COL = 3;
const int CENTER_ROW = 3;
const int STEP_DELAY = 120;

const byte BIT_MASK = 0b00000001;
const byte ALL_ROWS_OFF = 0b00000000;
const byte ALL_COLS_OFF = 0b11111111;

void initPins()
{
  pinMode(DATA_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);

  digitalWrite(DATA_PIN, LOW);
  digitalWrite(LATCH_PIN, LOW);
  digitalWrite(CLOCK_PIN, LOW);
}

void sendByte(byte value)
{
  for (int bitIndex = MSB_INDEX; bitIndex >= LSB_INDEX; --bitIndex)
  {
    digitalWrite(DATA_PIN, (value >> bitIndex) & BIT_MASK);
    digitalWrite(CLOCK_PIN, HIGH);
    digitalWrite(CLOCK_PIN, LOW);
  }
}

void applyLatch()
{
  digitalWrite(LATCH_PIN, HIGH);
  digitalWrite(LATCH_PIN, LOW);
}

void clearMatrix()
{
  sendByte(ALL_ROWS_OFF);
  sendByte(ALL_COLS_OFF);
  applyLatch();
}

void showLed(int row, int col)
{
  byte rowsMask = BIT_MASK << row;
  byte colsMask = ~(BIT_MASK << col);

  sendByte(rowsMask);
  sendByte(colsMask);
  applyLatch();
}

void runVerticalLine()
{
  for (int row = FIRST_INDEX; row < MATRIX_SIZE; ++row)
  {
    showLed(row, CENTER_COL);
    delay(STEP_DELAY);
  }
}

void runHorizontalLine()
{
  for (int col = FIRST_INDEX; col < MATRIX_SIZE; ++col)
  {
    showLed(CENTER_ROW, col);
    delay(STEP_DELAY);
  }
}

void setup()
{
  initPins();
  clearMatrix();
}

void loop()
{
  runVerticalLine();
  runHorizontalLine();
}
