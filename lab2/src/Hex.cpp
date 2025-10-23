#include "/home/mafonchik/OOP_lab2/lab2/include/Hex.hpp"
#include <cstring>
#include <stdexcept>
#include <algorithm>

// Вспомогательная функция: символ → цифра (0–15)
unsigned char Hex::char_to_digit(char c) {
    if (c >= '0' && c <= '9') return static_cast<unsigned char>(c - '0');
    if (c >= 'A' && c <= 'F') return static_cast<unsigned char>(c - 'A' + 10);
    if (c >= 'a' && c <= 'f') return static_cast<unsigned char>(c - 'a' + 10);
    throw std::invalid_argument("Недопустимый символ в шестнадцатеричной строке");
}

// Удаление ведущих нулей (старших разрядов)
void Hex::remove_leading_zeroes() {
    while (size > 1 && digits[size - 1] == 0) {
        --size;
    }
}

int Hex::compare(const Hex& other) const {
    if (size != other.size) {
        return (size > other.size) ? 1 : -1;
    }
    for (size_t i = size - 1; i < size; --i) {
        if (digits[i] != other.digits[i]) {
            return (digits[i] > other.digits[i]) ? 1 : -1;
        }
    }
    return 0;
}

// Конструктор по умолчанию: 0
Hex::Hex() : size(1), capacity(1) {
    digits = new unsigned char[capacity]{0};
}

// Конструктор из массива цифр (0–15)
Hex::Hex(const size_t n, const unsigned char* hex_digits) {
    size = n;
    capacity = n;
    if (n == 0 || hex_digits == nullptr) {
        throw std::invalid_argument("Некорректные входные данные");
    }
    digits = new unsigned char[capacity];
    std::memcpy(digits, hex_digits, size);
    remove_leading_zeroes();
}

// Конструктор из строки
Hex::Hex(const std::string& hex_str) {
    if (hex_str.empty()) {
        throw std::invalid_argument("Пустая строка");
    }

    size_t start = 0;
    while (start < hex_str.size() - 1 && hex_str[start] == '0') {
        ++start;
    }

    size = hex_str.size() - start;
    capacity = size;
    digits = new unsigned char[capacity];

    for (size_t i = 0; i < size; ++i) {
        char c = hex_str[hex_str.size() - 1 - i];
        digits[i] = char_to_digit(c);
    }

    remove_leading_zeroes();
}

// Конструктор копирования
Hex::Hex(const Hex& other) {
    size = other.size;
    capacity = other.capacity;
    digits = new unsigned char[capacity];
    std::memcpy(digits, other.digits, size);
}

// Деструктор
Hex::~Hex() {
    delete[] digits;
}

// Оператор присваивания
Hex& Hex::operator=(const Hex& other) {
    if (this != &other) {
        delete[] digits;
        size = other.size;
        capacity = other.capacity;
        digits = new unsigned char[capacity];
        std::memcpy(digits, other.digits, size);
    }
    return *this;
}

// Сравнения
bool Hex::equal(const Hex& other) const {
    return compare(other) == 0;
}
bool Hex::greater_than(const Hex& other) const {
    return compare(other) > 0;
}
bool Hex::less_than(const Hex& other) const {
    return compare(other) < 0;
}

// Сложение
Hex Hex::add(const Hex& other) const {
    size_t max_size = std::max(size, other.size);
    size_t result_capacity = max_size + 1;
    unsigned char* result_digits = new unsigned char[result_capacity];
    unsigned char carry = 0;
    size_t result_size = 0;

    for (size_t i = 0; i < max_size || carry; ++i) {
        unsigned int sum = carry;
        if (i < size) sum += digits[i];
        if (i < other.size) sum += other.digits[i];

        result_digits[i] = static_cast<unsigned char>(sum % 16);
        carry = static_cast<unsigned char>(sum / 16);
        result_size = i + 1;
    }

    Hex result(result_size, result_digits);
    delete[] result_digits;
    return result;
}

// Вычитание
Hex Hex::subtract(const Hex& other) const {
    if (less_than(other)) {
        throw std::invalid_argument("Результат вычитания отрицателен");
    }

    unsigned char* result_digits = new unsigned char[size];
    unsigned char borrow = 0;

    for (size_t i = 0; i < size; ++i) {
        int diff = digits[i] - borrow;
        if (i < other.size) {
            diff -= other.digits[i];
        }
        if (diff < 0) {
            diff += 16;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result_digits[i] = static_cast<unsigned char>(diff);
    }

    Hex result(size, result_digits);
    delete[] result_digits;
    result.remove_leading_zeroes();
    return result;
}