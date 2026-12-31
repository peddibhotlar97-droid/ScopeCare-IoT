#include "status_leds.h"

void setupStatusLeds() {
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
}

void allLedsOff() {
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
}

void yellowOn() {
  allLedsOff();
  digitalWrite(YELLOW_LED, HIGH);
}

void greenOn() {
  allLedsOff();
  digitalWrite(GREEN_LED, HIGH);
}

void redOn() {
  allLedsOff();
  digitalWrite(RED_LED, HIGH);
}
