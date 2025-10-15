
#include "Base.hpp"
#include <cstddef>
#include <iostream>

Base *generate(void);
void identify(Base *p);
void identify(Base &p);

int main(void)
{
    std::cout << "identify(Base *p)" << std::endl;
    Base *somePtr = generate();
    identify(somePtr);
    delete somePtr;

    std::cout << "identify(Base &p)" << std::endl;
    Base &someRef = *generate();
    identify(someRef);
    delete &someRef;

    identify(NULL);

    Base *basePtr = new Base();
    identify(basePtr);
    identify(basePtr);
    delete basePtr;

    return 0;
}