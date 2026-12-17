#include "BusyList.h"
#include "Ticket.h"

bool BusyList::finishesBefore(Technician* a, Technician* b) const {
    if (a->getFinishTime() != b->getFinishTime())
        return a->getFinishTime() < b->getFinishTime();

    Ticket* ta = a->getAssignedTicket();
    Ticket* tb = b->getAssignedTicket();
    if (ta == nullptr) return false;
    if (tb == nullptr) return true;
    return ta->getRID() < tb->getRID();
}

void BusyList::enqueueBusy(Technician* tech) {
    if (tech == nullptr) return;

    PriNode<Technician*>* newNode =
        new PriNode<Technician*>(tech, tech->getFinishTime());

    if (head == nullptr || finishesBefore(tech, head->getData())) {
        newNode->setNext(head);
        head = newNode;
    } else {
        PriNode<Technician*>* current = head;
        while (current->getNext() != nullptr &&
               !finishesBefore(tech, current->getNext()->getData())) {
            current = current->getNext();
        }
        newNode->setNext(current->getNext());
        current->setNext(newNode);
    }
    ++count;
}

Technician* BusyList::removeByTicketID(int rid) {
    PriNode<Technician*>* previous = nullptr;
    PriNode<Technician*>* current = head;

    while (current != nullptr) {
        Technician* tech = current->getData();
        Ticket* ticket = (tech == nullptr) ? nullptr : tech->getAssignedTicket();

        if (ticket != nullptr && ticket->getRID() == rid) {
            if (previous == nullptr)
                head = current->getNext();
            else
                previous->setNext(current->getNext());

            delete current;
            --count;
            return tech;
        }
        previous = current;
        current = current->getNext();
    }
    return nullptr;
}
