#include "func.hpp"
using namespace sll; //stands for singly-linked list


int main() {
    try {
        SinglyLinkedList list = {1, 2, 3};
        list.print();

        list += 4;
        list.print();

        list -= 2;
        list.print();

        list.update(1, 99);
        list.print();

        std::cout << "Element at index 0: " << list[0] << "\n";

        !list; //clears whole list
        list.print();
    }
    catch (const std::exception& e) {
        std::cerr << "EXCEPTION: " << e.what() << "\n";
    }
    catch (...) {
        std::cerr << "UNKNOWN ERROR\n";
    }
}

