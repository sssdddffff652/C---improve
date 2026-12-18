#include <iostream>
#include <string>
#include <fstream>

using namespace std;

#define MAX 1000

#ifdef _WIN32
#include <windows.h>
#endif


 int main()
{ 
    #ifdef _WIN32
    // 让 Windows 控制台按 UTF-8 输出，否则中文乱码（控制台默认编码是 GBK/936）
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    #endif

    system("pause");


    return 0;



} 





///2026.12.18 finish

