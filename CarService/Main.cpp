// ============================================================================
// ui_test.cpp - simple test for the UI class only.
// Numbers (ints) stand in for cars and bays, so Car/Service are not needed.
//
// Build:  g++ ui_test.cpp UI.cpp -o ui_test
// Run:    ./ui_test     (choose 1 = Interactive, then press Enter after each screen)
//                       (choose 2 = Silent, you should see only the 2 silent messages)
// ============================================================================

#include <iostream>
#include "LinkedQueue.h"   // your lab queue WITH the GetCount() and print() additions
#include "UI.h"

int main() {
    UI ui;

    // 1) test the input functions
    ui.readMode();
    std::string inFile = ui.readInputFileName();
    std::string outFile = ui.readOutputFileName();

    if (ui.isInteractive()) {
        std::cout << "\nMode: Interactive | input: " << inFile
            << " | output: " << outFile << "\n\n";
    }
    else {
        ui.printSilentStart();
    }

    // 2) the 15 lists the screen needs
    LinkedQueue<int> idle, erly, late, redy;
    LinkedQueue<int> freeDiag, diag;
    LinkedQueue<int> waitMB, waitEB, waitWB;
    LinkedQueue<int> freeMB, freeEB, freeWB;
    LinkedQueue<int> serv, cncl, fnsh;

    for (int i = 1; i <= 20; i++) idle.enqueue(i);   // 20 idle cars: only the first 15 must print
    late.enqueue(7);
    freeDiag.enqueue(4);  freeDiag.enqueue(1);  freeDiag.enqueue(10);
    freeMB.enqueue(14);   freeMB.enqueue(11);
    waitMB.enqueue(74);   waitMB.enqueue(30);
    serv.enqueue(18);
    cncl.enqueue(99);
    fnsh.enqueue(91);     fnsh.enqueue(78);

    // 3) print 3 timesteps; each step one idle car "arrives" and becomes ERLY
    for (int t = 1; t <= 3; t++) {
        int car;
        idle.dequeue(car);
        erly.enqueue(car);

        ui.printTimestep(t, idle, erly, late, redy, freeDiag, diag,
            waitMB, waitEB, waitWB, freeMB, freeEB, freeWB,
            serv, cncl, fnsh);          // prints nothing in silent mode
    }

    if (!ui.isInteractive()) ui.printSilentEnd();

    return 0;
}