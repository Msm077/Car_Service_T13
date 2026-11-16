#define UI_H

#include <iostream>
#include <string>
using namespace std;
 
/**
 * UI class: reads input from the user and prints to the console.
 * It does NOT read or write the input/output files, it only asks for their names.
 *
 * any   list passed to printTimestep() must be with the two allowed additions: 
 - int  GetCount() const 
 - void print(int maxItems = -1) const   -> prints the items only (no header,
 *        no count, no newline); -1 means all items. The IDLE list is printed
         with maxItems = 15.
 * The per-item format (e.g. "[C43, 90, 82]") comes from your operator<< for Car*.
 */class UI {
 public:
     enum class Mode { INTERACTIVE, SILENT };

 private:
     Mode mode;
     string inputFileName;
     string outputFileName;

     // helper
     static void skipRestOfLine();
     static string readWord(const string& prompt);
     static void printHeader(const string& title, char fill);

     // Prints "<count> <label> " then the list's items, then a newline.
     template <class L>
     static void printLine(const string& label, L& list) {
         cout << list.GetCount() << ' ' << label << ' ';
         list.print();
         cout << '\n';
     }

 public:
     UI();

     // reading from the user
     Mode readMode();                    // asks for Interactive / Silent
     string readInputFileName();    // asks for the input file name
     string readOutputFileName();   // asks for the output file name

     // getters
     Mode getMode() const;
     bool isInteractive() const;
     const string& getInputFileName() const;
     const string& getOutputFileName() const;

     //silent mode messages
     void printSilentStart() const;
     void printSilentEnd() const;

     // Waits for a key press (any key on Windows, Enter on other systems).
     void waitForKey() const;

     /*
   Prints the whole outputs screen for one timestep (interactive mode only;
       does nothing in silent mode) and then waits for a key press.
       Takes the lists by reference; if you hold pointers, pass *ptr.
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
         ServL& serv, CnclL& cncl, FnshL& fnsh) const
     {
         if (mode != Mode::INTERACTIVE) return;

         const int maxIdleToPrint = 15;   // spec: only the first 15 IDLE cars

         cout << "Current Timestep:" << timestep << '\n';

         // IDLE
         printHeader("IDLE Cars [CarID, VT, PT]", '=');
         cout << idle.GetCount() << " cars: ";
         idle.print(maxIdleToPrint);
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

         // Free service bays (WB prints ID & remaining capacity from its own print())
         printHeader("Free Bays IDs", '-');
         printLine("MB free:", freeMB);
         printLine("EB free:", freeEB);
         printLine("WB free:", freeWB);
         cout << '\n';

         // In service
         printHeader("In-Service Cars [CarID, Bay ID]", '=');
         printLine("Cars in Serv:", serv);
         cout << '\n';

         // CNCL (the list itself must be in descending order of cancel time)
         printHeader("CNCL Cars [CarID, CancelTime]", '=');
         printLine("cancelled:", cncl);
         cout << '\n';

         // FNSH (the list itself must be in descending order of finish time)
         printHeader("FNSH Cars [CarID, FinishTime]", '=');
         printLine("DONE:", fnsh);
         cout << '\n';

         cout << "PRESS enter KEY TO MOVE TO NEXT STEP !" << endl;
         waitForKey();
     }
 };