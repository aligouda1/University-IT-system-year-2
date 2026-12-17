#include "Organizer.h"

Organizer::Organizer() {
    numLocations = 0;
    numST = 0;
    numGT = 0;
}

Organizer::~Organizer() {
    Ticket* t = nullptr;
    CancellationRecord* c = nullptr;
    Technician* tech = nullptr;
    while (Registry.dequeue(t)) {
        delete t;
    }
    while (AllTechs.dequeue(tech)) {
        delete tech;
    }
    while (All_Cancellations.dequeue(c)) {
        delete c;
    }
}

void Organizer::moveToCompleted(Ticket* t) {
    if (t == nullptr) return;
    t->setStatus(COMPLETED);
    Completed_Tickets.enqueue(t);
}

void Organizer::moveToCancelled(Ticket* t) {
    if (t == nullptr) return;
    t->setStatus(CANCELLED);
    Cancelled_Tickets.enqueue(t);
}

Ticket* Organizer::findTicket(int rid) {
    for (Node<Ticket*>* n = Registry.getFrontNode(); n != nullptr; n = n->getNext()) {
        if (n->getItem()->getRID() == rid)
            return n->getItem();
    }
    return nullptr;
}

void Organizer::assignTicketToTech(Technician* tech, Ticket* t, int now) {
    int duration = problemTable.getDuration(t->getPC());
    if (duration < 1) duration = 1;
    t->setAT(now);
    t->setST(now);
    t->setFT(now + duration);
    t->setAssignedTechID(tech->getTID());
    t->setStatus(IN_SERVICE);
    tech->assignTicket(t, now + duration);
    itUnit.getBusyTechnicians().enqueueBusy(tech);
}

// 1) finish services due now and release their technicians
void Organizer::completeDueServices(int now) {
    BusyList& busy = itUnit.getBusyTechnicians();
    Technician* tech = nullptr;
    int pri;
    while (busy.peek(tech, pri) && tech->getFinishTime() <= now) {
        busy.dequeue(tech, pri);
        Ticket* t = tech->getAssignedTicket();
        tech->incrementBusyTime(t->getFT() - t->getST());
        tech->releaseTicket();
        itUnit.returnTechnician(tech);
        moveToCompleted(t);
    }
}

// 2) insert requests whose QT is the current minute (input order)
void Organizer::releaseRequests(int now) {
    Ticket* t = nullptr;
    while (All_Requests.peek(t) && t->getQT() <= now) {
        All_Requests.dequeue(t);
        t->setStatus(WAITING);
        itUnit.addWaitingTicket(t);
    }
}

// 3) cancellations whose CT is the current minute (input order)
void Organizer::processCancellations(int now) {
    CancellationRecord* c = nullptr;
    while (All_Cancellations.peek(c) && c->getCT() <= now) {
        All_Cancellations.dequeue(c);
        cancelTicket(c->getRID(), now);
        delete c;
    }
}

void Organizer::cancelTicket(int rid, int now) {
    Ticket* t = findTicket(rid);
    if (t == nullptr) return;                 // unknown ID
    if (t->getType() != NR) return;           // only NR can be cancelled
    if (t->getQT() > now) return;             // not released yet

    if (t->getStatus() == WAITING) {
        Ticket* removed = itUnit.getWaitingNR().removeByID(rid);
        if (removed != nullptr)
            moveToCancelled(removed);
    }
    else if (t->getStatus() == IN_SERVICE) {
        Technician* tech = itUnit.getBusyTechnicians().removeByTicketID(rid);
        if (tech != nullptr) {
            tech->incrementBusyTime(now - t->getAT());   // busy until released
            tech->releaseTicket();
            itUnit.returnTechnician(tech);
            moveToCancelled(t);
        }
    }
    // COMPLETED or already CANCELLED: ignored
}

// 4) centralized assignment: UR (GT then ST), then SR (ST), then NR (GT)
void Organizer::assignTickets(int now) {
    Ticket* t = nullptr;
    Technician* tech = nullptr;
    int pri;

    while (!itUnit.getWaitingUR().isEmpty()) {
        if (!itUnit.getFreeGT().isEmpty())
            itUnit.getFreeGT().dequeue(tech, pri);
        else if (!itUnit.getFreeST().isEmpty())
            itUnit.getFreeST().dequeue(tech, pri);
        else
            break;
        itUnit.getWaitingUR().dequeue(t, pri);
        assignTicketToTech(tech, t, now);
    }
    while (!itUnit.getWaitingSR().isEmpty() && !itUnit.getFreeST().isEmpty()) {
        itUnit.getFreeST().dequeue(tech, pri);
        itUnit.getWaitingSR().dequeue(t);
        assignTicketToTech(tech, t, now);
    }
    while (!itUnit.getWaitingNR().isEmpty() && !itUnit.getFreeGT().isEmpty()) {
        itUnit.getFreeGT().dequeue(tech, pri);
        itUnit.getWaitingNR().dequeue(t);
        assignTicketToTech(tech, t, now);
    }
}

bool Organizer::isFinished() const {
    return All_Requests.isEmpty() && All_Cancellations.isEmpty()
        && itUnit.areWaitingListsEmpty()
        && itUnit.getBusyTechnicians().isEmpty();
}

// nothing is running, no more input will arrive, yet tickets still wait
// (e.g. an SR in a file that has no specialist technician)
bool Organizer::isStuck() const {
    return All_Requests.isEmpty() && All_Cancellations.isEmpty()
        && itUnit.getBusyTechnicians().isEmpty()
        && !itUnit.areWaitingListsEmpty();
}
