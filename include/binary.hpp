#ifndef BINARY_HPP
#define BINARY_HPP

#include <cstddef>
#include <string>

class Binary {
private:
    size_t arraySize = 32;
    unsigned char * array;

    Binary(const unsigned char * dynamicArray);
public:
    // конструкторы 
    Binary();
    // младший бит=старший индекс
    Binary(const size_t &n, unsigned char t);
    // младщий бит=старший индекс
    Binary(const std::initializer_list <unsigned char> &t);
    
    // младший бит=старший индекс
    Binary(const std::string &t);

    // копирование 
    Binary(const Binary &other);
    // перемещающий конструктор
    Binary(Binary && other) noexcept;

    // десктруктор 
    virtual ~Binary() noexcept;

    // геттеры
    unsigned char* getArray() const;
    size_t getArraySize() const;

    // вывод
    std::ostream& print(std::ostream& outputStream) const;

    // основные методы: сумма, разность 
    Binary amount(const Binary &other) const;
    Binary subtraction(const Binary &other) const;

    // сравнение: больше, меньше, равно
    bool more(const Binary &other) const;
    bool less(const Binary &other) const;
    bool equal(const Binary &other) const;
};

#endif 