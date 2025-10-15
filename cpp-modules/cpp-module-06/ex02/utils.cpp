#include "A.hpp"
#include "B.hpp"
#include "Base.hpp"
#include "C.hpp"
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>

Base *generate(void)
{
    std::srand(std::time(NULL));
    switch (std::rand() % 3) {
    case 0:
        return (dynamic_cast<Base *>(new A()));
    case 1:
        return (dynamic_cast<Base *>(new B()));
    case 2:
        return (dynamic_cast<Base *>(new C()));
    default:
        assert(false);
        break;
    }
}
// If the cast is successful, dynamic_cast returns a value of type target-type.
// If the cast fails and target-type is a pointer type, it returns a null
// pointer of that type. If the cast fails and target-type is a reference type,
// it throws an exception that matches a handler of type std::bad_cast.
void identify(Base *p)
{
    if (p == NULL) {
        std::cout << "p is a null pointer" << std::endl;
        return;
    }
    std::cout << "actual type of the object pointed by p: ";
    if (dynamic_cast<A *>(p) != NULL) {
        std::cout << "A";
    } else if (dynamic_cast<B *>(p) != NULL) {
        std::cout << "B";
    } else if (dynamic_cast<C *>(p) != NULL) {
        std::cout << "C";
    } else if (dynamic_cast<Base *>(p) != NULL) {
        std::cout << "Base";
    } else {
        std::cout << "unknown";
    }
    std::cout << std::endl;
}

void identify(Base &p)
{
    std::cout << "actual type of the object referred by p: ";
    try {
        (void)dynamic_cast<A &>(p);
        std::cout << "A" << std::endl;
        return;
    } catch (const std::exception &e) {
    }
    try {
        (void)dynamic_cast<B &>(p);
        std::cout << "B" << std::endl;
        return;
    } catch (const std::exception &e) {
    }
    try {
        (void)dynamic_cast<C &>(p);
        std::cout << "C" << std::endl;
        return;
    } catch (const std::exception &e) {
    }
    try {
        (void)dynamic_cast<Base &>(p);
        std::cout << "Base" << std::endl;
        return;
    } catch (const std::exception &e) {
    }
    std::cout << "unknown" << std::endl;
}