#include "../include/palindrom.hpp"


bool palindrom(const std::string& str) {
    int lt = 0;
    int rt = str.length() - 1;
    
    while (lt < rt) {
        while (lt < rt && !std::isalnum(str[lt])) {
            lt++;
        }
        while (lt < rt && !std::isalnum(str[rt])) {
            rt--;
        }
        
        if (std::tolower(str[lt]) != std::tolower(str[rt])) {
            return false;
        }
        lt++;
        rt--;
    }
    return true;
}
