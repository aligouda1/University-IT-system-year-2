#include "NRQueue.h"

Ticket* NRQueue::removeByID(int rid) {
    Node<Ticket*>* previous = nullptr;
    Node<Ticket*>* current = front;

    while (current != nullptr) {
        Ticket* ticket = current->getItem();
        if (ticket != nullptr && ticket->getRID() == rid) {
            if (previous == nullptr)
                front = current->getNext();
            else
                previous->setNext(current->getNext());

            if (current == back)
                back = previous;

            delete current;
            --count;
            return ticket;
        }
        previous = current;
        current = current->getNext();
    }
    return nullptr;
}

Ticket* NRQueue::getWaitingTicket() const {
    return (front == nullptr) ? nullptr : front->getItem();
}
