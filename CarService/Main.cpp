// Main.cpp - program entry point (UI part)
// NOTE: needs the PrintScreen() function added to Center (see the reply).

#include "UI.h"
#include "Center.h"
#include "Car.h"
#include <iostream>
using namespace std;

int main() {
    UI ui;
    ui.readMode();                                 // Interactive or Silent
    string inputFile = ui.readInputFileName();
    string outputFile = ui.readOutputFileName();
    Center center;
    
    if (!ui.isInteractive()) ui.printSilentStart();

    center.Update(ui, inputFile, outputFile);;
    if (!ui.isInteractive()) ui.printSilentEnd();
    return 0;
}