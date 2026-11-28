// Day034,面向对象-继承初步
#include<iostream>
#include<string>

using namespace std;

// ============================================= ↓测试一↓ =============================================
// 用于作为基类的类
class Base1
{
	// ===== 类Base1中的成员变量 =====
public:
	int base1_public_{};
protected:
	int base1_protected_{};
private:
	int base1_private_{};
};

// 用于测试public继承方式的类Son1OfBase1
class Son1OfBase1 :public Base1
{
	// ===== 类Son1OfBase1中的成员函数 =====
public:
	void PublicInheritance()
	{
		base1_public_ = 10;
		cout << "public继承方式类Son1OfBase1中成员函数正常继承父类Base1中成员变量base1_public_，并修改其值为:" << base1_public_ << '\n';
		base1_protected_ = 20;
		cout << "public继承方式类Son1OfBase1中成员函数正常继承父类Base1中成员变量base1_protected_，并修改其值为:" << base1_protected_ << '\n';
		// 示例语句 base1_private_ = 30; 不可访问
	}
};

// 用于测试protected继承方式的类Son2OfBase1
class Son2OfBase1 :protected Base1
{
	// ===== 类Son2OfBase1中的成员函数 =====
public:
	void ProtectedInheritance()
	{
		base1_public_ = 30;
		cout << "protected继承方式类Son2OfBase1中成员函数正常继承父类Base1中成员变量base1_public_，并修改其值为:" << base1_public_ << '\n';
		base1_protected_ = 40;
		cout << "protected继承方式类Son2OfBase1中成员函数正常继承父类Base1中成员变量base1_protected_，并修改其值为:" << base1_protected_ << '\n';
		// 示例语句 base1_private_ = 50; 不可访问
	}
};

// 用于测试private继承方式的类Son2OfBase1
class Son3OfBase1 :private Base1
{
	// ===== 类Son3OfBase1中的成员函数 =====
public:
	void PrivateInheritance()
	{
		base1_public_ = 50;
		cout << "private继承方式类Son3OfBase1中成员函数正常继承父类Base1中成员变量base1_public_，并修改其值为:" << base1_public_ << '\n';
		base1_protected_ = 60;
		cout << "private继承方式类Son3OfBase1中成员函数正常继承父类Base1中成员变量base1_protected_，并修改其值为:" << base1_protected_ << '\n';
		// 示例语句 base1_private_ = 70; 不可访问
	}
};
// ============================================= ↑测试一↑ =============================================


// ============================================= ↓测试二↓ =============================================
// 集中声明:
class Base2;
class SonOfBase2;
void ContainUnparameterObject();
void ContainParameterObject();

// 用于测试子类创建时会调用父类构造函数的父类Base2
class Base2
{
	// ====== 类Base2中的成员函数 =====
public:
	// 无参构造函数:
	Base2()
	{
		cout << "调用类Base2中的无参构造函数" << '\n';
	}

	// 有参构造函数:
	Base2(int Base2_private, string Base2_name)
		:
		Base2_private_(Base2_private),
		Base2_name_(Base2_name)
	{
		cout << "对象" << Base2_name_ << "调用类Base2中的有参构造函数，构造类Base2中成员变量Base2_private_，传入参数值为:" << Base2_private << '\n';
	}

	// 析构函数:
	~Base2()
	{
		cout << "对象" << Base2_name_ << "调用类Base2中析构函数" << '\n';
	}
	// ===== 类Base2中的成员变量 =====
private:
	int Base2_private_{};
	string Base2_name_{};
};

// 用于测试子类创建时会调用父类构造函数的子类SonOfBase2
class SonOfBase2 :public Base2
{
	// ===== 类SonOfBase2中的成员函数 =====
public:
	// 无参构造函数:
	SonOfBase2()
	{
		cout << "调用类SonOfBase2的无参构造函数" << '\n';
	}

	// 有参构造函数:
	SonOfBase2(int SonOfBase2_private, string SonOfBase2_name)
		:
		SonOfBase2_private_(SonOfBase2_private),
		SonOfBase2_name_(SonOfBase2_name)
	{
		cout << "对象" << SonOfBase2_name_ << "调用类SonOfBase2中的有参构造函数，构造类SonOfBase2中成员变量SonOfBase_private_，传入参数值为:" << SonOfBase2_private << '\n';
	}

	// 析构函数:
	~SonOfBase2()
	{
		cout << "对象" << SonOfBase2_name_ << "调用类SonOfBase2中的析构函数" << '\n';
	}

	// ===== 类SonOfBase2中的成员变量 =====
private:
	int SonOfBase2_private_{};
	string SonOfBase2_name_{};
};

// 用于容纳子类SonOfBase2无参构造对象，观察其生命周期的函数
void ContainUnparameterObject()
{
	cout << "调用函数ContainUnparameterObject，将进行无参构造子类son_of_Base2对象son_of_Base2_unparameter" << '\n';
	// 此处犯错写为 SonOfBase2 son_of_Base2_unparameter(); 此类形式，该类形式会被编译器识别为函数声明
	SonOfBase2 son_of_Base2_unparameter;
}

// 用于容纳子类SonOfBase2有参构造对象，观察其生命周期的函数
void ContainParameterObject()
{
	cout << "调用函数ContainParameterObject，将进行实参构造子类son_of_Base2对象son_of_Base2_parameter" << '\n';
	SonOfBase2 son_of_Base2_parameter(50, "son_of_Base2_parameter");
}
// ============================================= ↑测试二↑ =============================================


// ============================================= ↓主函数↓ =============================================
int main()
{
	// ========== 测试一:继承基础语法 ==========
	{
		cout << "继承基础语法和继承方式测试:" << '\n';

		// 基础继承语法: class 子类 : 继承方式 父类
		// 其中父类也被称为基类，子类也被称为派生类

		// 其中子类无论以何种继承方式继承父类，都无法访问父类中private成员
		// 继承方式的规则：个人认为可以将继承方式和访问权限中的public、protected、private三种类别，定义等级为从低到高
		// public等级为最低，private等级为最高
		// 子类对父类经行继承，采用继承权限，父类中低于该继承方式权限等级的成员，会升级到与继承权限相同的等级，若高于则不变
		// 以采用protected继承方式举例
		// 父类中访问权限为public成员的等级低于protected，在子类中该父类中访问权限为public的成员则升级为子类中访问权限为protected的成员

		// 实例化三种不同继承方式类的对象
		Son1OfBase1 son1_of_base1;
		son1_of_base1.PublicInheritance();

		Son2OfBase1 son2_of_base1;
		son2_of_base1.ProtectedInheritance();

		Son3OfBase1 son3_of_base1;
		son3_of_base1.PrivateInheritance();

		cout << "直接访问类Son1OfBase1的对象son1_of_base1中public成员，其值为:" << son1_of_base1.base1_public_ << '\n';
		// 子类Son1OfBase1以public继承自父类Base1的protected、private成员变量base1_protected_、base1_private_仍无法访问
		// 子类Son1OfBase1和子类Son1OfBase1以protected和private方式继承后，父类Base1中puclic成员base1_public_也无法访问
		// 还值得注意的一点是我实例化时直接实例化子类，而非在实例化了父类的基础上

		// 利用Developer Command Prompt for vs 2022可访问类Son1OfBase1中的内容
		// 在Developer Command Prompt for vs中切换到当前源文件main.cpp所在文件夹后
		// 输入cl/d1 reportSingleClassLayoutSon1OfBase1 main.cpp可查看
		// cl/d1 reportSingleClassLayou需要查看的类名称 源文件名称

		/*
		类Son1OfBase1中内容如下:
		main.cpp

		class Son1OfBase1       size(12) :
			+-- -
			0 | +-- - (base class Base1)
			0      | | base1_public_
			4      | | base1_protected_
			8      | | base1_private_
			| +-- -
			+-- -
		*/

		cout << "测试结束" << '\n' << '\n';
	}

	// ========== 测试二:子类创建时调用父类构造函数 ==========
	{
		cout << "直接创建子类时调用父类构造函数测试:" << '\n';

		// 调用函数ContainObjectTest，其中存储着两个在栈区实例化的子类SonOfBase2对象
		ContainUnparameterObject();
		ContainParameterObject();

		// 父类和子类的实例化对象的生命周期为:父类对象先构造，然后构造子类对象，析构时子类对象先析构，然后父类对象析构
		// 类似于嵌套类，当类A作为类B的成员，二者生命周期为类A先构造然后类B再构造，析构时类B先析构，随后类A析构
		cout << "测试结束" << '\n' << '\n';
	}
	return 0;
}