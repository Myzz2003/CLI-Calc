#include "charVec.hpp"

// Char to number (double/int) conversion
double charvecToDouble(std::vector<char>& vec) {
    char str[20] = "";
    for (size_t i = 0; i < vec.size(); ++i) {
        str[i] = vec[i];
    }
    return atof(str);
}

template<typename T>
void vectorio(std::vector<T>& vec) {
    for (auto ch : vec) {
        if (ch == '&') {
            continue;
        }
        std::cout << ch << ' ';
    }
    std::cout << "\r\n";
}