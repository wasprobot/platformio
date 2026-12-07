#include <Arduino.h>
#include <LiquidCrystal.h>

// Initialize the library with the interface pins:
// LiquidCrystal(rs, enable, d4, d5, d6, d7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int NUM_GREETINGS = 10;

const char *line1[NUM_GREETINGS] = {
    "Happy",
    "Merry",
    "Season's",
    "Warm",
    "Joyful",
    "Peaceful",
    "Festive",
    "Winter",
    "Bright",
    "Cheers"};

const char *line2[NUM_GREETINGS] = {
    "Holidays!",
    "Christmas!",
    "Greetings!",
    "Wishes!",
    "Celebrations!",
    "New Year!",
    "Cheer!",
    "Wonderland!",
    "Blessings!",
    "To You!"};

const int POT_PIN = A0;
int lastIndex = -1;

void setup()
{
  lcd.begin(16, 2); // Set up the LCD's number of columns and rows
}

void loop()
{
  int potValue = analogRead(POT_PIN);
  int index = potValue / 100 - 1;

  // Only update the LCD when the potentiometer value actually changes
  if (index != lastIndex)
  {
    lastIndex = index;

    lcd.setCursor(0, 0);
    lcd.print("                "); // Clear previous line
    lcd.setCursor(0, 0);
    lcd.print(line1[index]);

    lcd.setCursor(0, 1);
    lcd.print("                "); // Clear previous line
    lcd.setCursor(0, 1);
    lcd.print(line2[index]);
  }

  delay(50); // Short delay for stability
}
