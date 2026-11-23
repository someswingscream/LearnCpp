// Day0033,知识点复盘补习
#include <iostream>
#include <string>

// 以下示例写法即是将查找std这整个标准库的权限赋予全局
// using namespace std;

// ============================================= ↓练习一↓ =============================================
// namespace是一个关键字，其作用是划分一片空间用于自定义函数，例如:
// 命名空间的定义必须用{}来规定其空间大小，此例子中MyTool相当于命名空间的名称
namespace MyTool // 命名空间的空间大小就是此{}范围内，与其所处位置无关
{
	// 以下仅在此命名空间的{}范围内可访问
	int Add(int a, int b)
	{
		return a + b;
	}

	int DoubleInt(int a)
	{
		return a * 2;
	}
}// 命名空间范围到此结束
// ============================================= ↑练习一↑ =============================================


// ============================================= ↓练习二↓ =============================================
// 为保证实验准确性，练习二相关所有内容一笔未写时完成了练习一并验证后才开始写了练习二
namespace OstreamTest
{
	// 用于简易实现标准库std中cout左移运算符重载创建了类MiniOstream，用于辅助理解ostream的实现原理
	class MiniOstream
	{
		// ===== 类MiniOstream中的友元 =====
			// 无

		// ===== 类MiniOstream中的成员函数 =====
	public:
		// 写入类MiniOstream中成员变量buffer_的函数
		void Append(const std::string& text)
		{
			buffer_ += text;
		}

		// 无cout输出时用于返回对象中存储内容的函数

		// ===== 注意事项:知识复习与补充 =====
		// const 返回值类型 函数1(const 形参a) const（若该函数为成员函数时）
		// 以上形式中第一个const修饰调用方得到的返回值，第二个const修饰该函数中会使用的形参
		// 第三个const修饰隐式此成员函数本身，使其不能修改非mutable成员变量，不能调用类中其他非const成员函数
		// 显然易见，const对象只能调const成员函数；非const对象两种都能调；
		// const成员函数承诺不改对象状态（非 mutable 成员），也因此不能调用同类的非 const 成员函数；
		// Text() 返回的 const string& 是防止调用方通过返回值修改 buffer_。
		const std::string& Text() const
		{
			return buffer_;
		}

		// ===== 类MiniOstream中的成员变量 =====
	private:
		std::string buffer_;
	};

	// 通过输出插入运算符重载实现模拟cout的函数
	MiniOstream& operator<< (MiniOstream& out, const std::string& text)
	{
		// 正常输出插入运算符的重载函数实现中参数ostream& out，此处的ostream类引用的对象名都会避免与cout相同
		// 相同时函数内的cout发生遮蔽，影响函数内访问std中的cout，若函数内以std::cout使用std中的cout自然无事
		out.Append(text);
		return out;
	}

	// 第一个形参是数据类型引用，返回值类型也是数据类型引用，形参对于传入的实参进行引用，返回值对形参进行引用
	// 这样的链式引用(引用a的引用b)实际上引用a、b都是指向std中的cout
	// 若在正常输出插入运算符重载中，一般如同这样的形式ostream& operator<<(ostream& out,int value)
	// 调用时cout << 10 << '\n'; 相当于先(std中的cout)cout.operator<<(cout,10) 然后10传入缓冲区，return了同一个cout的引用(还是指向std中的cout)来继续接收'\n'
	MiniOstream& operator<<(MiniOstream& out, int value)
	{
		// to_string()是std中的，可以将int转换为string
		out.Append(std::to_string(value));
		return out;
	}
}
// ============================================= ↑练习二↑ =============================================


int main()
{
	// ========== 测试一:命名空间调用 ==========
	{
		std::cout << "命名空间测试:" << '\n';

		// namespace仅具有存储自定义内容的功能，若想获得查找该命名空间中的自定义函数等内容的权限需要using
		// using作用:将其声明的命名空间或命名空间中的"工具"名字的查找(而非物理传入)权限赋予using这个语句所在的最小作用域内
		// 若写在主函数外自然是全局范围都有查找权限

		{
			// ::叫做作用域解析运算符，MyTool::Add则读作"MyTool命名空间里的Add"

			// 分别将整个命名空间、命名空间中一个工具的名称赋予不同的作用域
			using MyTool::Add;
			std::cout << Add(10, 20) << '\n'; // 此作用域中命名空间的Add可以正常访问
			// cout << DoubleInt(1); 此作用域中命名空间的DoubleInt则不可以正常访问，即使当前作用域的子作用域中using了整个MyTool命名空间
			{
				// 嵌套作用域的查找规则导致内层可以访问外层，而外层无法访问内层
				using namespace MyTool;
				// 命名空间MyTool中的两个函数都能调用
				std::cout << Add(10, 20) << '\n';
				std::cout << DoubleInt(10) << '\n';
			}
		}

		// 与using语句这样直接赋予作用域查找命名空间权限不同的方法:
		// 命名空间名称::命名空间中"工具"名称这样的方法类似于临时对象
		// 它的查找权限只有这个表达式，表达式生命周期结束，其查找命名空间的权限也结束
		std::cout << MyTool::Add(40, 50) << '\n';
		std::cout << MyTool::DoubleInt(50) << '\n';

		// using或者::可以防止不同标准库或者自己的库中的"工具"名重名时，运行产生二义性

		std::cout << "测试结束" << '\n' << '\n';
	}

	// ========== 测试二:cout与输出插入运算符 ==========
	{
		using namespace OstreamTest;
		std::cout << "cout与输出插入运算符" << '\n';

		// cout打印程序中数据到控制台的流程为:程序中的数据 → cout输出流对象 → 标准输出目的地
		// 其中cout是标准库提前创建好的输出流对象，<<表示把右边的数据插入左边输出流
		// 标准库中已经为常见数据类型提供了相应的operator<<重载
		// 每次返回的不是以打印的文字而是能继续接收数据的流对象

		// cout本身不拥有数据，它拥有一个持续积累的缓冲区，<<可以向缓冲区中追加内容
		MiniOstream mini_cout;
		mini_cout << "n=" << 42;

		std::cout << mini_cout.Text() << '\n';

		std::cout << "测试结束" << '\n' << '\n';
	}
	return 0;
}