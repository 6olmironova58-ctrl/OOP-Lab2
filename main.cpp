#include <iostream>
#include "include/four.hpp"

int main() {
    Four a({'0'});
    Four b("10");
    
    std::cout << "first: ";
    a.print();
    std::cout << "second: ";
    b.print();

    try {
        Four sum = a.add(b);
        std::cout << "sum: ";
        sum.print();
    }
    catch (std::exception & e) {
        std::cout << e.what() << '\n';
        return 1;
    }

    try {
        Four diff = a.subtract(b);
        std::cout << "diff: ";
        diff.print();
    }
    catch (std::exception &e) {
        std::cout << e.what() << '\n';
        return 1;
    }

    std::cout << "a > b: " << a.greater(b) << '\n';
    std::cout << "a < b: " << a.less(b) << '\n';
    std::cout << "a == b: " << a.equals(b) << '\n';

    return 0;
}