#include "Identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>

int main() {
    A a;
    B b;
    C c;

    std::cout << "Pointer tests (expected: A, B, C):" << std::endl;
    identify(&a);
    identify(&b);
    identify(&c);

    std::cout << "Reference tests (expected: A, B, C):" << std::endl;
    identify(a);
    identify(b);
    identify(c);

    std::cout << "Generated object (both results should match):" << std::endl;
    Base* generated = generate();
    if (generated) {
        identify(generated);
        identify(*generated);
        delete generated;
    } else {
        std::cout << "generate() is not implemented yet." << std::endl;
    }

    return 0;
}
