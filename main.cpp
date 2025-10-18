#include <iostream>
#include <string>
#include <Windows.h>

class bad_length : public std::exception {
public:
    const char* what() const noexcept override {
        return "Вы ввели строку запретной длины. Программа завершена.";
    }
};

int function(std::string str, int forbidden_length) {
    int length = str.length(); 

    if (length == forbidden_length) { 
        throw bad_length(); 
    }

    return length;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    int forbidden_length{};
    std::cout << "Введите запретную длину: ";
    std::cin >> forbidden_length;

    while (true) {
        std::string user_string{};
        std::cout << "Введите слово: ";
        std::cin >> user_string;

        try {
            int length = function(user_string, forbidden_length);
            std::cout << "Длина строки \"" << user_string << "\" равна " << length << std::endl;
        }
        catch (const bad_length& e) {
            std::cout << e.what() << std::endl;
            break;
        }
    }

    return 0;
}