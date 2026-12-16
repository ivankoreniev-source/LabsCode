#include <SPI.h>
#include <LiquidCrystal.h>

const int LCD_RS_PIN = 7;
const int LCD_E_PIN = 6;
const int LCD_D4_PIN = 5;
const int LCD_D5_PIN = 4;
const int LCD_D6_PIN = 3;
const int LCD_D7_PIN = 2;
const int POT_CS_PIN = 10;

const unsigned long SPI_FREQ_HZ = 1000000UL;
const int SPI_DATA_MODE = SPI_MODE0;

const int POT_MIN_VALUE = 0;
const int POT_MAX_VALUE = 20;
const int POT_STEP = 1;

const int LCD_COLS = 16;
const int LCD_ROWS = 2;
const int LCD_FIRST_COL = 0;
const int LCD_TITLE_ROW = 0;
const int LCD_VALUE_ROW = 1;

const int STEP_DELAY = 500;

LiquidCrystal lcd(
  LCD_RS_PIN,
  LCD_E_PIN,
  LCD_D4_PIN,
  LCD_D5_PIN,
  LCD_D6_PIN,
  LCD_D7_PIN
);

int currentContrast = POT_MIN_VALUE;
int contrastDirection = POT_STEP;

void initPins()
{
  pinMode(POT_CS_PIN, OUTPUT);
  digitalWrite(POT_CS_PIN, HIGH);
}

void initSpi()
{
  SPI.begin();
}

void initDisplay()
{
  lcd.begin(LCD_COLS, LCD_ROWS);
  lcd.clear();
}

void showTitle()
{
  lcd.setCursor(LCD_FIRST_COL, LCD_TITLE_ROW);
  lcd.print("SPI Lab LCD 1602");
}

void setContrast(byte value)
{
  SPI.beginTransaction(SPISettings(SPI_FREQ_HZ, MSBFIRST, SPI_DATA_MODE));
  digitalWrite(POT_CS_PIN, LOW);
  SPI.transfer(value);
  digitalWrite(POT_CS_PIN, HIGH);
  SPI.endTransaction();
}

void showContrast(byte value)
{
  lcd.setCursor(LCD_FIRST_COL, LCD_VALUE_ROW);
  lcd.print("Contrast: ");
  lcd.print(value);
  lcd.print("   ");
}

void stepContrast()
{
  currentContrast += contrastDirection;
}

void clampContrast()
{
  currentContrast = constrain(currentContrast, POT_MIN_VALUE, POT_MAX_VALUE);
}

void updateContrastDirection()
{
  if (currentContrast == POT_MAX_VALUE)
  {
    contrastDirection = -POT_STEP;
  }

  if (currentContrast == POT_MIN_VALUE)
  {
    contrastDirection = POT_STEP;
  }
}

void setup()
{
  initPins();
  initSpi();
  initDisplay();
  showTitle();
}

void loop()
{
  setContrast(currentContrast);
  showContrast(currentContrast);
  stepContrast();
  clampContrast();
  updateContrastDirection();
  delay(STEP_DELAY);
}
