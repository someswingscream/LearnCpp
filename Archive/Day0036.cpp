// Day0036，多态基础语法
#include <iostream>
#include <string>

using namespace std;

// ============================================= ↓测试一↓ =============================================
// 多态基本概念：多态分为静态多态和动态多态
// 静态多态:函数重载和运算符重载都属于静态多态，即复用函数名
// 静态多态的函数地址绑定相比动态多态的函数地址绑定更早，静态多态的函数地址在编译阶段确定
// 动态多态:派生类和虚函数实现运行时多态，动态多态的函数地址在运行阶段确定

// 用于简单测试多态中虚函数的父类VBase1
class VBase1
{
	// ===== 类VBase1中的成员函数 =====
public:
	// 无参构造函数:
	VBase1()
	{
		cout << "调用类VBase1中的无参构造函数" << '\n';
	}

	// 其他成员函数
	void Print()
	{
		cout << "我是类VBase1" << '\n';
	}
};

// 用于简单测试多态中虚函数的子类VBase2
class VBase2
{
	// ========== 类VBase2中的成员函数 ==========
public:
	// 无参构造函数:
	VBase2()
	{
		cout << "调用类VBase2中的无参构造函数" << '\n';
	}

	// 其他成员函数:
	// 父类2VBase2中其他成员函数采用虚函数实现，观察其不同
	virtual void Print()
	{
		cout << "我是类VBase2" << '\n';
	}
};

// 用于简单测试多态中虚函数的子类VSon1
class VSon1 : public VBase1, public VBase2
{
	// ====== 类VSon1中的成员函数 ==========
public:
	// 无参构造函数:
	VSon1()
	{
		cout << "调用类VSon1中的无参构造函数" << '\n';
	}

	// 其他成员函数:
	void Print()
	{
		cout << "我是类VSon1" << '\n';
	}
};

// 用于测试虚函数的测试函数VBase1DoPrint
void VBase1DoPrint(VBase1& vbase1)
{
	cout << "调用函数VBase1DoPrint，";
	vbase1.Print();
	cout << "类VBase1的大小为:" << sizeof(VBase1) << "调用结束" << '\n';
}

// 用于测试虚函数的测试函数VBase2DoPrint
void VBase2DoPrint(VBase2& vbase2)
{
	cout << "调用函数VBase2DoPrint，";
	vbase2.Print();
	cout << "类VBase2的大小为:" << sizeof(VBase2) << "调用结束" << '\n';
}

// 测试二中未使用虚函数实现父类中的成员情况以及子类中在父类使用虚函数后对父类虚函数进行重写前后的成员情况
/*
// 未使用虚函数实现成员函数的类VBase1的成员情况
class VBase1    size(1):
		+---
		+---

// 使用虚函数实现其成员函数的类VBase2的成员情况
class VBase2    size(4):
		+---
 0      | {vfptr}
		+---

VBase2::$vftable@:
		| &VBase2_meta
		|  0
 0      | &VBase2::Print

 // 同时在父类使用虚函数实现其成员函数前后都对其父类虚函数进行重写的子类VSon1的成员情况
 class VSon1     size(4):
		+---
 0      | +--- (base class VBase2)
 0      | | {vfptr}
		| +---
 4      | +--- (base class VBase1)
		| +---
		+---

VSon1::$vftable@:
		| &VSon1_meta
		|  0
 0      | &VSon1::Print
*/
// ============================================= ↑测试一↑ =============================================


// ============================================= ↓测试二↓ =============================================
// 纯虚函数和抽象类:
// 动态多态的实际应用中父类的虚函数基本没有调用机会，多数是通过其子类重写父类中的虚函数后调用重写函数
// 故可以将父类中的虚函数改为纯虚函数，当一个类中存在了纯虚函数，该类也能被称为抽象类
// 抽象类无法实例化，且其子类必须重写其父类(抽象类)的虚函数，否则子类也会变为抽象类

// 以制作饮品的流程来举例说明
// 作为通用制作饮品的流程函数类DrinkBase
class DrinkBase
{
	// ===== 类DrinkBase的成员函数 =====
public:
	virtual void Step1() = 0;
	virtual void Step2() = 0;
	virtual void Step3() = 0;

	void MakeDrink()
	{
		Step1();
		Step2();
		Step3();
	}

	// ===== 类DrinkBase的成员变量 =====
public:
	string drink_name_{ "drink_base" };
};

// 作为具体牛奶饮品的类MilkDrink
class MilkDrink : public DrinkBase
{
	// ===== 类MilkDrink的成员函数 =====
public:
	void Step1()
	{
		cout << "准备盛牛奶的杯子" << '\n';
	}

	void Step2()
	{
		cout << "加入牛奶" << '\n';
	}

	void Step3()
	{
		cout << "放入牛奶调料并包装" << '\n';
	}

	// ===== 类MilkDrink的成员变量 =====
public:
	string drink_name_{ "milk_drink" };
};

// 作为具体茶饮品的类TeaDrink
class TeaDrink : public DrinkBase
{
	// ===== 类TeaDrink的成员函数 =====
public:
	void Step1()
	{
		cout << "准备装茶的杯子" << '\n';
	}

	void Step2()
	{
		cout << "冲泡茶水并倒入杯子" << '\n';
	}

	void Step3()
	{
		cout << "装入枸杞并包装" << '\n';
	}

	// ===== 类TeaDrink的成员变量 =====
public:
	string drink_name_{ "tea_drink" };
};

// 创建一个调用抽象类中执行各重名函数的函数MakeDrink
void MakeDrink(DrinkBase& drink_base)
{
	// 很显然重写虚函数并不会影响父子类中同名成员函数，比如此处的drink_base.drink_name_还会是drink_base
	cout << "对象" << drink_base.drink_name_ << "调用函数MakeDrink" << '\n';
	drink_base.MakeDrink();
	cout << "调用结束" << '\n';
}
// ============================================= ↑测试二↑ =============================================


// ============================================= ↓主函数↓ =============================================
int main()
{
	// ========== 测试一: ===========
	{
		cout << "继承关系中虚函数测试:" << '\n';
		// 实例化一个子类对象
		VSon1 vson1;
		// 将该子对象作为实参，分别传入两个以其不同父类引用作为形参的函数
		VBase1DoPrint(vson1); // VBase1中不使用虚函数
		VBase2DoPrint(vson1); // VBase2中使用虚函数

		// 多态发生条件:父类类型的指针或引用指向子类对象，例如:
		// 父类F中成员函数A不使用虚函数，在类外函数O将这个父类F的引用作为形参，且父子中发生函数重写
		// 函数重写:与函数重载不同，函数重写要求两个函数的返回值类型、函数名、参数列表都一致
		// 此处重写函数为父类F中的成员函数A和子类S中的成员函数B
		// 类外的函数O内对形参父类F的对象调用其重写函数A，此时即使传入实参是父类F的子类S的具体对象
		// 函数O内还是会调用父类F中的函数A而非子类中的函数B
		// 父类F中成员函数A使用虚函数写法实现成员函数A，此时调用函数O则会调用子类S的重写函数B

		// 虚函数的细节原理:
		// 父类F对自己的成员函数A使用虚函数实现前，父类F中正常存储该成员函数
		// 父类F使用虚函数实现成员函数A后，父类F中以虚函数指针VA的形式存储该成员函数
		// 该虚函数指针VA指向父类F所拥有的虚函数表，虚函数表中记录着虚函数A的的地址
		// 子类S在父类F使用虚函数实现其成员函数A前也是正常继承父类F的成员函数A
		// 子类S在父类F使用虚函数实现其成员函数A后，且未进行函数重写前
		// 则继承父类F的虚函数指针VA，指向子类S的虚函数表，子类S的虚函数表中还是记录着父类F的虚函数A地址
		// 子类S在进行函数重写后，子类S的虚函数表中记录父类F的虚函数A地址则变为自己成员函数B的地址
		cout << "测试结束" << '\n' << '\n';
	}

	// ========== 测试二: ==========
	{
		cout << "纯虚函数和抽象类测试:" << '\n';

		// 分别实例化两个具体饮品类并调用函数
		MilkDrink milk_drink;
		TeaDrink  tea_drink;

		MakeDrink(milk_drink);
		MakeDrink(tea_drink);

		cout << "测试结束" << '\n';
	}
	return 0;
}