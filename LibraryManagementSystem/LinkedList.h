#include "Node.h"
#include <iostream>
using namespace std;

template <class T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;

public:
    LinkedList() : head(0), tail(0) {}

    void addToTail(T element);
    void display();
    void remove(T element);
};

template<class T>
void LinkedList<T>::addToTail(T element) {
    Node<T>* newNode = new Node<T>(element);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

template<class T>
void LinkedList<T>::display() {
    Node<T>* current = head;
    while (current) {
        std::cout << current->data << std::endl;
        current = current->next;
    }
    std::cout << std::endl;
}

template<class T>
void LinkedList<T>::remove(T element) {
    Node<T>* current = head;
    Node<T>* prev = 0;

    while (current) {
        if (current->data == element) {
            if (prev) {
                prev->next = current->next;
                if (current == tail) {
                    tail = prev;
                }
            } else {
                head = current->next;
                if (!head) {
                    tail = 0;
                }
            }
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
}
