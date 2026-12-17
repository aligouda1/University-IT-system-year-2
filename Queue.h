// Queue.h
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include "Node.h"
using namespace std;

template <typename T>
class Queue {
protected:
    Node<T>* front;
    Node<T>* back;
    int count;

public:
    // initialize empty queue
    Queue() {
        front = nullptr;
        back = nullptr;
        count = 0;
    }

    virtual ~Queue() {
        clear();
    }

    // first node, for read-only traversal (nullptr when empty)
    Node<T>* getFrontNode() const {
        return front;
    }

    // check if queue is empty
    bool isEmpty()const  {
        return front == nullptr;
    }

    // return number of items
    int getCount()const  {
        return count;
    }

    // add item to the back
    void enqueue(const T& value) {
        Node<T>* newNode = new Node<T>(value);

        if (isEmpty()) {
            front = newNode;
            back = newNode;
        }
        else {
            back->setNext(newNode);
            back = newNode;
        }
        count++;
    }

    // remove item from the front
    bool dequeue(T& value) {
        if (isEmpty())
            return false;

        Node<T>* temp = front;
        value = front->getItem();
        front = front->getNext();

        if (front == nullptr)
            back = nullptr;

        delete temp;
        count--;
        return true;
    }

    // get front item without removing it
    bool peek(T& value) const {
        if (isEmpty())
            return false;

        value = front->getItem();
        return true;
    }

    // print all items in the queue
    void print() const {
        Node<T>* cur = front;
        while (cur != nullptr) {
            cout << cur->getItem() << " ";
            cur = cur->getNext();
        }
    }

    // remove all nodes from the queue
    void clear() {
        T dummy;
        while (dequeue(dummy));
    }
};

#endif
