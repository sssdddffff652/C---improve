# C++ 提高编程学习笔记

目前学到 **类模板与友元**。这一阶段主要练习如何让同一段代码处理不同类型的数据，以及如何把类模板创建的对象传给函数。

## 练习索引

| 练习 | 代码入口 | 要弄清楚的问题 |
| --- | --- | --- |
| 交换两个变量 | `myswap` | 两个参数共用一个类型，还是分别推导类型？ |
| 数组排序与打印 | `mysort`、`printarr` | 如何用同一套逻辑给整数和字符排序？ |
| 混合类型相加 | `myadd01`、`myadd1` | 为什么 `10 + 'c'` 得到 `109`？ |
| 函数重载 | `myprint` | 普通函数和函数模板同时存在时，调用哪一个？ |
| 类模板 | `person`、`myclass` | 如何指定成员类型？成员函数什么时候实例化？ |
| 对象传参 | `printperson`、`printperson1`、`printperson3` | 编译器推导的是成员类型，还是整个对象类型？ |
| 模板与继承 | `base`、`son`、`son2` | 子类如何确定父类的模板参数？ |
| 分文件编写 | `person.hpp`、`teest` | 为什么类模板的成员函数实现也放在头文件里？ |
| 全局函数与友元 | `printPerson`、`printPerson2` | 如何让指定的全局函数访问对象的私有成员？ |

下面按知识点展示独立的代码片段。不同练习中的同名类和函数应分开测试。

## 一、函数模板

### 1. 用类型参数复用交换逻辑

```cpp
template<class T>
void myswap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}
```

- 在声明类型参数时，`class T` 和 `typename T` 含义相同。
- `T` 代表类型，`a` 和 `b` 代表具体变量。引用 `&` 让函数能修改调用者的变量。
- 两个参数共用一个 `T`，自动推导时要得到相同的类型。
- 改用 `T1&` 和 `T2&` 可以接收不同类型，但双向赋值必须成立。把 `330.66` 赋给 `int` 只会保留 `330`。

### 2. 自动推导与显式指定

| 写法 | 编译器如何确定类型 |
| --- | --- |
| `myswap(a, b)` | 根据实参推导模板参数 |
| `myswap<int>(a, b)` | 明确指定 `T` 为 `int`，两个实参都要能绑定到 `int&` |
| `func<int>()` | 练习中的 `func()` 没有参数可供推导，需要手动指定 `T` |

对于按值传参的 `T add(T a, T b)`，调用 `add(10, 'c')` 时，一个参数推导出 `int`，另一个推导出 `char`，两者冲突。写成 `add<int>(10, 'c')` 后，字符可以转换为整数。

也可以让两个参数分别推导，让 `auto` 根据返回表达式确定返回类型。

```cpp
template<typename T1, typename T2>
auto myadd1(T1 a, T2 b)
{
    return a + b;
}
```

在当前 MinGW 环境中，`myadd1(10, 'c')` 的结果为 `109`。字符 `'c'` 的编码值为 99，参与加法时提升为 `int`，所以结果是 10 + 99。

### 3. 普通函数和函数模板的调用规则

以 `myprint` 练习为例，普通函数接收两个 `int`，另有两个参数和三个参数的函数模板。

| 调用 | 选中的函数 | 原因 |
| --- | --- | --- |
| `myprint(10, 20)` | 普通函数 | 两者匹配程度相同，优先普通函数 |
| `myprint<>(10, 20)` | 两参数模板 | 空的 `<>` 指定使用模板，类型仍由编译器推导 |
| `myprint(10, 20, 30)` | 三参数模板 | 参数个数匹配 |
| `myprint('a', 'n')` | 两参数模板 | 模板可以直接匹配 `char`，普通函数需要转换为 `int` |

### 4. 用函数模板实现选择排序

`mysort` 和 `printarr` 都使用模板，因此整数数组和字符数组可以共用同一套代码。

1. 外层循环用 `i` 确定本轮要填的位置。
2. 先令 `max = i`，用 `j` 向后查找更大的元素。
3. 如果 `arr[max] < arr[j]`，更新 `max = j`。这一步只记录下标。
4. 内层循环结束后，若 `max != i`，调用 `myswap` 交换两个元素。

每轮把最大值放到剩余位置的最前面，因此结果为降序。对 `char arr[] = "bcdefgh";` 排序时，使用 `sizeof(arr) / sizeof(arr[0]) - 1` 排除末尾的 `'\0'`。普通整数数组不需要减 1。

## 二、类模板

### 1. 用模板参数确定成员类型

```cpp
template<class NameType, class AgeType = int>
class person
{
public:
    NameType m_name;
    AgeType m_age;
};
```

在这个简化示例中，`person<std::string>` 的年龄类型默认为 `int`。写成 `person<std::string, double>` 就可以保存小数年龄。C++17 起，在满足推导条件时也可以省略类模板实参。

### 2. 成员函数的实例化时机

在 `myclass<person1>` 练习中，`fun1()` 调用 `obj.showp1()`，`fun2()` 调用 `obj.showp2()`。

`person1` 只有 `showp1()`。仅调用 `fun1()` 可以通过编译，因为编译器通常在用到某个类模板成员函数时才实例化它的函数体。再调用 `fun2()`，编译器就会发现 `person1` 缺少 `showp2()`。

### 3. 类模板对象传给函数的三种方式

假设传入的对象是 `person<std::string, int> p("唐僧", 30);`。

| 传参方式 | 形参写法 | 推导结果 |
| --- | --- | --- |
| 指定类型 | `person<std::string, int>& p` | 类型已写明 |
| 参数模板化 | `person<T1, T2>& p` | `T1 = std::string`，`T2 = int` |
| 整个对象类型模板化 | `T& p` | `T = person<std::string, int>` |

第二种可以单独使用姓名和年龄的类型。第三种还能接收其他类的对象，只要函数体中的 `p.showperson()` 等操作对该对象有效。

`typeid(T).name()` 用来查看类型名称。MinGW 可能输出 `i` 表示 `int`，也可能输出一长串字符表示完整类类型。显示形式取决于编译器。

### 4. 类模板与继承

```cpp
template<class T>
class base { T m; };

class son : public base<int> {};

template<class T1, class T2>
class son2 : public base<T2> {};
```

`son` 的父类固定为 `base<int>`。创建 `son2<int, char>` 时，第二个模板参数 `T2` 是 `char`，所以父类是 `base<char>`。

### 5. 类外实现与分文件编写

在 `person.hpp` 中，类内声明 `void showperson();`，类外给出具体实现。

```cpp
template<class T1, class T2>
void person<T1, T2>::showperson()
{
    std::cout << "姓名 " << m_name << " 年龄 " << m_age << std::endl;
}
```

- `template<class T1, class T2>` 重新声明这一段定义使用的模板参数。
- `person<T1, T2>::` 表明该函数属于哪个类。
- 编译器隐式实例化模板时通常需要看到定义，因此常把声明和实现一起放进 `.hpp`，再由 `main.cpp` 通过 `#include "person.hpp"` 引入。`.h` 也能这样使用。

### 6. 类模板与友元

当姓名和年龄设为 `private` 时，可以通过 `friend` 授权指定的全局函数直接读取它们。类内版本调用 `printPerson(p)`，类外版本调用 `printPerson2(p)`。

| 实现方式 | 写法 |
| --- | --- |
| 类内实现 | 直接在类体中写出友元函数的完整定义。它仍是非成员函数 |
| 类外实现 | 先前向声明类模板，再声明函数模板，在类中用 `friend` 授权，函数体可以写在类外 |

下面是类外实现的独立示例。

```cpp
#include <iostream>
#include <string>

template<class T1, class T2>
class Person;

template<class T1, class T2>
void printPerson2(const Person<T1, T2>& p);

template<class T1, class T2>
class Person
{
    friend void printPerson2<>(const Person<T1, T2>& p);

public:
    Person(T1 name, T2 age) : m_name(name), m_age(age) {}

private:
    T1 m_name;
    T2 m_age;
};

template<class T1, class T2>
void printPerson2(const Person<T1, T2>& p)
{
    std::cout << p.m_name << " " << p.m_age << std::endl;
}

int main()
{
    Person<std::string, int> p("Tom", 30);
    printPerson2(p);  // Tom 30
}
```

这里的 `<>` 指向前面声明的函数模板，由参数类型确定具体版本。函数只读取对象，因此使用 `const` 引用。

## 三、复习时容易踩的坑

- C++ 区分大小写。`person` 和 `Person`、`m_name` 和 `m_Name` 都是不同的名字。
- 引入 `person.hpp` 后，不要再在同一个作用域中定义一遍相同的 `person` 类模板。不同版本的练习可以分开存放。
- 先看函数参数写的是 `T`、`T&` 还是 `person<T1, T2>&`，再判断能否转换、会推导出什么类型。

## 四、下一步练习

- [ ] 不看示例，写出一个同时支持整数数组和字符数组的升序选择排序模板。
- [ ] 用同一个对象分别测试三种传参方式，先预测 `T`、`T1` 和 `T2`，再打印验证。
- [ ] 把友元示例中的 `friend` 声明暂时注释掉，观察编译器如何提示私有成员访问错误。
