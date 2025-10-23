#ifndef HEX_HPP
#define HEX_HPP

#include <string>
#include <cstddef>

class Hex {
public:
    // Конструкторы
    Hex();
    Hex(const size_t n, const unsigned char* hex_digits);
    Hex(const std::string& hex_str);
    Hex(const Hex& other); // Конструктор копирования

    // Деструктор
    ~Hex();

    // Арифметические операции
    Hex add(const Hex& other) const;
    Hex subtract(const Hex& other) const;

    // Операции с присваиванием
    Hex add_assign(const Hex& other) const { return add(other); }
    Hex subtract_assign(const Hex& other) const { return subtract(other); }

    // Сравнения
    bool equal(const Hex& other) const;
    bool greater_than(const Hex& other) const;
    bool less_than(const Hex& other) const;

    // Оператор присваивания
    Hex& operator=(const Hex& other);

    // Геттеры
    const unsigned char* get_num() const { return digits; }
    size_t get_size() const { return size; }
    size_t get_capacity() const { return capacity; }

private:
    unsigned char* digits;
    size_t size;
    size_t capacity;

    void remove_leading_zeroes();
    int compare(const Hex& other) const;
    static unsigned char char_to_digit(char c);
};

#endif