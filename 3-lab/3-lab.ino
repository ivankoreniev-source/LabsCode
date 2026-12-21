const int RESET_INPUT_PIN = 2;
const int TRIGGER_OUTPUT_PIN = 3;
const int NOT_Q_INPUT_PIN = 4;
const int Q_INPUT_PIN = 5;
const int FORBIDDEN_LED_PIN = 13;

const long SERIAL_BAUD_RATE = 9600;
const int LOOP_DELAY_MS = 25;

void setup()
{
  pinMode(RESET_INPUT_PIN, INPUT);
  pinMode(TRIGGER_OUTPUT_PIN, OUTPUT);
  pinMode(NOT_Q_INPUT_PIN, INPUT);
  pinMode(Q_INPUT_PIN, INPUT);
  pinMode(FORBIDDEN_LED_PIN, OUTPUT);

  digitalWrite(TRIGGER_OUTPUT_PIN, LOW);
  digitalWrite(FORBIDDEN_LED_PIN, LOW);

  Serial.begin(SERIAL_BAUD_RATE);
}

bool isForbiddenState(int q, int notQ)
{
  return q == LOW && notQ == LOW;
}

void setForbiddenLed(bool forbidden)
{
  digitalWrite(FORBIDDEN_LED_PIN, forbidden);
}

void printTriggerStatus(int q, int notQ, bool forbidden)
{
  Serial.print("Q:");
  Serial.print(q);
  Serial.print(" notQ:");
  Serial.print(notQ);
  Serial.print(" Forbidden:");
  Serial.println(forbidden);
}

void loop()
{
  int resetState = digitalRead(RESET_INPUT_PIN);
  digitalWrite(TRIGGER_OUTPUT_PIN, resetState);

  int q = digitalRead(Q_INPUT_PIN);
  int notQ = digitalRead(NOT_Q_INPUT_PIN);

  bool forbidden = isForbiddenState(q, notQ);

  setForbiddenLed(forbidden);
  printTriggerStatus(q, notQ, forbidden);

  delay(LOOP_DELAY_MS);
}
