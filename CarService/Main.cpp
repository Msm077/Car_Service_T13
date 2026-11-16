// Main.cpp - program entry point (UI part)
// NOTE: needs the PrintScreen() function added to Center (see the reply).

#include "UI.h"
#include "Center.h"
using namespace std;
#include <iostream>
int main() {
    UI ui;
    ui.readMode();                                 // Interactive or Silent
    string inputFile = ui.readInputFileName();
    string outputFile = ui.readOutputFileName();
    Center center;

    if (!ui.isInteractive()) ui.printSilentStart();

  
    if (!ui.isInteractive()) ui.printSilentEnd();
    return 0;
}