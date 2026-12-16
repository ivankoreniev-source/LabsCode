#include <Adafruit_NeoPixel.h>

const int RGB_PIN = 3;
const int LED_COUNT = 4;
const int LED_BRIGHTNESS = 150;

const int SERIAL_RATE = 9600;
const int SERIAL_TIMEOUT_MS = 20;
const int MIN_COLOR = 0;
const int MAX_COLOR = 255;

Adafruit_NeoPixel rgbMatrix(LED_COUNT, RGB_PIN, NEO_GRB + NEO_KHZ800);

int redValue = MIN_COLOR;
int greenValue = MIN_COLOR;
int blueValue = MIN_COLOR;

void initPins()
{
  pinMode(RGB_PIN, OUTPUT);
  digitalWrite(RGB_PIN, LOW);
}

void initUart()
{
  Serial.begin(SERIAL_RATE);
  Serial.setTimeout(SERIAL_TIMEOUT_MS);
}

void initRgbMatrix()
{
  rgbMatrix.begin();
  rgbMatrix.setBrightness(LED_BRIGHTNESS);
  rgbMatrix.clear();
  rgbMatrix.show();
}

bool hasColorData()
{
  while (Serial.available() > 0)
  {
    char next = (char)Serial.peek();

    if (next >= '0' && next <= '9')
    {
      return true;
    }

    Serial.read();
  }

  return false;
}

void readColor()
{
  redValue = constrain(Serial.parseInt(), MIN_COLOR, MAX_COLOR);
  greenValue = constrain(Serial.parseInt(), MIN_COLOR, MAX_COLOR);
  blueValue = constrain(Serial.parseInt(), MIN_COLOR, MAX_COLOR);
}

void showColor(int red, int green, int blue)
{
  uint32_t color = rgbMatrix.Color(red, green, blue);

  for (int i = 0; i < LED_COUNT; i++)
  {
    rgbMatrix.setPixelColor(i, color);
  }

  rgbMatrix.show();
}

void setup()
{
  initPins();
  initUart();
  initRgbMatrix();
}

void loop()
{
  if (hasColorData())
  {
    readColor();
    showColor(redValue, greenValue, blueValue);
  }
}
