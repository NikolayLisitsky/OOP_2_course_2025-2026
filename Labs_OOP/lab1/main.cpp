#include <iostream>
#include "include/palindrom.hpp"


int main(int argc, char** argv) {
    std::string text;
    std::getline(std::cin, text);
    
    if (palindrom(text)) {
        std::cout << "true\n";
    } else {
        std::cout << "false\n";
    }
    
    return 0;
}
