#ifndef ORGANIZER_H
#define ORGANIZER_H
#include <string>
#include "Defs.h"
#include "Queue.h"
#include "Ticket.h"
#include "Technician.h"
#include "CancellationRecord.h"
#include "NRQueue.h"
#include "UrgentPQ.h"
#include "BusyList.h"
#include "ITUnit.h"
#include "LocationsArray.h"
#include "ProblemTable.h"
using namespace std;

class Organizer {
private:
    Queue<Ticket*> All_Requests;                    // not yet released (FIFO by QT)
    Queue<CancellationRecord*> All_Cancellations;   // not yet processed (FIFO by CT)
    Queue<Ticket*> Completed_Tickets;               // in output order (FT, RID)
    Queue<Ticket*> Cancelled_Tickets;
    Queue<Ticket*> Registry;                        // every ticket, owns the memory
    Queue<Technician*> AllTechs;                    // every technician, in ID order
    ITUnit itUnit;
    LocationsArray locations;
    ProblemTable problemTable;
    int numLocations, numST, numGT;

public:
    Organizer();
    ~Organizer();

    bool loadInputFile(string filename);

    // ---- one simulation minute, in the order required by the project ----
    void completeDueServices(int now);      // 1
    void releaseRequests(int now);          // 2
    void processCancellations(int now);     // 3
    void assignTickets(int now);            // 4
    bool isFinished() const;                // termination check
    bool isStuck() const;                   // waiting tickets that can never be served

    void moveToCompleted(Ticket* t);
    void moveToCancelled(Ticket* t);
    void assignTicketToTech(Technician* tech, Ticket* t, int now);
    void cancelTicket(int rid, int now);
    Ticket* findTicket(int rid);

    ITUnit& getITUnit() { return itUnit; }
    const Queue<Ticket*>& getCompleted() const { return Completed_Tickets; }
    const Queue<Ticket*>& getCancelled() const { return Cancelled_Tickets; }
    const Queue<Ticket*>& getRegistry() const { return Registry; }
    const Queue<Technician*>& getTechnicians() const { return AllTechs; }
    const LocationsArray& getLocations() const { return locations; }
    ProblemTable& getProblemTable() { return problemTable; }
    int getNumLocations() const { return numLocations; }
    int getNumST() const { return numST; }
    int getNumGT() const { return numGT; }
};
#endif
