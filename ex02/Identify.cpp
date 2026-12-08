#include "Identify.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>

Base* generate(void) {
    int randomNum = rand() % 4;
    if (randomNum == 1)
        return (new A);
    else if (randomNum == 2)
        return (new B);
    else if (randomNum == 3)
        return (new C);
    return (NULL);
}

void identify(Base* p) {
    if (dynamic_cast<A*>(p))
        std::cout << "Type A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "Type B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "Type C" << std::endl;
    else
        std::cout << "No type found" << std::endl;
}

void identify(Base& p) {
     if (dynamic_cast<A*>(&p))
        std::cout << "Type A" << std::endl;
    else if (dynamic_cast<B*>(&p))
        std::cout << "Type B" << std::endl;
    else if (dynamic_cast<C*>(&p))
        std::cout << "Type C" << std::endl;
    else
        std::cout << "No type found" << std::endl;
}
