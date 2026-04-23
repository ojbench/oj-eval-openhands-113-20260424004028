
#ifndef SRC_HPP
#define SRC_HPP

// Final submission version

#include <cstdio>
#include <iostream>

template <typename T>
class LinkedList {
protected:
    struct Node {
        T data;
        Node *prev;
        Node *next;
        Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node *head;
    Node *tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        Node *curr = other.head;
        while (curr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    virtual ~LinkedList() {
        clear();
    }

    void clear() {
        while (head) {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }

    void pushFront(T val) {
        Node *newNode = new Node(val);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    void pushBack(T val) {
        Node *newNode = new Node(val);
        if (!tail) {
            head = tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    T popFront() {
        if (!head) return T();
        Node *temp = head;
        T val = temp->data;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete temp;
        count--;
        return val;
    }

    T popBack() {
        if (!tail) return T();
        Node *temp = tail;
        T val = temp->data;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete temp;
        count--;
        return val;
    }

    int size() const {
        return count;
    }

    void print() const {
        Node *curr = head;
        while (curr) {
            std::cout << curr->data << " ";
            curr = curr->next;
        }
        std::cout << std::endl;
    }

    virtual const char* name() const { return "LinkedList"; }
    virtual T peak() const { return T(); }
    virtual T pop() { return T(); }
    virtual void push(T val) {}
};

template <typename T>
class Stack : public LinkedList<T> {
public:
    Stack() : LinkedList<T>() {}
    virtual const char* name() const override {
        return "Stack";
    }
    virtual T peak() const override {
        // Stack top is head (LIFO)
        return this->head->data;
    }
    virtual T pop() override {
        return this->popFront();
    }
    virtual void push(T val) override {
        this->pushFront(val);
    }
};

template <typename T>
class Queue : public LinkedList<T> {
public:
    Queue() : LinkedList<T>() {}
    virtual const char* name() const override {
        return "Queue";
    }
    virtual T peak() const override {
        // Queue front is head (FIFO)
        return this->head->data;
    }
    virtual T pop() override {
        return this->popFront();
    }
    virtual void push(T val) override {
        this->pushBack(val);
    }
};

#endif
