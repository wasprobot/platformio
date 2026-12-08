#include <Arduino.h>
#include <LiquidCrystal.h>
#include <avr/pgmspace.h>

// LiquidCrystal(rs, enable, d4, d5, d6, d7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int POT_PIN = A0;
const int PIEZO_PIN = 8;
const int NUM_SONGS = 10;
int lastIndex = -1;

// Musical Note Frequencies (Hz)
#define REST 0
#define NOTE_G3 196
#define NOTE_GS3 208
#define NOTE_A3 220
#define NOTE_AS3 233
#define NOTE_B3 247
#define NOTE_C4 262
#define NOTE_CS4 277
#define NOTE_D4 294
#define NOTE_DS4 311
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_FS4 370
#define NOTE_G4 392
#define NOTE_GS4 415
#define NOTE_A4 440
#define NOTE_AS4 466
#define NOTE_B4 494
#define NOTE_C5 523
#define NOTE_CS5 554
#define NOTE_D5 587
#define NOTE_DS5 622
#define NOTE_E5 659
#define NOTE_F5 698
#define NOTE_G5 784

// 16x2 LCD Song Titles (<= 16 chars per line)
const char *line1[NUM_SONGS] = {
    "White",
    "Jingle",
    "Deck the",
    "We Wish You a",
    "Joy to the",
    "Auld Lang",
    "Jolly Old",
    "Winter",
    "Silent",
    "O Christmas"};

const char *line2[NUM_SONGS] = {
    "Christmas",
    "Bells",
    "Halls",
    "Merry Christmas",
    "World",
    "Syne",
    "Saint Nicholas",
    "Wonderland",
    "Night",
    "Tree"};

// Note Durations:
// Positive = standard note (1=whole, 2=half, 4=quarter, 8=eighth)
// Negative = dotted note (-2=dotted half, -4=dotted quarter, -8=dotted eighth)

// 0: White Christmas (Full Main Verse)
const int song0_notes[] PROGMEM = {
    NOTE_E4, NOTE_F4, NOTE_E4, NOTE_DS4, NOTE_E4, NOTE_F4, NOTE_FS4, NOTE_G4,
    NOTE_A4, NOTE_B4, NOTE_C5, NOTE_D5, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4,
    NOTE_C4, NOTE_D4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_A4, NOTE_G4,
    NOTE_C4, NOTE_D4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_A4, NOTE_G4,
    NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_C4};
const int song0_durs[] PROGMEM = {
    2, 8, 8, 8, 8, 2, 8, 1,
    4, 4, 4, 4, 8, 8, 8, 2,
    4, 4, -2, 8, 8, 2, 2,
    4, 4, -2, 8, 8, 2, 2,
    4, 4, 4, 4, -2, 1};

// 1: Jingle Bells (Full Chorus)
const int song1_notes[] PROGMEM = {
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_G4, NOTE_C4, NOTE_D4, NOTE_E4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_D4, NOTE_D4, NOTE_E4, NOTE_D4, NOTE_G4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_G4, NOTE_C4, NOTE_D4, NOTE_E4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_G4, NOTE_G4, NOTE_F4, NOTE_D4, NOTE_C4};
const int song1_durs[] PROGMEM = {
    4, 4, 2, 4, 4, 2,
    4, 4, -4, 8, 1,
    4, 4, -4, 8, 4, 4, 4, 8, 8,
    4, 4, 4, 4, 2, 2,
    4, 4, 2, 4, 4, 2,
    4, 4, -4, 8, 1,
    4, 4, -4, 8, 4, 4, 4, 8, 8,
    4, 4, 4, 4, 1};

// 2: Deck the Halls (Full Verse)
const int song2_notes[] PROGMEM = {
    NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4,
    NOTE_D4, NOTE_E4, NOTE_F4, NOTE_D4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_B3, NOTE_C4,
    NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4,
    NOTE_D4, NOTE_E4, NOTE_F4, NOTE_D4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_B3, NOTE_C4,
    NOTE_D4, NOTE_E4, NOTE_F4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_D4,
    NOTE_E4, NOTE_FS4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4,
    NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4};
const int song2_durs[] PROGMEM = {
    -4, 8, 4, 4, 4, 4, 4, 4,
    8, 8, 8, 8, -4, 8, 4, 4, 2,
    -4, 8, 4, 4, 4, 4, 4, 4,
    8, 8, 8, 8, -4, 8, 4, 4, 2,
    -4, 8, 4, 4, -4, 8, 4, 4,
    8, 8, 4, 8, 8, 4, 4, 4, 2,
    -4, 8, 4, 4, 4, 4, 4, 4,
    8, 8, 8, 8, -4, 8, 4, 4, 2};

// 3: We Wish You a Merry Christmas (Full Verse + Chorus)
const int song3_notes[] PROGMEM = {
    NOTE_C4, NOTE_F4, NOTE_F4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_D4,
    NOTE_D4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_C4,
    NOTE_C4, NOTE_A4, NOTE_A4, NOTE_AS4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_D4,
    NOTE_C4, NOTE_C4, NOTE_D4, NOTE_G4, NOTE_E4, NOTE_F4,
    NOTE_C4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4,
    NOTE_G4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_C5, NOTE_C4, NOTE_C4, NOTE_C4, NOTE_D4, NOTE_G4, NOTE_E4, NOTE_F4};
const int song3_durs[] PROGMEM = {
    4, 4, 8, 8, 8, 8, 4, 4,
    4, 4, 8, 8, 8, 8, 4, 4,
    4, 4, 8, 8, 8, 8, 4, 4,
    8, 8, 4, 4, 4, 2,
    4, 4, 4, 4, 2, 4, 4, 4, 4, 2,
    4, 4, 4, 4, 4, 4, 8, 8, 4, 4, 4, 2};

// 4: Joy to the World (Full Verse)
const int song4_notes[] PROGMEM = {
    NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4,
    NOTE_G4, NOTE_A4, NOTE_A4, NOTE_B4, NOTE_B4, NOTE_C5,
    NOTE_C5, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4, NOTE_G4, NOTE_F4, NOTE_E4,
    NOTE_C5, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4, NOTE_G4, NOTE_F4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_F4, NOTE_G4,
    NOTE_F4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_D4, NOTE_D4, NOTE_E4, NOTE_F4,
    NOTE_E4, NOTE_D4, NOTE_C4, NOTE_C5, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4};
const int song4_durs[] PROGMEM = {
    2, -4, 8, -2, 4, 2, 2, -2,
    4, -2, 4, -2, 4, -2,
    4, 4, 4, 4, 4, -4, 8, 4,
    4, 4, 4, 4, 4, -4, 8, 4,
    4, 4, 4, 4, 8, 8, -2,
    8, 8, 4, 4, 4, 8, 8, -2,
    8, 8, 4, 2, 4, -4, 8, 4, 4, 2, 2, 1};

// 5: Auld Lang Syne (Full Verse + Chorus)
const int song5_notes[] PROGMEM = {
    NOTE_G3, NOTE_C4, NOTE_C4, NOTE_C4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4,
    NOTE_C4, NOTE_C4, NOTE_E4, NOTE_G4, NOTE_A4,
    NOTE_A4, NOTE_G4, NOTE_E4, NOTE_E4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4,
    NOTE_C4, NOTE_A3, NOTE_A3, NOTE_G3, NOTE_C4,
    NOTE_A4, NOTE_G4, NOTE_E4, NOTE_E4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4,
    NOTE_A4, NOTE_G4, NOTE_E4, NOTE_E4, NOTE_G4, NOTE_A4,
    NOTE_C5, NOTE_G4, NOTE_E4, NOTE_E4, NOTE_C4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4,
    NOTE_C4, NOTE_A3, NOTE_A3, NOTE_G3, NOTE_C4};
const int song5_durs[] PROGMEM = {
    4, -4, 8, 4, 4, -4, 8, 4, 4,
    -4, 8, 4, 4, -2,
    4, -4, 8, 4, 4, -4, 8, 4, 4,
    -4, 8, 4, 4, -2,
    4, -4, 8, 4, 4, -4, 8, 4, 4,
    -4, 8, 4, 4, 4, -2,
    4, -4, 8, 4, 4, -4, 8, 4, 4,
    -4, 8, 4, 4, -2};

// 6: Jolly Old Saint Nicholas (Full Verse)
const int song6_notes[] PROGMEM = {
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_D4,
    NOTE_C4, NOTE_C4, NOTE_C4, NOTE_C4, NOTE_E4,
    NOTE_A3, NOTE_A3, NOTE_A3, NOTE_A3, NOTE_G3, NOTE_G3, NOTE_C4,
    NOTE_D4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_D4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_D4,
    NOTE_C4, NOTE_C4, NOTE_C4, NOTE_C4, NOTE_E4,
    NOTE_A3, NOTE_A3, NOTE_A3, NOTE_A3, NOTE_G3, NOTE_G3, NOTE_C4,
    NOTE_D4, NOTE_E4, NOTE_D4, NOTE_C4};
const int song6_durs[] PROGMEM = {
    4, 4, 4, 4, 4, 4, 2,
    4, 4, 4, 4, 1,
    4, 4, 4, 4, 4, 4, 2,
    4, 4, 4, 4, 1,
    4, 4, 4, 4, 4, 4, 2,
    4, 4, 4, 4, 1,
    4, 4, 4, 4, 4, 4, 2,
    4, 4, 4, 1};

// 7: Winter Wonderland (Full A-Section Verse)
const int song7_notes[] PROGMEM = {
    NOTE_G4, NOTE_G4, NOTE_G4, NOTE_E4, NOTE_G4, NOTE_G4, NOTE_G4, NOTE_E4,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_F4, NOTE_A4,
    NOTE_G4, NOTE_G4, NOTE_G4, NOTE_E4, NOTE_G4, NOTE_G4, NOTE_G4, NOTE_E4,
    NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4, NOTE_D4, NOTE_C4,
    NOTE_B3, NOTE_D4, NOTE_F4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4};
const int song7_durs[] PROGMEM = {
    -4, 8, 2, 2, -4, 8, 2, 2,
    -4, 8, 4, 4, 1,
    -4, 8, 2, 2, -4, 8, 2, 2,
    -4, 8, 4, 4, 2, 2,
    8, 8, 8, 8, 4, 4, 4, 4, 1};

// 8: Silent Night (Full Verse)
const int song8_notes[] PROGMEM = {
    NOTE_G4, NOTE_A4, NOTE_G4, NOTE_E4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_E4,
    NOTE_D5, NOTE_D5, NOTE_B4, NOTE_C5, NOTE_C5, NOTE_G4,
    NOTE_A4, NOTE_A4, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_E4,
    NOTE_A4, NOTE_A4, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_E4,
    NOTE_D5, NOTE_D5, NOTE_F5, NOTE_D5, NOTE_B4, NOTE_C5, NOTE_E5,
    NOTE_C5, NOTE_G4, NOTE_E4, NOTE_G4, NOTE_F4, NOTE_D4, NOTE_C4};
const int song8_durs[] PROGMEM = {
    -4, 8, 4, -2, -4, 8, 4, -2,
    2, 4, -2, 2, 4, -2,
    2, 4, -4, 8, 4, -4, 8, 4, -2,
    2, 4, -4, 8, 4, -4, 8, 4, -2,
    2, 4, -4, 8, 4, -2, -2,
    4, 4, 4, -4, 8, 4, -1};

// 9: O Christmas Tree (Full Verse)
const int song9_notes[] PROGMEM = {
    NOTE_C4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_A4,
    NOTE_A4, NOTE_G4, NOTE_A4, NOTE_AS4, NOTE_E4, NOTE_G4, NOTE_F4,
    NOTE_C4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_A4,
    NOTE_A4, NOTE_G4, NOTE_A4, NOTE_AS4, NOTE_E4, NOTE_G4, NOTE_F4,
    NOTE_C5, NOTE_C5, NOTE_A4, NOTE_D5, NOTE_C5, NOTE_C5, NOTE_AS4, NOTE_AS4,
    NOTE_AS4, NOTE_AS4, NOTE_G4, NOTE_C5, NOTE_AS4, NOTE_AS4, NOTE_A4, NOTE_A4,
    NOTE_C4, NOTE_F4, NOTE_F4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_A4,
    NOTE_A4, NOTE_G4, NOTE_A4, NOTE_AS4, NOTE_E4, NOTE_G4, NOTE_F4};
const int song9_durs[] PROGMEM = {
    4, -8, 16, 4, 4, -8, 16, -4,
    8, 8, 8, 4, 4, 4, 2,
    4, -8, 16, 4, 4, -8, 16, -4,
    8, 8, 8, 4, 4, 4, 2,
    8, 8, 8, -4, 8, 8, 8, -4,
    8, 8, 8, -4, 8, 8, 8, -4,
    4, -8, 16, 4, 4, -8, 16, -4,
    8, 8, 8, 4, 4, 4, 2};

// Lookup table of pointers to PROGMEM arrays and note counts
const int *const songNotes[NUM_SONGS] PROGMEM = {
    song0_notes, song1_notes, song2_notes, song3_notes, song4_notes,
    song5_notes, song6_notes, song7_notes, song8_notes, song9_notes};

const int *const songDurs[NUM_SONGS] PROGMEM = {
    song0_durs, song1_durs, song2_durs, song3_durs, song4_durs,
    song5_durs, song6_durs, song7_durs, song8_durs, song9_durs};

const int songLengths[NUM_SONGS] PROGMEM = {
    sizeof(song0_notes) / sizeof(int),
    sizeof(song1_notes) / sizeof(int),
    sizeof(song2_notes) / sizeof(int),
    sizeof(song3_notes) / sizeof(int),
    sizeof(song4_notes) / sizeof(int),
    sizeof(song5_notes) / sizeof(int),
    sizeof(song6_notes) / sizeof(int),
    sizeof(song7_notes) / sizeof(int),
    sizeof(song8_notes) / sizeof(int),
    sizeof(song9_notes) / sizeof(int)};
// Tempo in BPM (adjust higher for faster playback, lower for slower)
const int songTempos[NUM_SONGS] PROGMEM = {
    100, 140, 130, 140, 120,
    105, 130, 130, 95, 110};
void playSongFromProgmem(int songIndex)
{
  // Retrieve pointers, length, and tempo from Flash memory
  const int *notesPtr = (const int *)pgm_read_ptr(&songNotes[songIndex]);
  const int *dursPtr = (const int *)pgm_read_ptr(&songDurs[songIndex]);
  int totalNotes = pgm_read_word(&songLengths[songIndex]);
  int tempo = pgm_read_word(&songTempos[songIndex]);
  // Calculate the duration of a whole note in milliseconds
  int wholeNote = (60000 * 4) / tempo;
  for (int i = 0; i < totalNotes; i++)
  {
    // Interrupt immediately if the potentiometer is turned to a different song
    int currentIndex = map(analogRead(POT_PIN), 0, 1024, 0, NUM_SONGS);
    if (currentIndex != songIndex)
    {
      noTone(PIEZO_PIN);
      return;
    }
    int note = pgm_read_word(&notesPtr[i]);
    int divider = pgm_read_word(&dursPtr[i]);
    int noteDuration = 0;
    if (divider > 0)
    {
      noteDuration = wholeNote / divider;
    }
    else if (divider < 0)
    {
      // Negative numbers represent dotted notes (1.5x standard length)
      noteDuration = wholeNote / abs(divider);
      noteDuration *= 1.5;
    }
    if (note != REST)
    {
      // Play note for 90% of its duration, leaving 10% silence so notes articulate clearly
      tone(PIEZO_PIN, note, noteDuration * 0.9);
    }
    delay(noteDuration);
    noTone(PIEZO_PIN);
  }
}
void setup()
{
  lcd.begin(16, 2);
  pinMode(PIEZO_PIN, OUTPUT);
}
void loop()
{
  int index = map(analogRead(POT_PIN), 0, 1024, 0, NUM_SONGS);
  if (index != lastIndex)
  {
    lastIndex = index;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(line1[index]);
    lcd.setCursor(0, 1);
    lcd.print(line2[index]);
    playSongFromProgmem(index);
  }
  delay(50);
}