// University IT Support Management System - final phase (main)
// All logic lives in the project classes; main only drives the simulation.
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include "Defs.h"
#include "UI.h"
#include "Organizer.h"
using namespace std;

static const char* OUTPUT_FILE = "output.txt";

// ---------- Interactive Mode screen ----------
static void showState(Organizer& org, int now) {
    ITUnit& it = org.getITUnit();
    ProblemTable& pt = org.getProblemTable();

    cout << "==============================" << endl;
    cout << "Current Minute: " << now << endl;
    cout << "------ Waiting tickets (scheduling order) ------" << endl;

    cout << "UR (" << it.getWaitingUR().getCount() << "): ";
    for (PriNode<Ticket*>* n = it.getWaitingUR().getHeadNode(); n; n = n->getNext()) {
        Ticket* t = n->getData();
        cout << t->getRID() << "[PR=" << t->getPR() << ",Loc=" << org.getLocations().getLocationName(t->getLID())
             << ",Cat=" << pt.getCategory(t->getPC()) << "] ";
    }
    cout << endl;

    cout << "SR (" << it.getWaitingSR().getCount() << "): ";
    for (Node<Ticket*>* n = it.getWaitingSR().getFrontNode(); n; n = n->getNext()) {
        Ticket* t = n->getItem();
        cout << t->getRID() << "[Loc=" << org.getLocations().getLocationName(t->getLID())
             << ",Cat=" << pt.getCategory(t->getPC()) << "] ";
    }
    cout << endl;

    cout << "NR (" << it.getWaitingNR().getCount() << "): ";
    for (Node<Ticket*>* n = it.getWaitingNR().getFrontNode(); n; n = n->getNext()) {
        Ticket* t = n->getItem();
        cout << t->getRID() << "[Loc=" << org.getLocations().getLocationName(t->getLID())
             << ",Cat=" << pt.getCategory(t->getPC()) << "] ";
    }
    cout << endl;

    cout << "------ Technicians ------" << endl;
    cout << "Available: ST = " << it.getFreeST().getCount()
         << ", GT = " << it.getFreeGT().getCount() << endl;
    cout << "Working (" << it.getBusyTechnicians().getCount() << "): ";
    for (PriNode<Technician*>* n = it.getBusyTechnicians().getHeadNode(); n; n = n->getNext()) {
        Technician* tech = n->getData();
        cout << (tech->getType() == ST ? "ST" : "GT") << tech->getTID()
             << " -> " << tech->getAssignedTicket()->getTypeString()
             << tech->getAssignedTicket()->getRID() << "  ";
    }
    cout << endl;

    cout << "------ Completed tickets (" << org.getCompleted().getCount() << ") ------" << endl;
    for (Node<Ticket*>* n = org.getCompleted().getFrontNode(); n; n = n->getNext())
        cout << n->getItem()->getRID() << " ";
    cout << endl;

    cout << "------ Cancelled tickets (" << org.getCancelled().getCount() << ") ------" << endl;
    for (Node<Ticket*>* n = org.getCancelled().getFrontNode(); n; n = n->getNext())
        cout << n->getItem()->getRID() << " ";
    cout << endl;
}

// ---------- output file ----------
static bool writeOutputFile(Organizer& org, int T) {
    ofstream out(OUTPUT_FILE);
    if (!out.is_open())
        return false;

    // completed rows (queue is already in FT, then RID order)
    out << "FT RID QT WT ST AT TID LID\n";
    int doneNR = 0, doneSR = 0, doneUR = 0;
    long long sumWT = 0, sumRT = 0;
    for (Node<Ticket*>* n = org.getCompleted().getFrontNode(); n; n = n->getNext()) {
        Ticket* t = n->getItem();
        out << t->getFT() << " " << t->getRID() << " " << t->getQT() << " "
            << t->getWaitingTime() << " " << t->getST() << " " << t->getAT() << " "
            << t->getAssignedTechID() << " " << t->getLID() << "\n";
        sumWT += t->getWaitingTime();
        sumRT += t->getResolutionTime();
        if (t->getType() == NR) doneNR++;
        else if (t->getType() == SR) doneSR++;
        else doneUR++;
    }
    int completed = org.getCompleted().getCount();

    int reqNR = 0, reqSR = 0, reqUR = 0;
    for (Node<Ticket*>* n = org.getRegistry().getFrontNode(); n; n = n->getNext()) {
        TicketType ty = n->getItem()->getType();
        if (ty == NR) reqNR++;
        else if (ty == SR) reqSR++;
        else reqUR++;
    }

    int techCount = org.getTechnicians().getCount();
    long long totalBusy = 0;
    for (Node<Technician*>* n = org.getTechnicians().getFrontNode(); n; n = n->getNext())
        totalBusy += n->getItem()->getBusyTime();

    double avgWT = completed ? (double)sumWT / completed : 0.0;
    double avgRT = completed ? (double)sumRT / completed : 0.0;
    double avgBusy = techCount ? (double)totalBusy / techCount : 0.0;
    double util = (techCount && T > 0) ? 100.0 * totalBusy / ((double)techCount * T) : 0.0;

    out << "\nRequests: " << org.getRegistry().getCount()
        << " [NR: " << reqNR << ", SR: " << reqSR << ", UR: " << reqUR << "]\n";
    out << "Completed: " << completed
        << " [NR: " << doneNR << ", SR: " << doneSR << ", UR: " << doneUR << "]\n";
    out << "Cancelled: " << org.getCancelled().getCount() << "\n";
    out << "Locations: " << org.getNumLocations() << "\n";
    out << "Technicians: " << techCount
        << " [Specialist: " << org.getNumST() << ", General: " << org.getNumGT() << "]\n";
    out << fixed << setprecision(2);
    out << "Average waiting time: " << avgWT << "\n";
    out << "Average resolution time: " << avgRT << "\n";
    out << "Average busy time: " << avgBusy << "\n";
    out << "Simulation time: " << T << "\n";
    out << "Average utilisation: " << util << "%\n";

    out << "Individual busy times: ";
    bool first = true;
    for (Node<Technician*>* n = org.getTechnicians().getFrontNode(); n; n = n->getNext()) {
        if (!first) out << "; ";
        out << "technician " << n->getItem()->getTID() << " = " << n->getItem()->getBusyTime();
        first = false;
    }
    out << ". Total = " << totalBusy << " minutes.\n";

    // ticket counts by location
    out << "\nTickets by location:\n";
    for (int lid = 1; lid <= org.getNumLocations(); lid++) {
        int cnt = 0;
        for (Node<Ticket*>* n = org.getRegistry().getFrontNode(); n; n = n->getNext())
            if (n->getItem()->getLID() == lid) cnt++;
        out << org.getLocations().getLocationName(lid) << " (LID " << lid << "): " << cnt << "\n";
    }

    out.close();
    return true;
}

int main() {
    UI ui;
    ui.selectMode();
    string filename = ui.getInputFileName();

    Organizer org;
    if (!org.loadInputFile(filename))
        return 1;

    if (!ui.isInteractive())
        ui.printSilentStart();

    int now = 1;
    while (true) {
        org.completeDueServices(now);     // 1. finish services, release technicians
        org.releaseRequests(now);         // 2. insert tickets with QT == now
        org.processCancellations(now);    // 3. cancellations with CT == now
        org.assignTickets(now);           // 4. centralized assignment

        bool done = org.isFinished();
        if (ui.isInteractive()) {         // 5. display, then advance
            showState(org, now);
            if (!done)
                ui.waitForEnter();
        }

        if (done)
            break;
        if (org.isStuck()) {
            cout << "Warning: some tickets can never be served (no eligible technician)." << endl;
            break;
        }
        now++;
    }

    bool ok = writeOutputFile(org, now);
    if (ui.isInteractive())
        cout << "Simulation ends" << (ok ? ", Output file created" : "") << endl;
    else
        ui.printSilentEnd(ok);
    return ok ? 0 : 1;
}
