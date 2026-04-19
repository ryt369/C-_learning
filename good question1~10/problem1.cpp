#include <iostream>
using namespace std;
class A {
public:
	int val;

	A(int x=123) : val(x){}
    A& GetObj(void){return *this;}
};  //若想下面正常输出，此处函数返回类型必须写成A&
	//并返回A自身
int main()
{
	int m,n;
	A a;
	cout << a.val << endl;
	while(cin >> m >> n) {
		a.GetObj() = m;
		cout << a.val << endl;
		a.GetObj() = A(n);
		cout << a.val<< endl;
	}
	return 0;
}