#pragma once
#include <Arduino.h>

#define YELLOW_LED 7
#define GREEN_LED  47
#define RED_LED    48

void setupStatusLeds();
void allLedsOff();
void yellowOn();
void greenOn();
void redOn();
