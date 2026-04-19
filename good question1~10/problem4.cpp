#include <iostream>
using namespace std;

struct A
{
	int v;
	A(int vv):v(vv) { }
// 在此处补充你的代码
    const A* getPointer() const{
        return this;
    }
    //由于下面的a是const A类型
    //而常量对象只能调用const成员函数
    //(即确保不改变对象的函数)
};

int main()
{
	const A a(10);
	const A * p = a.getPointer();
	cout << p->v << endl;
	return 0;
}