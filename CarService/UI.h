#ifndef UI_H
#define UI_H

#include <iostream>
using namespace std;
#include "LinkedQueue.h" 
#include "priQueue.h"
#include "ArrayStack.h"

/**
 * UI class: reads input from the user and prints to the console.
 * It does NOT read or write the input/output files, it only asks for their names.
 *
 * Printing a list: the UI goes through the list using only its public functions
 * (dequeue/enqueue, pop/push) and puts every item back in the same order,
 * Items are printed with operator<< (see CarPrint.h).
 */
class UI {
public:
    enum class Mode { INTERACTIVE, SILENT };

private:
    Mode mode;
    string inputFileName;
    string outputFileName;
    bool runToEnd = false;

    // ---------- helpers ----------
    static void skipRestOfLine();
    static string readWord(const string& prompt);
    static void printHeader(const string& title, char fill);

    // going through a list with its public functions
    // Each walkItems(): visits ALL items, prints the first maxItems of them
    // (-1 = all, 0 = none), puts everything back in the same order, and
    // returns how many items the list has.

    // Queues (IDLE, LATE, REDY, waiting lists, free bays, ...).
    // Items must be unique (they are: each car/bay pointer is in one list only).
    template <class T>
    static int walkItems(LinkedQueue<T>& q, int maxItems) {
        int count = 0;
        T first;
        if (!q.peek(first)) return 0;
        T front = first;
        do {
            T item;
            q.dequeue(item);
            if (maxItems < 0 || count < maxItems) cout << item << ' ';
            q.enqueue(item);
            count++;
            q.peek(front);
        } while (!(front == first));
        return count;
    }

    // Priority queues (ERLY, DIAG, IN-SERVICE, ...): highest priority first.
    template <class T>
    static int walkItems(priQueue<T>& q, int maxItems) {
        priQueue<T> temp;
        T item;
        int pri = 0;
        int count = 0;
        while (q.dequeue(item, pri)) {
            if (maxItems < 0 || count < maxItems) cout << item << ' ';
            temp.enqueue(item, pri);
            count++;
        }
        while (temp.dequeue(item, pri)) q.enqueue(item, pri);
        return count;
    }

    // Stacks (CNCL, FNSH): prints from the top, so the latest time comes first.
    template <class T>
    static int walkItems(ArrayStack<T>& s, int maxItems) {
        ArrayStack<T> temp;
        T item;
        int count = 0;
        while (s.pop(item)) {
            if (maxItems < 0 || count < maxItems) cout << item << ' ';
            temp.push(item);
            count++;
        }
        while (temp.pop(item)) s.push(item);
        return count;
    }

    // Prints "<count> <label> " then the list's items, then a newline.
    template <class L>
    static void printLine(const string& label, L& list) {
        cout << walkItems(list, 0) << ' ' << label << ' ';   // count only
        walkItems(list, -1);                                      // print all items
        cout << '\n';
    }

public:
    UI();

    // ---------- reading from the user ----------
    Mode readMode();                    // asks for Interactive / Silent
    string readInputFileName();    // asks for the input file name
    string readOutputFileName();   // asks for the output file name

    // ---------- getters ----------
    Mode getMode() const;
    bool isInteractive() const;
    const string& getInputFileName() const;
    const string& getOutputFileName() const;

    // ---------- silent mode messages ----------
    void printSilentStart() const;
    void printSilentEnd() const;

    // Waits for the user to press Enter.
    void waitForKey();

    /**
     * Prints the whole output screen for one timestep (interactive mode only;
     * does nothing in silent mode) and then waits for Enter.
     * Takes the lists by reference.
     */
    template <class IdleL, class ErlyL, class LateL, class RedyL,
        class FreeDiagL, class DiagL,
        class WaitMBL, class WaitEBL, class WaitWBL,
        class FreeMBL, class FreeEBL, class FreeWBL,
        class ServL, class CnclL, class FnshL>
    void printTimestep(int timestep,
        IdleL& idle, ErlyL& erly, LateL& late, RedyL& redy,
        FreeDiagL& freeDiag, DiagL& diag,
        WaitMBL& waitMB, WaitEBL& waitEB, WaitWBL& waitWB,
        FreeMBL& freeMB, FreeEBL& freeEB, FreeWBL& freeWB,
        ServL& serv, CnclL& cncl, FnshL& fnsh)
    {
        if (mode != Mode::INTERACTIVE || runToEnd) return;

        const int maxIdleToPrint = 15;   // spec: only the first 15 IDLE cars

        cout << "Current Timestep:" << timestep << '\n';

        // IDLE
        printHeader("IDLE Cars [CarID, VT, PT]", '=');
        cout << walkItems(idle, 0) << " cars: ";             // count only
        walkItems(idle, maxIdleToPrint);                          // first 15 only
        cout << "\n\n";

        // ERLY & LATE & REDY
        printHeader("ERLY & LATE & REDY Cars [CarID, VT, PT]", '=');
        printLine("ERLY:", erly);
        printLine("LATE:", late);
        printLine("REDY:", redy);
        cout << '\n';

        // Free diagnosis bays
        printHeader("Free Diagnosis Bays IDs", '-');
        printLine("Diag Bays:", freeDiag);
        cout << '\n';

        // DIAG
        printHeader("DIAG Cars [CarID, Diag Bay ID]", '=');
        printLine("Cars in Diag:", diag);
        cout << '\n';

        // Waiting for service (MB, EB, WB)
        printHeader("Cars waiting for Service [CarID, next Serv Time]", '=');
        printLine("MB cars waiting:", waitMB);
        printLine("EB cars waiting:", waitEB);
        printLine("WB cars waiting:", waitWB);
        cout << '\n';

        // Free service bays
        printHeader("Free Bays IDs", '-');
        printLine("MB free:", freeMB);
        printLine("EB free:", freeEB);
        printLine("WB free:", freeWB);
        cout << '\n';

        // In service
        printHeader("In-Service Cars [CarID, Bay ID]", '=');
        printLine("Cars in Serv:", serv);
        cout << '\n';

        // CNCL (a stack: latest cancel time is on top, so it prints first)
        printHeader("CNCL Cars [CarID, CancelTime]", '=');
        printLine("cancelled:", cncl);
        cout << '\n';

        // FNSH (a stack: latest finish time is on top, so it prints first)
        printHeader("FNSH Cars [CarID, FinishTime]", '=');
        printLine("DONE:", fnsh);
        cout << '\n';


        cout << "PRESS enter KEY TO MOVE TO NEXT STEP ,or r THEN enter TO RUN TO THE END" << endl;
        //waitForKey();
    }
    bool isRunningToEnd() const { return runToEnd; }
    void resetRunToEnd() { runToEnd = false; }
};

#endif // UI_H