#include <gtest/gtest.h>
#include "../include/HexNumber.hpp"

TEST(HexNumberTest, DefaultConstructor) {
    HexNumber num;
    EXPECT_EQ(num.toString(), "0");
    EXPECT_EQ(num.getLength(), 1);
}

TEST(HexNumberTest, StringConstructor) {
    HexNumber num("A1F");
    EXPECT_EQ(num.toString(), "A1F");
    
    HexNumber num2("0");
    EXPECT_EQ(num2.toString(), "0");
    
    HexNumber num3("123456789ABCDEF");
    EXPECT_EQ(num3.toString(), "123456789ABCDEF");
    
    HexNumber num4("aBc"); // тест на регистр
    EXPECT_EQ(num4.toString(), "ABC");
    
    EXPECT_THROW(HexNumber("G"), std::invalid_argument);
    EXPECT_THROW(HexNumber("12G34"), std::invalid_argument);
    EXPECT_THROW(HexNumber(""), std::invalid_argument);
}

TEST(HexNumberTest, InitializerListConstructor) {
    HexNumber num({10, 1, 15});
    EXPECT_EQ(num.toString(), "A1F");
    
    HexNumber num2({0, 0, 1});
    EXPECT_EQ(num2.toString(), "1");
    
    HexNumber num3({0, 0, 0});
    EXPECT_EQ(num3.toString(), "0");
    
    HexNumber num4({15, 15, 15});
    EXPECT_EQ(num4.toString(), "FFF");
    
    HexNumber num5({1});
    EXPECT_EQ(num5.toString(), "1");
    
    EXPECT_THROW(HexNumber({16}), std::invalid_argument);
    EXPECT_THROW(HexNumber({10, 20, 5}), std::invalid_argument);
}

TEST(HexNumberTest, SizeConstructor) {
    HexNumber num(3, 10);
    EXPECT_EQ(num.toString(), "AAA");
    
    HexNumber num2(2, 0);
    EXPECT_EQ(num2.toString(), "0");
    
    HexNumber num3(5, 15);
    EXPECT_EQ(num3.toString(), "FFFFF");
    
    HexNumber num4(1, 5);
    EXPECT_EQ(num4.toString(), "5");
    
    EXPECT_THROW(HexNumber(0, 5), std::invalid_argument);
    EXPECT_THROW(HexNumber(2, 16), std::invalid_argument);
    EXPECT_THROW(HexNumber(10, 20), std::invalid_argument);
}

TEST(HexNumberTest, CopyConstructor) {
    HexNumber num1("ABC");
    HexNumber num2(num1);
    EXPECT_EQ(num2.toString(), "ABC");
    EXPECT_TRUE(num1.equals(num2));
    
    // Проверяем, что это глубокое копирование
    HexNumber num3 = num1.add(HexNumber("1"));
    EXPECT_EQ(num1.toString(), "ABC"); // оригинал не изменился
    EXPECT_EQ(num3.toString(), "ABD");
}

TEST(HexNumberTest, MoveConstructor) {
    HexNumber num1("123");
    HexNumber num2(std::move(num1));
    EXPECT_EQ(num2.toString(), "123");
    EXPECT_EQ(num1.toString(), "0"); // перемещенный объект в валидном состоянии
}

TEST(HexNumberTest, AssignmentOperators) {
    HexNumber num1("ABC");
    HexNumber num2;
    num2 = num1; // копирующее присваивание
    EXPECT_EQ(num2.toString(), "ABC");
    
    HexNumber num3("123");
    HexNumber num4;
    num4 = std::move(num3); // перемещающее присваивание
    EXPECT_EQ(num4.toString(), "123");
    EXPECT_EQ(num3.toString(), "0");
    
    // Самоприсваивание
    num2 = num2;
    EXPECT_EQ(num2.toString(), "ABC");
}

TEST(HexNumberTest, AdditionBasic) {
    HexNumber num1("A");
    HexNumber num2("5");
    HexNumber result = num1.add(num2);
    EXPECT_EQ(result.toString(), "F");
    
    HexNumber num3("FFF");
    HexNumber num4("1");
    HexNumber result2 = num3.add(num4);
    EXPECT_EQ(result2.toString(), "1000");
    
    HexNumber num5("0");
    HexNumber result3 = num1.add(num5);
    EXPECT_EQ(result3.toString(), "A");
    
    // Сложение с нулем
    HexNumber result4 = num5.add(num5);
    EXPECT_EQ(result4.toString(), "0");
}

TEST(HexNumberTest, AdditionAdvanced) {
    HexNumber num1("123");
    HexNumber num2("456");
    HexNumber result = num1.add(num2);
    EXPECT_EQ(result.toString(), "579");
    
    HexNumber num3("ABC");
    HexNumber num4("DEF");
    HexNumber result2 = num3.add(num4);
    EXPECT_EQ(result2.toString(), "18AB"); // ABC + DEF = 18AB
    
    HexNumber num5("FFFFFFFF");
    HexNumber num6("1");
    HexNumber result3 = num5.add(num6);
    EXPECT_EQ(result3.toString(), "100000000");
    
    // Большие числа
    HexNumber num7("1000000000000");
    HexNumber num8("1");
    HexNumber result4 = num7.add(num8);
    EXPECT_EQ(result4.toString(), "1000000000001");
}

TEST(HexNumberTest, SubtractionBasic) {
    HexNumber num1("F");
    HexNumber num2("A");
    HexNumber result = num1.subtract(num2);
    EXPECT_EQ(result.toString(), "5");
    
    HexNumber num3("100");
    HexNumber num4("1");
    HexNumber result2 = num3.subtract(num4);
    EXPECT_EQ(result2.toString(), "FF");
    
    HexNumber num5("ABC");
    HexNumber result3 = num5.subtract(num5);
    EXPECT_EQ(result3.toString(), "0");
    
    // Вычитание нуля
    HexNumber num6("123");
    HexNumber zero("0");
    HexNumber result4 = num6.subtract(zero);
    EXPECT_EQ(result4.toString(), "123");
}

TEST(HexNumberTest, SubtractionAdvanced) {
    HexNumber num1("579");
    HexNumber num2("456");
    HexNumber result = num1.subtract(num2);
    EXPECT_EQ(result.toString(), "123");
    
    HexNumber num3("18AB");
    HexNumber num4("DEF");
    HexNumber result2 = num3.subtract(num4);
    EXPECT_EQ(result2.toString(), "ABC");
    
    HexNumber num5("1000");
    HexNumber num6("1");
    HexNumber result3 = num5.subtract(num6);
    EXPECT_EQ(result3.toString(), "FFF");
    
    // Граничные случаи
    HexNumber num7("1");
    HexNumber num8("1");
    HexNumber result4 = num7.subtract(num8);
    EXPECT_EQ(result4.toString(), "0");
}

TEST(HexNumberTest, SubtractionExceptions) {
    HexNumber small("5");
    HexNumber large("A");
    
    EXPECT_THROW(small.subtract(large), std::invalid_argument);
    EXPECT_THROW(HexNumber("0").subtract(HexNumber("1")), std::invalid_argument);
    EXPECT_THROW(HexNumber("100").subtract(HexNumber("101")), std::invalid_argument);
}

TEST(HexNumberTest, ComparisonOperators) {
    HexNumber num1("A");
    HexNumber num2("5");
    HexNumber num3("A");
    HexNumber num4("B");
    HexNumber num5("100");
    HexNumber num6("FF");
    
    // Равенство
    EXPECT_TRUE(num1.equals(num3));
    EXPECT_FALSE(num1.equals(num2));
    EXPECT_FALSE(num1.equals(num4));
    
    // Меньше
    EXPECT_TRUE(num2.lessThan(num1));
    EXPECT_TRUE(num1.lessThan(num4));
    EXPECT_TRUE(num6.lessThan(num5));
    EXPECT_FALSE(num1.lessThan(num3));
    EXPECT_FALSE(num1.lessThan(num2));
    
    // Больше
    EXPECT_TRUE(num1.greaterThan(num2));
    EXPECT_TRUE(num4.greaterThan(num1));
    EXPECT_TRUE(num5.greaterThan(num6));
    EXPECT_FALSE(num1.greaterThan(num3));
    EXPECT_FALSE(num2.greaterThan(num1));
}

TEST(HexNumberTest, ComparisonEdgeCases) {
    HexNumber zero1("0");
    HexNumber zero2(1, 0);
    HexNumber one("1");
    HexNumber small("1");
    HexNumber large("100");
    
    EXPECT_TRUE(zero1.equals(zero2));
    EXPECT_TRUE(zero1.lessThan(one));
    EXPECT_FALSE(one.lessThan(zero1));
    EXPECT_TRUE(one.greaterThan(zero1));
    
    // Числа разной длины
    EXPECT_TRUE(small.lessThan(large));
    EXPECT_TRUE(large.greaterThan(small));
    
    // Одинаковые числа
    EXPECT_FALSE(one.lessThan(one));
    EXPECT_FALSE(one.greaterThan(one));
    EXPECT_TRUE(one.equals(one));
}

TEST(HexNumberTest, ToStringAndLength) {
    HexNumber num1("12345");
    EXPECT_EQ(num1.toString(), "12345");
    EXPECT_EQ(num1.getLength(), 5);
    
    HexNumber num2("0");
    EXPECT_EQ(num2.toString(), "0");
    EXPECT_EQ(num2.getLength(), 1);
    
    HexNumber num3("FFFFFFFF");
    EXPECT_EQ(num3.toString(), "FFFFFFFF");
    EXPECT_EQ(num3.getLength(), 8);
    
    HexNumber num4({0, 0, 1, 2, 3});
    EXPECT_EQ(num4.toString(), "123");
    EXPECT_EQ(num4.getLength(), 3); // ведущие нули удаляются
}

TEST(HexNumberTest, Immutability) {
    HexNumber original("ABC");
    HexNumber copy = original;
    
    // Проверяем, что операции не меняют оригинал
    HexNumber sum = original.add(HexNumber("1"));
    EXPECT_EQ(original.toString(), "ABC");
    EXPECT_EQ(sum.toString(), "ABD");
    
    HexNumber diff = original.subtract(HexNumber("1"));
    EXPECT_EQ(original.toString(), "ABC");
    EXPECT_EQ(diff.toString(), "ABB");
    
    // Проверяем, что копия не связана с оригиналом
    EXPECT_EQ(copy.toString(), "ABC");
}

TEST(HexNumberTest, LargeNumbers) {
    // Тестирование с очень большими числами
    std::string largeHex;
    for (int i = 0; i < 100; i++) {
        largeHex += "F";
    }
    
    HexNumber large(largeHex);
    EXPECT_EQ(large.toString(), largeHex);
    EXPECT_EQ(large.getLength(), 100);
    
    // Сложение больших чисел
    HexNumber one("1");
    HexNumber result = large.add(one);
    
    std::string expected = "1";
    for (int i = 0; i < 100; i++) {
        expected += "0";
    }
    EXPECT_EQ(result.toString(), expected);
}

TEST(HexNumberTest, ComplexOperations) {
    // Комбинированные операции
    HexNumber a("10");
    HexNumber b("5");
    HexNumber c("3");
    
    // (a + b) - c
    HexNumber temp = a.add(b);
    HexNumber result1 = temp.subtract(c);
    EXPECT_EQ(result1.toString(), "12"); // 15 - 3 = 18 (hex 12)
    
    // a + (b - c)
    HexNumber temp2 = b.subtract(c);
    HexNumber result2 = a.add(temp2);
    EXPECT_EQ(result2.toString(), "12"); // 10 + 2 = 18 (hex 12)
    
    // Проверка коммутативности сложения
    HexNumber sum1 = a.add(b);
    HexNumber sum2 = b.add(a);
    EXPECT_TRUE(sum1.equals(sum2));
}

TEST(HexNumberTest, GetDigits) {
    HexNumber num("A1F");
    const auto& digits = num.getDigits();
    
    EXPECT_EQ(digits.size(), 3);
    EXPECT_EQ(digits[0], 10); // A
    EXPECT_EQ(digits[1], 1);  // 1
    EXPECT_EQ(digits[2], 15); // F
    
    // Проверяем, что нельзя изменить digits через getDigits
    // (компилятор выдаст ошибку если попытаться изменить)
}

TEST(HexNumberTest, LeadingZerosRemoval) {
    // Тестирование автоматического удаления ведущих нулей
    HexNumber num1({0, 0, 1, 2, 3});
    EXPECT_EQ(num1.toString(), "123");
    EXPECT_EQ(num1.getLength(), 3);
    
    HexNumber num2({0, 0, 0});
    EXPECT_EQ(num2.toString(), "0");
    EXPECT_EQ(num2.getLength(), 1);
    
    HexNumber num3({0, 1, 0});
    EXPECT_EQ(num3.toString(), "10");
    EXPECT_EQ(num3.getLength(), 2);
    
    HexNumber num4("000123");
    EXPECT_EQ(num4.toString(), "123");
    EXPECT_EQ(num4.getLength(), 3);
}

TEST(HexNumberTest, BoundaryValues) {
    // Граничные значения цифр
    HexNumber minDigit("0");
    HexNumber maxDigit("F");
    
    EXPECT_EQ(minDigit.toString(), "0");
    EXPECT_EQ(maxDigit.toString(), "F");
    
    // Сложение граничных значений
    HexNumber sum = minDigit.add(maxDigit);
    EXPECT_EQ(sum.toString(), "F");
    
    // Вычитание граничных значений
    HexNumber diff = maxDigit.subtract(minDigit);
    EXPECT_EQ(diff.toString(), "F");
}

TEST(HexNumberTest, HexadecimalCaseInsensitive) {
    // Тест на регистронезависимость при создании из строки
    HexNumber upper("ABCDEF");
    HexNumber lower("abcdef");
    HexNumber mixed("aBcDeF");
    
    EXPECT_EQ(upper.toString(), "ABCDEF");
    EXPECT_EQ(lower.toString(), "ABCDEF");
    EXPECT_EQ(mixed.toString(), "ABCDEF");
    
    EXPECT_TRUE(upper.equals(lower));
    EXPECT_TRUE(lower.equals(mixed));
}