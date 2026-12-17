#ifndef NRQUEUE_H
#define NRQUEUE_H

#include "Queue.h"
#include "Ticket.h"

class NRQueue : public Queue<Ticket*> {
public:
    Ticket* removeByID(int rid);
    Ticket* getWaitingTicket() const;
};

#endif
