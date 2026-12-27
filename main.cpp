#include <iostream>
#include <string>
#include <fstream>
using namespace std;


#include "person.hpp"



#define MAX 1000

#ifdef _WIN32
#include <windows.h>
#endif



/* void swapint(int &a, int &b)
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

//类模板使用只能用显示指定类型方式
//类模板中的模板参数列表可以有默认参数



//类模板中成员函数创建时机

//普通类中的成员函数一开始就可以创建
//类模板中的成员函数在调用时才创建
class person1
{
    public:
        void showp1()
        {
            cout << "person 1 show" << endl;
        }
};

class person2
{
    public:
        void showp2()
        {
            cout << "person 2 show" << endl;
        }
};


template<class T>
class myclass
{
    public:
        T obj;
        void fun1() { obj.showp1(); }
        void fun2() { obj.showp2(); }
};

void test2223()
{
    myclass<person1> m;
    m.fun1();
} */
//类模板中的成员函数并不是一开始就创建的  在调用时才去创建


//类模板实例化出的对象  向函数传参的方式

//一共有三种方式：1 指定传入的类型 ---直接显示对象的数据类型
             // 2 参数模板化 --- 将对象中的参数变为模板进行传递
             // 3 整个类模板化 --- 将这个对象类型 模板化进行传递

/* 
template <class nametype ,class agetype = int >
class person
{
    public:
        person(nametype name, agetype age)
        {
            this->mname = name;
            this->mage  = age;
        }
        void showperson()
        {
            cout << "name:" << this->mname << endl;
            cout << "age:" << this->mage << endl;

        }
    public:
        nametype mname;
        agetype mage;

};

//1 指定传入的类型
void printperson(person<string,int > &p)
{
    p.showperson();
}

void test7()
{
    person <string, int >p("孙悟空", 100);
    printperson(p);
}


//2 参数模板化
template<class T1, class T2>

void printperson1(person< T1,T2 > &m)
{
    m.showperson();
    cout << "T1的类型为: " << typeid(T1).name() << endl;
    cout << "T2的类型为: " << typeid(T2).name() << endl;
}

void test02()
{
    person <string, int >p("猪八戒", 90);
    printperson1(p);
}

// 3 整个类模板化

template <class T>

void printperson3(T & p)
{
    cout << "T的类型为：" << typeid(T).name() << endl;
    p.showperson();
}

void test03()
{
    person <string, int >p("唐僧", 30);
    printperson3(p);
}



//通过类模板创建的对象，可以有三种方式向函数中进行传参
//使用比较广泛的是第一种： 指定传入的类型



//1.3.5 类模板与继承

//当子类继承的父类是一个类模板时，子类在声明的时候， 要指定父类中的T的类型
//如果不指定， 编译器无法给子类分配内存
//如果想灵活指定出父类中T的类型  子类也需变为类模板


template <class T>

class base
{
    T m;
};


class son : public base <int>
{

};


void test111()
{
    son c;
}


//类模板继承类模板，可以用t2指定父类中的t类型

template <class T1, class T2>

class son2 : public base <T2>
{
    public:
        son2()
        {
            cout << typeid(T1).name() << endl;
            cout << typeid(T2).name() << endl;
        }
};


void test22()
{
    son2<int,char> child1;
}


//总结： 如果父类是类模板， 子类需要指定出父类中T的数据类型

 
 */




void teest()
{
    person<string, int> p("tom" ,30);
    p.showperson();
}
// 类模板成员函数类外实现时，需要加上模板参数列表



// 类模板与友元

//掌握类模板配合友元函数的类内和类外实现
//全局函数类内实现 --- 直接在类内声明友元即可
//全局函数类外实现 --- 需要提前让编译器知道全局函数的存在


//全局函数配合友元  类外实现 - 先做函数模板声明， 下方在做函数模板定义 在做友元


template <class T1, class T2> 
class person;

template<class T1, class T2>
void printperson2(Person<T1, T2> & p)
{
    cout << "类外实现 ---- 姓名： " << p.m_name << " 年龄：" << p.m_age << endl;
}

template<class T1, class T2>
class person
{
    //1、全局函数配合友元 类内实现
    friend void printPerson(Person<T1, T2> & p)
{
    cout << "姓名： " << p.m_name << " 年龄：" << p.m_age << endl;
}
    //全局函数配合友元 类外实现
    friend void printPerson2<>(Person<T1, T2> & p);
    public:
        Person(T1 name, T2 age)
            {
            this->m_Name = name;
            this->m_Age = age;
            }
    private:
    T1 m_Name;
    T2 m_Age;
};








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


    //test01();
    //test111();


    //test123();


    //test2223();
    //test7();

   //test02();

    //test03();


    //test111();
   /// test22();


    teest();










    system("pause");


    return 0;



} 


//类模板和函数模板  了解了一下  12.27




