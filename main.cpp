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


template <typename T>

void myswap(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}

//选择排序
template <class T>
void mysort(T arr[], int len)
{
    for(int i = 0; i < len; i++)
    {
        int max = i; //最大数的下标
        for(int j=i+1; j < len; j++)
        {
            if(arr[max] < arr[j])
            {
                max = j;
            }
        }
        if(max != i) // 如果最大数的下标不是i ，交换两者
        {
            myswap(arr[max], arr[i]);
        }
    }
}


template <typename T>

void printarr(T arr[], int len)
{
    for(int i = 0; i < len; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void test1()
{
    //测试char数组
    char chararr[] = "bcdefgh";
    int num = sizeof(chararr) / sizeof(char);
    mysort(chararr, num);
    printarr(chararr,num);
}

void test33()
{
    //测试int数组
    int intarr[] = {3,7,2,8,4,7,0,5,1,0,5,0,3,765,45,34,};
    int num = sizeof(intarr) / sizeof(int);
    mysort(intarr, num);
    printarr(intarr,num);
}



int myadd01(int a, int b)
{
    return a + b;
}

template <typename T1, typename T2>
auto myadd1(T1 a, T2 b)
{
    return a + b;
}

void test01()
{
    int a = 10;
    int b = 344;

    char c = 'c';

    cout << myadd01(a, b) << endl;

    //myadd1<int> (a,c);

    cout << myadd1(a,c) << endl;
    cout << myadd1(a,b) << endl;
}
                                      //普通函数和函数模板的区别



//普通函数和函数模板的调用规则

void myprint(int a, int b)
{
    cout << "调用的普通函数" << endl;
}


template <typename T>
void myprint(T a, T b)
{
    cout << "调用的模板" << endl;
}

template<typename T>
void myprint(T a, T b, T c)
{
    cout << "调用重载的模板" << endl;
}

void test111()
{
    //如果函数模板和普通函数都可以实现，优先调用普通函数
    //如果告诉编译器  普通函数是有的  但只是声明没有实现  或者不在当前文件内实现，就会报错找不到

    int a = 100;
    int b = 330;
    myprint(a,b);  //调用普通函数

    //2、可以通过模板
    myprint<>(a,b); //调用模板函数

    //3 函数模板也可以发生重载
    int c = 30;
    myprint(a,b,c); //调用重载的函数模板


    //4 如果函数模板可以产生更好的匹配  有限调用函数模板
    char c1 = 'a';
    char c2 = 'n';

    myprint(c1, c2);
}
                                                     //普通函数和模板函数的调用规则




template <class nametype, class agetype>
class person
{
    public:
        person(nametype name, agetype age)
        {
            this->mname = name;
            this->mage = age;
        }
        void showperson()
        {
            cout << "name: " << this->mname << endl;
            cout << "age:" << this->mage << endl;
        }
    public:
        nametype mname;
        agetype mage;
};                                               

void test123()
{
    person<string,int> p1("算我空", 999);
    p1.showperson();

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

    //test1();
    //test33();


    test01();
    test111();


    test123();













    system("pause");


    return 0;



} 





///2026.12.18 finish

