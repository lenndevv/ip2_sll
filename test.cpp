#include "func.hpp"
#include <cassert>
#include <fstream>
using namespace sll;

int main() {
    std::ofstream log("test_otp.txt");
    try {
        SinglyLinkedList list;
        assert(list.size() == 0);

        list.add(10);
        list.add(20);
        assert(list.size() == 2);
        assert(list.get(0) == 10);

        list.update(0, 99);
        assert(list.get(0) == 99);

        list.remove(20);
        assert(list.size() == 1);

        list += 5;
        list -= 5;
        assert(list.size() == 1);

        log << "ALL TESTS PASSED\n";
        std::cout << "ALL TESTS PASSED\n";
    }
    catch (const std::exception& e) {
        log << "EXCEPTION: " << e.what() << "\n";
        std::cerr << "EXCEPTION: " << e.what() << "\n";
    }
}