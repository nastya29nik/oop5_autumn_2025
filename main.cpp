#include <iostream>
#include <string>

#include "memory_resource.hpp"
#include "queue.hpp"

struct S {
    std::string str;
    int num;
};

std::ostream& operator<<(std::ostream& os, const S& s) {
    os << s.str << ", " << s.num;
    return os;
}

int main() {
    mem_res::MemoryResource res1;
    queue::Queue<int> q1(&res1);
    q1.Push(1);
    q1.Push(5);
    q1.Push(10);
    std::cout << "Simple push" << std::endl;
    for (auto it = q1.Begin(); it != q1.End(); ++it) {
        std::cout << "  - " << *it << std::endl;
    }
    q1.Pop();
    std::cout << "Simple pop" << std::endl;
    for (auto it = q1.Begin(); it != q1.End(); ++it) {
        std::cout << "  - " << *it << std::endl;
    }
    std::cout << "Front " << q1.Front() << std::endl;
    std::cout << "Back " << q1.Back() << std::endl;

    mem_res::MemoryResource res2;
    queue::Queue<S> q2(&res2);
    q2.Push({"one", 1});
    q2.Push({"two", 2});
    q2.Push({"three", 3});
    std::cout << "Complex push" << std::endl;
    for (auto it = q2.Begin(); it != q2.End(); ++it) {
        std::cout << "  - " << *it << std::endl;
    }
    q2.Pop();
    std::cout << "Complex pop" << std::endl;
    for (auto it = q2.Begin(); it != q2.End(); ++it) {
        std::cout << "  - " << *it << std::endl;
    }
    std::cout << "Front " << q2.Front() << std::endl;
    std::cout << "Back " << q2.Back() << std::endl;
}