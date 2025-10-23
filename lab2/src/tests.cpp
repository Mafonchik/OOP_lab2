#include <gtest/gtest.h>
#include "../include/Hex.hpp"
#include <string>

// Вспомогательная функция для удобного создания Hex из строки
Hex make_hex(const std::string& s) {
    return Hex(s);
}

// Вспомогательная функция: проверка значения через массив цифр
void expect_hex_eq(const Hex& h, const std::vector<unsigned char>& expected_digits) {
    EXPECT_EQ(h.get_size(), expected_digits.size());
    for (size_t i = 0; i < expected_digits.size(); ++i) {
        EXPECT_EQ(h.get_num()[i], expected_digits[i]) << "Несовпадения по индексу" << i;
    }
}

// Тест: конструктор по умолчанию → 0
TEST(HexConstructorTest, DefaultConstructor) {
    Hex h;
    EXPECT_EQ(h.get_size(), 1);
    EXPECT_EQ(h.get_num()[0], 0);
}

// Тест: конструктор из строки — простые значения
TEST(HexConstructorTest, FromString) {
    Hex h1("0");
    expect_hex_eq(h1, {0});

    Hex h2("1");
    expect_hex_eq(h2, {1});

    Hex h3("A");
    expect_hex_eq(h3, {10});

    Hex h4("10"); // 0x10 = 16 → digits[0]=0, digits[1]=1
    expect_hex_eq(h4, {0, 1});

    Hex h5("1A3"); // 0x1A3 → digits: [3, 10, 1]
    expect_hex_eq(h5, {3, 10, 1});
}

// Тест: ведущие нули удаляются
TEST(HexConstructorTest, LeadingZerosRemoved) {
    Hex h1("0000");
    expect_hex_eq(h1, {0});

    Hex h2("0001A");
    expect_hex_eq(h2, {10, 1}); // 0x1A

    Hex h3("0000A0"); // 0xA0 → digits: [0, 10]
    expect_hex_eq(h3, {0, 10});
}

// Тест: конструктор из массива
TEST(HexConstructorTest, FromArray) {
    unsigned char arr[] = {0xE, 0x2}; // 0x2E
    Hex h(2, arr);
    expect_hex_eq(h, {0xE, 0x2});
}

// Тест: некорректные входные данные
TEST(HexConstructorTest, InvalidInputThrows) {
    // Пустая строка
    EXPECT_THROW(Hex(""), std::invalid_argument);

    // Нулевой указатель
    EXPECT_THROW(Hex(0, nullptr), std::invalid_argument);
    EXPECT_THROW(Hex(5, nullptr), std::invalid_argument);

    // Нулевой размер
    unsigned char data[] = {1, 2};
    EXPECT_THROW(Hex(0, data), std::invalid_argument);
}

// Тест: недопустимые символы в строке
TEST(HexConstructorTest, InvalidCharsInString) {
    EXPECT_THROW(Hex("1G"), std::invalid_argument);
    EXPECT_THROW(Hex("XYZ"), std::invalid_argument);
    EXPECT_THROW(Hex("12 3"), std::invalid_argument);
}

// Тест: операции сравнения
TEST(HexComparisonTest, Equal) {
    Hex a("A");
    Hex b("0A");
    Hex c("B");

    EXPECT_TRUE(a.equal(b));
    EXPECT_FALSE(a.equal(c));
}

TEST(HexComparisonTest, GreaterThan) {
    Hex a("10"); // 16
    Hex b("F");  // 15
    Hex c("10");

    EXPECT_TRUE(a.greater_than(b));
    EXPECT_FALSE(b.greater_than(a));
    EXPECT_FALSE(a.greater_than(c));
}

TEST(HexComparisonTest, LessThan) {
    Hex a("5");
    Hex b("10");

    EXPECT_TRUE(a.less_than(b));
    EXPECT_FALSE(b.less_than(a));
    EXPECT_FALSE(a.less_than(a));
}

// Тест: сложение
TEST(HexArithmeticTest, Add) {
    Hex a("1");   // 1
    Hex b("F");   // 15
    Hex sum = a.add(b); // 16 = 0x10 → [0, 1]

    expect_hex_eq(sum, {0, 1});

    // Большое число
    Hex c("FF"); // 255
    Hex d("1");  // 1
    Hex sum2 = c.add(d); // 256 = 0x100 → [0, 0, 1]
    expect_hex_eq(sum2, {0, 0, 1});
}

// Тест: вычитание
TEST(HexArithmeticTest, Subtract) {
    Hex a("10"); // 16
    Hex b("1");  // 1
    Hex diff = a.subtract(b); // 15 = 0xF → [15]

    expect_hex_eq(diff, {15});

    // Вычитание до нуля
    Hex c("5");
    Hex d("5");
    Hex zero = c.subtract(d);
    expect_hex_eq(zero, {0});

    // Попытка вычесть большее → исключение
    EXPECT_THROW(a.subtract(make_hex("20")), std::invalid_argument);
}

// Тест: операции с присваиванием (должны возвращать новый объект, не менять текущий)
TEST(HexArithmeticTest, AddAssignDoesNotModifyOriginal) {
    Hex a("5");
    Hex b("3");
    Hex result = a.add_assign(b);

    // a не изменился
    expect_hex_eq(a, {5});
    // result = 8
    expect_hex_eq(result, {8});
}

// Тест: копирование
TEST(HexCopyTest, CopyConstructor) {
    Hex a("1A3");
    Hex b(a);

    EXPECT_TRUE(a.equal(b));
    // Изменение одного не влияет на другой (проверка глубокого копирования)
    // (в нашем случае объекты иммутабельны, но важно, что память разная)
    EXPECT_NE(a.get_num(), b.get_num()); // разные адреса
}

// Тест: оператор присваивания
TEST(HexAssignmentTest, AssignmentOperator) {
    Hex a("FF");
    Hex b("1");

    b = a;

    EXPECT_TRUE(a.equal(b));
    EXPECT_NE(a.get_num(), b.get_num());
}
