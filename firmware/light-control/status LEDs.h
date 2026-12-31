#pragma once
#include <Arduino.h>

#define YELLOW_LED 7
#define GREEN_LED  47
#define RED_LED    48

inline void setupStatusLeds() {
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
}

inline void allLedsOff() {
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
}

inline void yellowOn() {
  allLedsOff();
  digitalWrite(YELLOW_LED, HIGH);
}

inline void greenOn() {
  allLedsOff();
  digitalWrite(GREEN_LED, HIGH);
}

inline void redOn() {
  allLedsOff();
  digitalWrite(RED_LED, HIGH);
}
