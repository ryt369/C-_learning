#include <iostream> 
using namespace std;
class MyInt 
{ 
	int nVal; 
	public: 
	MyInt( int n) { nVal = n ;}
    MyInt& operator-(int x){  //返回引用，在没有赋值时
        nVal-=x;              //确保可以连续减
        return *this;
    }
    operator int() const {   //注意：这种玩意也能重载
    return nVal;
}
}; 
int Inc(int n) {
	return n + 1;
}
int main () { 
	int n;
	while(cin >>n) {
		MyInt objInt(n); 
		objInt-2-1-3; //重载的-必需返回引用，否则后续会修改临时变量，不会改它自己
		cout << Inc(objInt);
		cout <<","; 
		objInt-2-1; 
		cout << Inc(objInt) << endl;
	}
	return 0;
}