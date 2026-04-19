#include <iostream>
#include <string>
using namespace std;
class Base {
public:
	int k;
	Base(int n):k(n) { }
};
class Big
{
public:
	int v;
	Base b;
    Big(int x=0): v(x), b(x){}
    Big (const Big& B ): v(B.v), b(B.b){}
    //注意❗️❗️此处一定要用初始化列表初始化b
    //如果写Base b(x);是在创建新变量，并没有初始化
};
int main()
{
	int n;
	while(cin >>n) {
		Big a1(n);
		Big a2 = a1;
		cout << a1.v << "," << a1.b.k << endl;
		cout << a2.v << "," << a2.b.k << endl;
	}
}