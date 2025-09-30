#include "../include/binary.hpp"
#include <iostream>


// конструкторы 
Binary::Binary() {
    this->array = new unsigned char[this->arraySize];
    for (int i = 0; i < this->arraySize; ++i) {
        this->array[i] = '0';
    }
}


Binary::Binary(const size_t &n, unsigned char t) {
    if (n > 32) {
        throw std::logic_error("Слишком большая строка. Размер строки должен быть <32");
    }

    this->array = new unsigned char[this->arraySize];
    if (n == 0) {
        // если размер равен нулю, то и вся строка представляет собой нулевую строку
        t = '0';
    }

    if (t != '0' && t != '1') {
        throw std::logic_error("В объекте Binary могут храниться только '0' или '1'");
    }    
    for (size_t i = 0; i < n; ++i) {
        array[i] = t;
    }

    for (size_t i = n; i < this->arraySize; ++i) {
        // заполняем ведущими нулями
        array[i] = '0';
    }
}


Binary::Binary(const std::initializer_list <unsigned char> &t) {
    this->array = new unsigned char[this->arraySize];
    if (t.size() > 32) {
        throw std::logic_error("Слишком большая строка. Размер строки должен быть <32");
    }

    if (t.size() == 0) {
        for (int i = 0; i < this->arraySize; ++i) { 
            // заполняем нулями
            this->array[i] = '0';
        }
        return ;
    }
    

    size_t i = t.size() - 1;
    for (const unsigned char &element : t) {
        if (element != '0' && element != '1') {
            this->arraySize = 0;
            delete[] this->array;
            this->array = nullptr;
            
            throw std::logic_error("В объекте Binary могут храниться только '0' или '1'");
        }
        array[i--] = element;
    }

    for (i = t.size(); i < this->arraySize; ++i) {
        // заполняем ведущими нулями
        this->array[i] = '0';
    }
}


Binary::Binary(const unsigned char*dynamicArray) {
    // приватный метод для быстрого создания класса на основе динамического массива
    // гарантируется, что уже используется система младший индекс = младший бит
    // также гарантируется, что размер 32
    this->array = new unsigned char[this->arraySize];
    for (size_t i = 0; i < this->arraySize; ++i) {
        array[i] = dynamicArray[i];
    }    
}


Binary::Binary(const std::string &t) {
    size_t n = t.size();
    if (n > 32) {
        throw std::logic_error("Слишком большая строка. Размер строки должен быть <32");
    }

    this->array = new unsigned char[this->arraySize];
    if (n == 0) {
        // размер равен нулю, значит заполняем всю строку ведущими нулями
        for (size_t i = 0; i < this->arraySize; ++i) {
            this->array[i] = '0';
        }
    }

    else {
        for (size_t i = 0; i < n; ++i) {
            if (t[i] != '0' && t[i] != '1') {
                this->arraySize = 0;
                delete[] this->array;

                throw std::logic_error("В объекте Binary могут храниться только '0' или '1'");
            }
            array[n - i - 1] = static_cast<unsigned char>(t[i]);
        }

        for (size_t i = n; i < this->arraySize; ++i) {
            // заполняем ведущими нулями
            this->array[i] = '0';
        }
    }    
}

// копирование
Binary::Binary(const Binary &other) {
    this->array = new unsigned char[this->arraySize];

    unsigned char * other_array = other.getArray();
    for (size_t i = 0; i < this->arraySize; ++i) {
        array[i] = other_array[i];
    }
}

// перемещающий конструктор
Binary::Binary(Binary && other) noexcept {
    this->array = other.array;

    other.array = nullptr;
    other.arraySize = 0;
}

// десктруктор 
Binary::~Binary() noexcept {
    this->arraySize = 0;
    if (this->array != nullptr) {
        delete[] this->array;
        this->array = nullptr;
    }
}

// геттеры
unsigned char* Binary::getArray() const {
    return this->array;
}

size_t Binary::getArraySize() const {
    return this->arraySize;
}

// вывод
std::ostream& Binary::print(std::ostream& outputStream) const {
    for (size_t i = this->arraySize; i > 0; ) {
        const size_t j = --i;
        outputStream << this->array[j];
    }
    outputStream << '\n';
    return outputStream;
}

// сумма
Binary Binary::amount(const Binary &other) const {
    size_t n = getArraySize();
    unsigned char *result_array = new unsigned char[n];
    
    int result = 0;
    int next = 0;
    unsigned char cur = '0';

    const unsigned char* binary_1 = getArray();
    const unsigned char* binary_2 = other.getArray();
    for (size_t i = 0; i < n; ++i) {
        result = (binary_1[i] - '0') + (binary_2[i] - '0') + next;
        cur = (result % 2) + '0';
        next = result / 2;
        result_array[i] = cur;
    }

    if (next == 1) {
        throw std::logic_error("Переполнение. Длина результирующей строки больше 32");
    }
    
    Binary binary_result(result_array);
    delete[] result_array;
    return binary_result;
}

Binary Binary::subtraction(const Binary &other) const {
    size_t n = getArraySize();

    unsigned char *array_1 = getArray();
    unsigned char *array_2 = other.getArray();

    unsigned char *array_result = new unsigned char[n];
    // копируем в новый массив
    for (int i = 0; i < n; ++i) {
        array_result[i] = array_1[i];
    }

    int j;
    int result = 0;

    for (size_t i = 0; i < n; ++i) {
        result = array_result[i] - array_2[i];
        if (result >= 0) {
            array_result[i] = result + '0';
            continue;
        } 

        array_result[i] = '1';
        // занимаем со старших битов
        j = i + 1;
        while (j < n) {
            if (array_result[j] == '1') {
                // нашли где можно занять 
                array_result[j] = '0';
                break;
            }
            // значит занимаем со старшего бита, значит тут стало 1
            array_result[j] = '1'; 
            j++;
        }
        if (j == n) {
            throw std::logic_error("Отрицательное число\n");
        }
    }
    Binary binary_result(array_result);
    delete[] array_result;
    return binary_result;
}

bool Binary::more(const Binary &other) const {
    const size_t n = getArraySize();
    const unsigned char* array_1 = getArray();
    const unsigned char* array_2 = other.getArray();

    size_t j;
    for (size_t i = n; i > 0; ) {
        j = --i;
        if (array_1[j] > array_2[j]) {
            return true;
        }
        else if (array_1[j] == array_2[j]) {
            continue;
        }
        else if (array_1[j] < array_2[j]) {
            return false;
        }
    }
    return false;
}

bool Binary::less(const Binary &other) const {
    const size_t n = getArraySize();
    const unsigned char* array_1 = getArray();
    const unsigned char* array_2 = other.getArray();

    size_t j;
    for (size_t i = n; i > 0; ) {
        j = --i;
        if (array_1[j] < array_2[j]) {
            return true;
        }
        else if (array_1[j] == array_2[j]) {
            continue;
        }
        else if (array_1[j] > array_2[j]) {
            return false;
        }
    }
    return false;
}

bool Binary::equal(const Binary &other) const {
    const size_t n = getArraySize();
    const unsigned char* array_1 = getArray();
    const unsigned char* array_2 = other.getArray();
    for (size_t i = 0; i < n; ++i) {
        if (array_1[i] != array_2[i]) {
            return false;
        }
    }

    return true;
}