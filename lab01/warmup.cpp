#include <iostream>
#include <string>

int main()
{
    std::string text = "01234";
    for (int i = int(text.size()) - 1; i >= 0; --i) {
        std::cout << text[i] << '\n';
    }
}
