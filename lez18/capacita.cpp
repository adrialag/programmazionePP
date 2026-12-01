#include <iostream>
#include <vector>

int main() {
    std::vector<double> v;
    v.reserve(10);
    for (int i = 0; i < 10; i++) {
        std::cout << v.size() << "/"
                  << v.capacity() << " ";
        v.push_back(0.1 * i);
    }
    std::cout << "\n";
    return 0;
}