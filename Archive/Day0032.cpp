// Day032,运算符重载Part2
#include <iostream>
#include <string>

using namespace std;

// ============================================= ↓练习一↓ =============================================
// 集中声明:
class AssignTest;
ostream& operator<<(ostream& cout_assign, const AssignTest& assign_test);
void AssitnTestFunc();

// 类AssignTest用于测试类中存在需手动释放的成员变量时，将赋值运算符=重载实现类间对象深拷贝
class AssignTest
{
	// ===== 类AssignTest中的友元 =====
		// 友元全局函数:
	friend ostream& operator<<(ostream& cout_assign, const AssignTest& assign_test);

	// ===== 类AssignTest中的成员变量 =====
public:
	// 无参构造函数:
	// ===== 注意事项 =====
	// 成员变量中有指针类型的类，无参构造函数需要保证指针非空，或者不允许使用无参构造函数，防止实例化出一个带有空指针的对象
	AssignTest()
		:
		assign_ptr_int_(new int(0))
	{
		cout << "调用类AssignTest中的无参构造函数" << '\n';
	}

	// 有参构造函数:
	AssignTest(int assign_int, string assign_name)
		:
		assign_ptr_int_(new int(assign_int)),
		assign_name_(assign_name)
	{
		cout << "调用类AssignTest中的有参构造函数，构造类AssignTest中的成员变量assign_ptr_int_" << '\n'
			<< "构造函数将传入参数的值new到堆区后将地址赋值给assign_ptr_int_，传入参数值为:" << assign_int << '\n';
	}

	// 析构函数:
	~AssignTest()
	{
		if (assign_ptr_int_ != nullptr)
		{
			delete assign_ptr_int_;
			assign_ptr_int_ = nullptr;
		}
		cout << "对象" << assign_name_ << "调用类AssignTest中的析构函数" << '\n';
	}

	// 深拷贝函数:
	AssignTest(const AssignTest& assign_test)
		:
		assign_name_(assign_test.assign_name_),
		assign_ptr_int_(new int(*assign_test.assign_ptr_int_))
	{
		cout << "对象" << assign_name_ << "调用类中深拷贝函数，被拷贝的对象为:" << assign_test.assign_name_ << '\n';
	}

	// 运算符重载
	// 赋值运算符重载:
	// 很显然此处需要对返回对象进行引用，实际返回该经过修改的调用对象地址，才能实现连等的写法
	// ===== 注意事项 =====
	// 我认为对返回值类型进行引用&，这种考量应该从运算符扩大到类似运算符这样会对多个对象进行多次操作的行为上
	AssignTest& operator=(const AssignTest& assign_test)
	{
		// 赋值运算符重载需要防止自赋值
		if (this == &assign_test)
		{
			cout << "对象" << assign_test.assign_name_ << "进行了自赋值" << '\n';
			return *this;
		}

		else
		{
			// 此处对象名不做赋值，作为分辨标准
			// this->assign_name_ = assign_test.assign_name_;

			// 此处还有一个方案B来进行赋值运算符重载，但它要求此类不能构造出空对象或者说对象中的所有指针成员变量不能为空指针
			// *assign_ptr_int = *assign_test.assign_ptr_int_;
			// ===== 两种写法之间的不同 =====
			// 方案A要求更宽松，自然使用场景更广泛，方案B不会泄露内存，写法出错时更安全，甚至免疫自赋值
			// 方案A赋值的目标是换一个完全不同的资源，而不是方案B的更新资源内容，且方案B中复用旧块堆区内存

			// 开辟新的堆区内存并复制
			int* temp_ptr_int = new int(*assign_test.assign_ptr_int_);
			// 释放旧块堆区内存
			delete assign_ptr_int_;
			// 将调用对象中的指针指向的堆区内存换绑
			this->assign_ptr_int_ = temp_ptr_int;

			cout << "对象" << assign_name_ << "调用函数内赋值运算符重载函数，提供值的对象为:" << assign_test.assign_name_ << '\n';
			cout << "对象" << assign_test.assign_name_ << "的成员变量assign_ptr_int_值为:" << *assign_test.assign_ptr_int_ << '\n';

			return *this;
		}
	}

	// 其他成员函数:无

// ===== 类AssignTest中的成员变量 =====
private:
	string assign_name_{};
	int* assign_ptr_int_{};
};

// 通过左移运算符重载实现cout打印输出类AssignTest中的成员变量的全局函数
// 左移运算符重载:
ostream& operator<<(ostream& cout_assign, const AssignTest& assign_test)
{
	cout << "对象" << assign_test.assign_name_ << "调用左移运算符重载打印成员变量" << '\n';
	cout << assign_test.assign_name_ << "的成员变量assign_ptr_int_地址指向的值为:" << *assign_test.assign_ptr_int_ << '\n';

	return cout_assign;
}

// 将类AssignTest对象创建在函数内，观察函数调用结束后，其析构函数是否正常运行
void AssitnTestFunc()
{
	// 实例化两个对象测试赋值运算符重载
	AssignTest assigntest_1(1, "assigntest_1");
	AssignTest assigntest_2(2, "assigntest_2");

	cout << "进行深拷贝赋值前，两个对象的成员变量内容为:" << '\n';
	cout << assigntest_1 << '\n';
	cout << assigntest_2 << '\n';

	// 调用赋值运算符重载函数
	assigntest_1 = assigntest_2;

	// 赋值后打印两个对象的成员变量内容
	cout << "打印assigntest_1 = assigntest_2后两个对象的成员变量内容" << '\n';
	cout << assigntest_1 << '\n';
	cout << assigntest_2 << '\n';
}
// ============================================= ↑练习一↑ =============================================


// ============================================= ↓练习二↓ =============================================
// 集中声明：
class RelationalTest;


// 用于测试关系运算符重载的类
class RelationalTest
{
	// ===== 类RelationalTest中的友元 =====
		// 无

	// ===== 类RelationalTest中的成员函数 =====
public:
	// 无参构造函数:
	RelationalTest()
	{
		cout << "调用类RelationalTest中的无参构造函数" << '\n';
	}

	// 有参构造函数:
	RelationalTest(int relational_int, string relational_name)
		:
		relational_int_(relational_int),
		relational_name_(relational_name)
	{
		cout << "对象" << relational_name << "调用类RelationalTest中的有参构造函数" << '\n';
		cout << "构造类RelationalTest中的成员变量relational_int_，传入参数值为:" << relational_int << '\n';
	}

	// 析构函数:无

	// 拷贝函数:无

	// 成员函数内运算符重载:
	// 等等于运算符重载判断类间对象是否相等
	bool operator==(const RelationalTest& relational_test)
	{
		if ((relational_name_ == relational_test.relational_name_) && (relational_int_ == relational_test.relational_int_))
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	// 大于运算符重载:
	bool operator>(const RelationalTest& relational_test)
	{
		if (relational_int_ > relational_test.relational_int_)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	// 小于运算符重载:
	bool operator<(const RelationalTest& relational_test)
	{
		if (relational_int_ < relational_test.relational_int_)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	// ===== 类RelationalTest中的成员变量 =====
private:
	int relational_int_{};
	string relational_name_{};

};
// ============================================= ↑练习二↑ =============================================


// ============================================= ↓主函数↓ =============================================
int main()
{
	// ========== 练习一:赋值运算符重载实现深拷贝 ==========
	{
		cout << "赋值运算符重载实现类间对象深拷贝测试:" << '\n';

		// 调用测试函数
		AssitnTestFunc();

		cout << "测试结束" << '\n' << '\n';
	}

	// ========== 练习二: ==========
	{
		cout << "关系运算符重载测试" << '\n';

		// 实例化四个对象进行关系运算符重载测试
		RelationalTest relational_1(1, "relational_1");
		RelationalTest relational_2(2, "relational_2");
		RelationalTest relational_3(3, "relational_3");
		RelationalTest relational_4(3, "relational_3");

		// 大于、小于运算符重载测试
		if (relational_1 < relational_2)
		{
			cout << "小于运算符重载返回值为真正常执行，即relational_1 小于 relational_2则打印此语句" << '\n';
		}
		if (!(relational_2 < relational_1))
		{
			cout << "小于运算符重载返回值为假正常执行，即relational_2 大于 relational_1则打印此语句" << '\n';
		}
		if (!(relational_1 > relational_2))
		{
			cout << "大于运算符重载返回值为假正常执行，即relational_1 小于 relational_2则打印此语句" << '\n';
		}
		if (relational_2 > relational_1)
		{
			cout << "大于运算符重载返回值为真正常执行，即relational_2 大于 relational_1则打印此语句" << '\n';
		}
		if (relational_3 == relational_4)
		{
			cout << "等于运算符重载返回值为真正常执行，即relational_3 等于 relational_4则打印此语句" << '\n';
		}
		if (!(relational_4 == relational_2))
		{
			cout << "等于运算符重载返回值为假正常执行，即relational_4 不等于 relational_2则打印此语句" << '\n';
		}

		cout << "测试结束" << '\n' << '\n';
	}
	return 0;
}