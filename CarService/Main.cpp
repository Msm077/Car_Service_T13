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

    // TODO: replace this fixed loop with the real simulation loop,
    //       e.g. "until every car is FNSH or CNCL".
    for (int t = 1; t <= 3; t++) {
        center.Update();               // moves the cars for this timestep
        center.PrintScreen(ui, t);     // prints the screen (nothing in silent mode)
    }

    if (!ui.isInteractive()) ui.printSilentEnd();
    return 0;
}