#include "Serializer.hpp"
#include <iostream>

int main() {
    Data data = {42, "Biraj"};
    uintptr_t raw = Serializer::serialize(&data);
    Data* restored = Serializer::deserialize(raw);

    std::cout << "Same pointer: " << std::boolalpha << (restored == &data)
              << std::endl;
    return restored == &data ? 0 : 1;
}
