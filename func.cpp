#include "func.hpp"
#include <cassert>

namespace sll {
    //inner structure node
    struct SinglyLinkedList::Node {
        int data;
        Node* next;
        Node(int d) : data(d), next(nullptr) {}
    };

    //implementation structure
    struct SinglyLinkedList::Impl {
        Node* head;
        size_t length;
        Impl() : head(nullptr), length(0) {}
    };

    //constructor
    SinglyLinkedList::SinglyLinkedList() : pImpl(new Impl()) {}

    //constructor with initializer list
    SinglyLinkedList::SinglyLinkedList(std::initializer_list<int> values) : pImpl(new Impl()) {
        for (int v : values) add(v);
    }

    //copying constructor
    SinglyLinkedList::SinglyLinkedList(const SinglyLinkedList& other) : pImpl(new Impl()) {
        Node* cur = other.pImpl->head;
        while (cur) {
            add(cur->data);
            cur = cur->next;
        }
    }

    //assignment operator
    SinglyLinkedList& SinglyLinkedList::operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            clear();
            Node* cur = other.pImpl->head;
            while (cur) {
                add(cur->data);
                cur = cur->next;
            }
        }
        return *this;
    }

    //destructor
    SinglyLinkedList::~SinglyLinkedList() {
        clear();
        delete pImpl;
    }

    //CRUD funcs
    void SinglyLinkedList::add(int value) {
        Node* n = new Node(value);
        if (!pImpl->head) {
        pImpl->head = n;
        } else {
        Node* cur = pImpl->head;
        while (cur->next) cur = cur->next;
        cur->next = n;
        }
        pImpl->length++;
    }

    void SinglyLinkedList::remove(int value) {
        if (!pImpl->head) throw ListException("REMOVE FROM EMPTY LIST");
        Node* cur = pImpl->head;
        Node* prev = nullptr;
        while (cur && cur->data != value) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) throw ListException("VALUE NOT FOUND");
        if (!prev) {
            pImpl->head = cur->next;
        } else {
            prev->next = cur->next;
        }
        delete cur;
        pImpl->length--;
    }

    void SinglyLinkedList::update(size_t index, int value) {
        if (index >= pImpl->length) throw std::out_of_range("INDEX OUT OF RANGE");
        Node* cur = pImpl->head;
        for (size_t i = 0; i < index; i++) cur = cur->next;
        cur->data = value;
    }

    int SinglyLinkedList::get(size_t index) const {
        if (index >= pImpl->length) throw std::out_of_range("INDEX OUT OF RANGE");
        Node* cur = pImpl->head;
        for (size_t i = 0; i < index; i++) cur = cur->next;
        return cur->data;
    }

    void SinglyLinkedList::clear() {
        Node* cur = pImpl->head;
        while (cur) {
            Node* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
        pImpl->head = nullptr;
        pImpl->length = 0;
    }

    size_t SinglyLinkedList::size() const { return pImpl->length; }

    //operators
    bool SinglyLinkedList::operator==(const SinglyLinkedList& other) const {
        if (pImpl->length != other.pImpl->length) return false;
        Node* c1 = pImpl->head;
        Node* c2 = other.pImpl->head;
        while (c1 && c2) {
            if (c1->data != c2->data) return false;
            c1 = c1->next;
            c2 = c2->next;
        }
        return true;
    }

    bool SinglyLinkedList::operator!=(const SinglyLinkedList& other) const {
        return !(*this == other);
    }

    SinglyLinkedList& SinglyLinkedList::operator+=(int value) {
        add(value);
        return *this;
    }

    SinglyLinkedList& SinglyLinkedList::operator-=(int value) {
        remove(value);
        return *this;
    }

    int SinglyLinkedList::operator[](size_t index) const {
        return get(index);
    }

    void SinglyLinkedList::operator!() {
        clear();
    }

    void SinglyLinkedList::print(std::ostream& os) const {
        Node* cur = pImpl->head;
        os << "[";
        while (cur) {
            os << cur->data;
            if (cur->next) os << ", ";
            cur = cur->next;
        }
        os << "]\n";
    }
}