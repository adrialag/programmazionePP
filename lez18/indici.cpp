#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<int> v = {28, 30, 24};
    try {
        std::cout << v.at(2) << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "Errore: " << e.what() << "\n";
    }
    std::cout << v[5] << "\n";
    return 0;
}