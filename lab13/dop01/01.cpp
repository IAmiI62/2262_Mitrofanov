#include <iostream>
#include <string>

int main() {
    std::string short_str = "Hello";
    std::string long_str = "This is a very long string that exceeds SSO buffer";

    std::cout << "=== Short string ===" << std::endl;
    std::cout << "Object address (&short_str):     " << &short_str << std::endl;
    std::cout << "First char address (&short_str[0]): " << static_cast<const void*>(&short_str[0]) << std::endl;

    std::cout << "\n=== Long string ===" << std::endl;
    std::cout << "Object address (&long_str):      " << &long_str << std::endl;
    std::cout << "First char address (&long_str[0]):  " << static_cast<const void*>(&long_str[0]) << std::endl;

    return 0;
}
