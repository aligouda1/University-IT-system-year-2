#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>
#include "Defs.h"
using namespace std;

class Ticket {
private:
    int RID;
    int QT;
    int LID;
    TicketType type;
    int PC;
    int PR;
    int AT;
    int ST;
    int FT;
    int assignedTechID;
    TicketStatus status;

public:
    Ticket(int rid, int qt, int lid, TicketType t, int pc, int pr = 0);

    int getRID() const { 
        return RID;
    }
    int getQT() const {
        return QT; 
    }
    int getLID() const {
        return LID;
    }
    TicketType getType() const {
        return type; 
    }
    int getPC() const {
        return PC;
    }
    int getPR() const {
        return PR; 
    }
    int getAT() const {
        return AT;
    }
    int getST() const {
        return ST; 
    }
    int getFT() const { 
        return FT; 
    }
    int getAssignedTechID() const {
        return assignedTechID;
    }
    TicketStatus getStatus() const { 
        return status; 
    }

    void setAT(int at) {
        AT = at; 
    }
    void setST(int st) {
        ST = st;
    }
    void setFT(int ft) {
        FT = ft;
    }
    void setAssignedTechID(int id) {
        assignedTechID = id; 
    }

    void setStatus(TicketStatus s) {
        status = s;
    }
    void printRID();

    int getWaitingTime() const {
        return ST - QT;
    }
    int getResolutionTime() const {
        return FT - QT;
    }

    string getTypeString();
    void printTicket();
};

#endif
