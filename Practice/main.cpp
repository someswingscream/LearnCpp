// Day0035,父子类同名成员遮蔽、多继承与菱形继承
#include<iostream>
#include<string>

using namespace std;

// ============================================= ↓测试一↓ =============================================
// 集中声明:
class Base1;
class SonOfBase1;

// 用于测试子类同名成员遮蔽父类中同名成员的父类Base1
class Base1
{
// ===== 类Base1中的成员函数 =====
public:
// 无参构造函数:
	Base1()
	{
		cout << "调用类Base1中无参构造函数" << '\n';
	}

// 有参构造函数:
	Base1(int Base1_int, string Base1_name)
		:
		Base1_int_(Base1_int),
		Base1_name_(Base1_name)
	{
		cout << "对象" << Base1_name_ << "调用类Base1中有参构造函数，构造类Base1中成员变量Base1_int_，传入参数值为:"
			<< Base1_int << '\n';
	}

// 其他成员函数:
	void Print()
	{
		cout << "对象" << Base1_name_ << "调用类Base1中成员函数Print()" << '\n';
	}

	// 用于测试的父类中重载函数
	void Print(int temp_int)
	{
		cout << "调用父类Base1中Print(int temp_int)成员函数，传入参数值为" << temp_int << '\n';
		Base1_int_ = temp_int;
		cout << "对象" << Base1_name_ << "调用类Base1中成员函数Print(int temp_int)，修改类Base1中成员变量Base1_int_，现在其值为:"
			<< Base1_int_ << '\n';
	}

// ===== 类Base1中的成员变量 =====
public:
	int Base1_int_{};
	string Base1_name_{};
	// 类Base1中静态成员变量
	static int Base1_static_int_;
};
int Base1::Base1_static_int_{ 80 };

// 用于测试子类同名成员遮蔽父类中同名成员的子类SonOfBase1
class SonOfBase1 : public Base1
{
// ===== 类SonOfBase1中的成员函数 =====
public:
	// 有参构造函数
	SonOfBase1(int SonOfBase1_int, string SonOfBase1_name)
		:
		Base1_int_(SonOfBase1_int),
		Base1_name_(SonOfBase1_name)
	{
		cout << "对象" << Base1_name_ << "调用类SonOfBase1中有参构造函数，构造类SonOfBase1中成员变量Base1_int_，传入参数其值为:" << SonOfBase1_int << '\n';
	}

	// 其他成员函数:
	void Print()
	{
		cout << "对象" << Base1_name_ << "调用类SonOfBase1中成员函数Print()" << '\n';
	}

// ===== 类SonOfBase1中的成员变量 =====
public:
// 故意命名为其父类中同名成员变量
	int Base1_int_{};
	string Base1_name_{};
	static int SonOfBase1_static_int_;
};
int SonOfBase1::SonOfBase1_static_int_{ 90 };
// ============================================= ↑测试一↑ =============================================


// ============================================= ↓测试二↓ =============================================
// 多继承语法，很显然子类与父类之间的继承是多对多关系，但实现方法就是一个子类声明其继承的多个父类
// 多继承语法:class 子类1 : 父类1的继承方法 父类1,父类2的集成方法 父类2,......
// 但实际中尽量不采用多继承语法

// ===== 注意事项 =====
// 链式继承中，如类3继承于类2，类2继承于类1：
// 1.此时类3同时继承了类2和类1的一般成员变量和成员函数，但是否能访问由其父类和继承方式决定
// 2.构造函数和析构函数默认永不继承，用 using 可以显示继承构造函数
// 3.友元关系不继承，更不会传递继承
// 4.static会传递继承，但并非新造一份静态成员，更接近于授权访问权限
// 例如类3继承于类2，类2只是获得了类2静态成员的访问权限，因为静态成员是属于一个类而非某个具体的对象
// 继承于类1的类2静态变量和类1的静态变量还是同一个，类3继承于类2的静态变量和类1的静态变量还是同一个

// 菱形继承：基类1有两个派生类2和3，此时还存在一个类4，它同时继承了2和3的情况
// 用于测试菱形继承的类DiamondBase1
class DiamondBase1
{
// ===== 类DiamondBase1的成员函数 =====
public:
	// 此处仅作简单展示，故用无参构造简单实现
	// 无参构造函数:
	DiamondBase1()
	{
		DiamondBase1_name_ = "diamond_base1";
		private_int_ = 10;
		cout << "对象diamond_base1调用类DiamondBase1中的无参构造函数，构造类DiamondBase1中的成员变量private_int_，其值为10" << '\n';
	}

// ===== 类DiamondBase1中的成员变量 =====
public:
	int private_int_{};
	string DiamondBase1_name_{};
};

// 用于测试菱形继承的类DiamondSon1
class DiamondSon1 : virtual public DiamondBase1
{
// ===== 类DiamondSon1的成员函数 =====
public:
	// 无参构造函数:
	DiamondSon1()
	{
		DiamondSon1_name_ = "diamond_son1";
		private_int_ = 20;
		cout << "对象diamond_son1调用类DiamondSon1中无参构造函数，构造类DianmondSon1中成员变量private_int_，其值为20" << '\n';
	}

// ===== 类DiamondSon1中的成员变量 =====
public:
	int private_int_{};
	string DiamondSon1_name_{};
};

// 用于测试菱形继承的类DiamondSon2
class DiamondSon2 : virtual public DiamondBase1
{
	// ===== 类DiamondSon2的成员函数 =====
public:
	// 无参构造函数:
	DiamondSon2()
	{
		DiamondSon2_name_ = "diamond_son2";
		private_int_ = 30;
		cout << "对象diamond_son2调用类DiamondSon2中无参构造函数，构造类DianmondSon2中成员变量private_int_，其值为30" << '\n';
	}

	// ===== 类DiamondSon2中的成员变量 =====
public:
	int private_int_{};
	string DiamondSon2_name_{};
};

// 用于测试菱形继承的类DiamondGrandson1
class DiamondGrandson1 : public DiamondSon1,public DiamondSon2
{
// ===== 类DiamondGrandson1中的成员函数 =====
public:
	// 无参构造函数:
	DiamondGrandson1()
	{
		DiamondGrandson1_name_ = "diamond_grandson1";
		private_int_ = 40;
		cout << "对象diamond_grandson1调用类DiamondGrandson1中无参构造函数，构造类DiamondGrandson1中成员变量private_int_，其值为40" << '\n';
	}

// ===== 类DiamondGrandson1中的成员变量 =====
public:
	int private_int_{};
	string DiamondGrandson1_name_{};
};
// ============================================= ↑测试二↑ =============================================


// ============================================= ↓主函数↓ =============================================
int main()
{
	// ========== 测试一:子类与父类间存在同名成员 ==========
	{
		cout << "父子类之间存在同名成员遮蔽测试:" << '\n';

		// 实例化一个父类对象
		Base1 base1(50, "base1");
		// 实例化一个子类对象
		SonOfBase1 son_of_Base1(60, "son_of_Base1");

		// 在子类对象中直接访问与父类中同名的成员变量与成员函数
		son_of_Base1.Print();
		cout << "直接打印子类中同名成员变量，此时子类对象中其值为60而父类对象中其值为50，打印结果为:" << son_of_Base1.Base1_int_ << '\n';
		cout << "通过子类对象访问父子类中的同名静态变量，此时子类中其值为90而父类中其值为80，打印结果为:" << son_of_Base1.SonOfBase1_static_int_ << '\n';
		// 当父子类中存在同名成员时，此时子类从父类中继承了父类中的同名成员，现在子类中同时存在自己以及从父类中继承的该同名成员
		// 通过子类对象访问这些同名成员都默认使用子类中的，子类中的同名成员会遮蔽子类从父类中继承的同名成员

		// ===== 注意事项 =====
		// 若子类与父类中存在重名成员函数，且该函数在父类中发生了重载，例如
		// 子类:Print() 父类:Print()  Print(int temp_int)
		// 此时若想利用函数参数不同重载，通过子类对象访问该函数并传入参数，并不会因为函数中参数不同就调用父类中的该函数。而是直接报错
		// 在父子类出现同名静态成员函数时，子类的同名静态成员函数也会遮蔽父类中的同名静态成员函数
		// 解决方法和推荐写法都是在通过子类对象调用父类同名成员时表明作用域

		// 此时写 son_of_Base1.Print(70) 会报错
		son_of_Base1.Base1::Print(70); // 这样写则是更为推荐的
		cout << "利用作用域，通过子类对象，访问其从父类中继承的成员变量" << '\n';
		cout << "此时子类对象中其值为60，父类对象中其值为70，打印其值:" << son_of_Base1.Base1::Base1_int_ << '\n';

		cout << "利用子类对象访问其从父类上继承的静态变量，此时父类其值为80，打印结果为:" << son_of_Base1.Base1::Base1_static_int_ << '\n';
		cout << "直接利用作用域访问父类中的静态成员变量，此时父类中其值为80，打印结果为:" << Base1::Base1_static_int_ << '\n';
		cout << "直接利用作用域访问子类中的静态成员变量，其时子类中其值为90，打印结果为:" << SonOfBase1::SonOfBase1_static_int_ << '\n';

		cout << "测试结束" << '\n' << '\n';
	}

	// ========== 测试二: ==========
	{
		cout << "多继承与菱形继承测试:" << '\n' << '\n';

		// 未使用虚继承前：利用作用域可以简单解决继承中父子类同名成员的问题
		// 四种类都分别实例化一个对象
		DiamondBase1     diamond_base1;
		DiamondSon1      diamond_son1;
		DiamondSon2      diamond_son2;
		DiamondGrandson1 diamond_grandson1;

		cout << "利用类DiamondGrandson1的对象和作用域访问其父类中以及其父类的父类中成员同名变量:" << '\n';
		cout << "diamond_grandson1其父类DiamondSon1的对象diamond_son1中成员变量private_int_值现为20，打印结果为:"
			<< diamond_grandson1.DiamondSon1::private_int_ << '\n';
		cout << "diamond_grandson1其父类DiamondSon2的对象diamond_son2中成员变量private_int_值现为30，打印结果为:"
			<< diamond_grandson1.DiamondSon2::private_int_ << '\n';
		cout << "diamond_grandson1其父类的父类DiamondBase1的对象diamond_base1中成员变量private_int_值现为10，打印结果为:"
			<< diamond_grandson1.DiamondBase1::private_int_ << '\n';

		// 以上能解决链式继承中父子类同名的问题，但很显然类DiamondGrandson1中存在数据冗余，且容易导致二义性，故需要用虚继承来解决
		// 为减少重复编写简单代码，以当前测试二这组类，改为虚继承后观察其继承情况
		// 使用虚继承前，用vs开发工具来验证当前类DiamondGrandson1中的继承情况是否和假设一致，并记录使用虚继承前的内容
		/*
		执行命令:当前main.cpp所在文件夹路径>cl/d1 reportSingleClassLayoutDiamondGrandson1 main.cpp
		使用虚继承前，类DiamondGrandson1中的继承情况为:
		class DiamondGrandson1  size(140):
		+---
 0      | +--- (base class DiamondSon1)
 0      | | +--- (base class DiamondBase1)
 0      | | | private_int_
 4      | | | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondBase1_name_
		| | +---
28      | | private_int_
32      | | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondSon1_name_
		| +---
56      | +--- (base class DiamondSon2)
56      | | +--- (base class DiamondBase1)
56      | | | private_int_
60      | | | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondBase1_name_
		| | +---
84      | | private_int_
88      | | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondSon2_name_
		| +---
112     | private_int_
116     | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondGrandson1_name_
		+---
		*/

		// 使用虚继承后，类DiamondGrandson1中的继承情况为:
		/*
		执行命令:当前main.cpp所在文件夹路径>cl/d1 reportSingleClassLayoutDiamondGrandson1 main.cpp
		class DiamondGrandson1  size(120):
        +---
 0      | +--- (base class DiamondSon1)
 0      | | {vbptr}
 4      | | private_int_
 8      | | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondSon1_name_
        | +---
32      | +--- (base class DiamondSon2)
32      | | {vbptr}
36      | | private_int_
40      | | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondSon2_name_
        | +---
64      | private_int_
68      | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondGrandson1_name_
        +---
        +--- (virtual base DiamondBase1)
92      | private_int_
96      | ?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@ DiamondBase1_name_
        +---

DiamondGrandson1::$vbtable@DiamondSon1@:
 0      | 0
 1      | 92 (DiamondGrandson1d(DiamondSon1+0)DiamondBase1)

DiamondGrandson1::$vbtable@DiamondSon2@:
 0      | 0
 1      | 60 (DiamondGrandson1d(DiamondSon2+0)DiamondBase1)
vbi:       class  offset o.vbptr  o.vbte fVtorDisp
    DiamondBase1      92       0       4 0
		*/

		// 虚继承使用虚基表和虚基指针实现，其中虚基指针用于占位未使用虚继承时本该继承的父类和父类的父类中的成员
		// 虚基指针指向一张虚基表，每个类拥有一张虚基表，类中所有对象共享
		// 虚基表中存储该虚基指针到某个虚基类子对象所需的偏移量
		// 子类对象访问继承自虚基类的虚基类成员时，指针加偏移量就会指向子类中的同名成员

		// 若不使用虚继承时，类DiamondGrandson1从类DiamondSon1和类DiamondSon2中继承的两份来自类DiamondBase1的成员就会具有二义性
		// 访问diamond_grandson1.DiamondBase1::private_int_就会存在二义性，此时类DiamondGrandson1的对象具有两个DiamondBase1子对象身份
		// 若不使用虚继承时，类DiamondGrandson1的对象会继承其两个父类的两份成员数据，存在冗余但并不是没有应用场景
		// 虚继承可以一并解决无用冗余存储占据更多空间且会继承存在二义性的成员存在隐患的两个问题
		cout << "测试结束" << '\n' << '\n';
	}
	return 0;
}