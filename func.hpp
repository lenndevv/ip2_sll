// Marijus Baužys
// Programų sistemų 1-as kursas, 4-a grupė
// Į objektus orientuotas programavimas C++
// Singly linked list

#ifndef FUNC_HPP
#define FUNC_HPP
//copy protection

#include <iostream>
#include <stdexcept>
#include <initializer_list>

namespace sll {

    class ListException : public std::exception {
        const char* msg;
    public:
        explicit ListException(const char* m) : msg(m) {}
        const char* what() const noexcept override { return msg; }
    };

    class SinglyLinkedList {
    private:
    //pointer to implementation
        struct Node;
        struct Impl;
        Impl* pImpl;


    public:
        //constr and destr
        SinglyLinkedList();
        SinglyLinkedList(std::initializer_list<int> values);
        SinglyLinkedList(const SinglyLinkedList& other); //deep cloning
        SinglyLinkedList& operator=(const SinglyLinkedList& other);
        ~SinglyLinkedList();

        //CRUD operations
        void add(int value); //append element to end
        void remove(int value); //remove element by value
        void update(size_t index, int value); //modify element by index
        int get(size_t index) const; //get element by index
        void clear(); //clear all list
        size_t size() const; //get size


        //operators
        bool operator==(const SinglyLinkedList& other) const;
        bool operator!=(const SinglyLinkedList& other) const;
        SinglyLinkedList& operator+=(int value); //add +=
        SinglyLinkedList& operator-=(int value); //subtract -=
        int operator[](size_t index) const; //access by index []
        void operator!(); //clears list !
        //additional functions
        void print(std::ostream& os = std::cout) const;
    };
}

#endif //FUNC_HPP