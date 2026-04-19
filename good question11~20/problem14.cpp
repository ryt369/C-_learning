#include <iostream> 
using namespace std;
class A 
{ 
public:
	A() { }
// 在此处补充你的代码
    virtual ~A(){cout << "destructor A" << endl;}
    //有子类，一定把析构函数写成虚析构函数
    //为什么会打印两次？
    //B类对象内存结构：[A的结构]
                //    [B的结构]，
    //对象消亡后依次调用，先调用子类的
}; 
class B:public A { 
	public: 
	~B() { cout << "destructor B" << endl; } 
}; 
int main() 
{ 
	A * pa; 
	pa = new B; 
	delete pa; 
	return 0;
}