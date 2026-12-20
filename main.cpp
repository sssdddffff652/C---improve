#include <iostream>
#include <string>
#include <fstream>
using namespace std;



#define MAX 1000

#ifdef _WIN32
#include <windows.h>
#endif



void swapint(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;

}  //交换整型函数

void swapdouble(double &a, double &b)
{
    double temp = a;
    a = b;
    b = temp;

} //交换浮点型函数



template <typename T1,typename T2>
//函数声明或定义
void myswap(T1& a,T2& b)
{
    T1 temp = a;
    a = b;
    b = temp;
}

void test()
{
    double a = 10;
    double b = 330.66;

    myswap  (a,b);


    cout << "a= " << a << endl;
    cout << "b= " << b << endl;
}                                             //标准模板


template <class T>
void func()
{
    cout << "func的调用" << endl;
}


void test2()
{
    func<int>();
}




 int main()
{ 
    #ifdef _WIN32
    // 让 Windows 控制台按 UTF-8 输出，否则中文乱码（控制台默认编码是 GBK/936）
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    #endif

    //test();

    //test2();













    system("pause");


    return 0;



} 





///2026.12.18 finish

