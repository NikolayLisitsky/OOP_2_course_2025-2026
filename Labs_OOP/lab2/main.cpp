#include <iostream>
#include "include/HexNumber.hpp"

void demonstrateOperations() {
    std::cout << "=== Демонстрация работы с HexNumber ===" << std::endl;
    HexNumber num1("A1F");
    HexNumber num2({10, 1, 15});
    HexNumber num3(3, 5);
    
    std::cout << "num1 (из строки): " << num1.toString() << std::endl;
    std::cout << "num2 (из списка): " << num2.toString() << std::endl;
    std::cout << "num3 (из размера): " << num3.toString() << std::endl;

    HexNumber sum = num1.add(num3);
    HexNumber diff = num1.subtract(num3);

    std::cout << "\nАрифметические операции:" << std::endl;
    std::cout << num1.toString() << " + " << num3.toString() << " = " << sum.toString() << std::endl;
    std::cout << num1.toString() << " - " << num3.toString() << " = " << diff.toString() << std::endl;
    std::cout << "\nОперации сравнения:" << std::endl;
    std::cout << num1.toString() << " == " << num2.toString() << ": " 
            << (num1.equals(num2) ? "true" : "false") << std::endl;
    std::cout << num1.toString() << " < " << num3.toString() << ": " 
            << (num1.lessThan(num3) ? "true" : "false") << std::endl;
    std::cout << num1.toString() << " > " << num3.toString() << ": " 
            << (num1.greaterThan(num3) ? "true" : "false") << std::endl;
    std::cout << "\nДополнительные примеры:" << std::endl;

    HexNumber a("FF");
    HexNumber b("1");
    HexNumber c = a.add(b);
    std::cout << "FF + 1 = " << c.toString() << std::endl;
    HexNumber x("100");
    HexNumber y("A");
    HexNumber z = x.subtract(y);
    std::cout << "100 - A = " << z.toString() << std::endl;
}

int main() {
    try {
        demonstrateOperations();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}