#include <iostream>
#include "include/binary.hpp"


int main() {
    Binary binary_initializer_list({'0'});
    Binary binary_string("10");
    std::cout << "initializer list: ";
    binary_initializer_list.print(std::cout);
    std::cout << "string: ";
    binary_string.print(std::cout);


    try {
        Binary binary_summa = binary_initializer_list.amount(binary_string);
        std::cout << "их сумма: ";
        binary_summa.print(std::cout);
    }
    catch (std::exception & exceptionObject) {
        std::cout << exceptionObject.what() << '\n';
        return 1;
    }

    try {
        Binary binary_subtraction = binary_initializer_list.subtraction(binary_string);
        std::cout << "их разность: ";
        binary_subtraction.print(std::cout);
    }
    catch (std::exception &exceptionObject) {
        std::cout << exceptionObject.what() << '\n';
        return 1;
    }

    std::cout << "Больше ли initializer_list, чем binary_string: ";
    std::cout << binary_initializer_list.more(binary_string) << '\n';

    std::cout << "Меньше ли initializer_list, чем binary_string: ";
    std::cout << binary_initializer_list.less(binary_string) << '\n';

    std::cout << "Равны ли initializer_list, чем binary_string: ";
    std::cout << binary_initializer_list.equal(binary_string) << '\n';

    return 0;
}