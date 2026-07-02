#ifndef DISPLAY_H
#define DISPLAY_H

void displayInit();
void displayWelcome();
void displayDrawLayout();

void displayValues(float temperature,
                   float humidity,
                   bool fahrenheit);

#endif