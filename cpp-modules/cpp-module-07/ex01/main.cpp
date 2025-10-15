#include "iter.hpp"
#include <iostream>
#include <string>
int main(int, char **)
{
    const int arraySize = 3;
    const std::string stringArray[arraySize] = {"hello", "42seoul", "world"};
    float floatArray[arraySize] = {1.0f, 2.0f, 3.0f};

    iter<float>(floatArray, arraySize, printElement);
    std::cout << std::endl;
    iter<float>(floatArray, arraySize, plusOne);
    iter<float>(floatArray, arraySize, printElement);
    std::cout << std::endl;

    iter<std::string>(stringArray, arraySize, printElement);
    return 0;
}