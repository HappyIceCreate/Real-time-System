#define NOMINMAX
#include <Windows.h>
#include <crtdbg.h>
#include <iostream>
#include <limits>
#include <string>

int main(int argc, char* argv[])
{
    std::string s = "01234";

    if (argc == 2 && std::string(argv[1]) == "--index")
    {
        unsigned int i = 0;
        std::cout << "Before --i: i = " << i << '\n';
        --i;
        std::cout << "After --i: i = " << i
                  << ", UINT_MAX = " << std::numeric_limits<unsigned int>::max() << '\n';
        std::cout << "s.size() = " << s.size() << '\n';
        return 0;
    }

    // Направляем диагностику MSVC в терминал при запуске без отладчика.
    SetErrorMode(SEM_NOGPFAULTERRORBOX);
#ifdef _DEBUG
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
#endif

    for (unsigned int i = static_cast<unsigned int>(s.size()) - 1; i >= 0; i--)
    {
        std::cout << s[i] << std::endl;
    }
}
