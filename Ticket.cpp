#include "Ticket.h"

Ticket::Ticket(int rid, int qt, int lid, TicketType t, int pc, int pr) {
    RID = rid;
    QT = qt;
    LID = lid;
    type = t;
    PC = pc;
    PR = pr;
    AT = -1;
    ST = -1;
    FT = -1;
    assignedTechID = -1;
    status = WAITING;
}

string Ticket::getTypeString() {
    if (type == NR) {
        return "NR";
    }
    if (type == SR) {
        return "SR";
    }
    return "UR";
}

void Ticket::printTicket() {
    cout << getTypeString() << " RID=" << RID << " QT=" << QT << " LID=" << LID << " PC=" << PC;
    if (type == UR)
        cout << " PR=" << PR;
    cout << endl;
}

void Ticket::printRID() {
    cout << RID;
}
