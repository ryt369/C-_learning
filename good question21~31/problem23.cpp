#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>
using namespace std;
template <class T1,class T2>
struct Closer {
// 在此处补充你的代码
T1 target;  // 存基准值（n 或 s）
T2 dist;    // 存距离函数指针

Closer(T1 t, T2 d) : target(t), dist(d) {}

bool operator()(const T1& a, const T1& b) {
        int da = dist(a, target);
        int db = dist(b, target);
        if (da != db)
            return da < db;       // 距离不同，距离小的排前面
        return a < b;             // 距离相同，值小的排前面（int用<，string用字典序<）
    }
};

int Distance1(int n1,int n2) {
	return abs(n1-n2);
}
int Distance2(const string & s1, const string & s2)
{
	return abs((int)s1.length()- (int) s2.length());
}
int a[10] = { 0,3,1,4,7,9,20,8,10,15};
string b[6] = {"American","Jack","To","Peking","abcdefghijklmnop","123456789"};
int main()
{
	int n;string s;
	while( cin >> n >> s ) {   
        //一步实现初始化+利用，此处为初始化过程的显化
        //具体传参是传两个具体类型的，此处没写，区分好传参调用和初始化分别的类型
		sort(a,a+10,Closer<int ,int (*)(int ,int)> (n,Distance1));
		for(int i = 0;i < 10; ++i)
			cout << a[i] << "," ;
		cout << endl;
		sort(b,b+6,Closer<string,int (*)(const string &,const string &  )> (s,Distance2)); 
		for(int i = 0;i < 6; ++i)  //这是一个函数指针类型
			cout << b[i] << "," ;
		cout << endl;
	}
	return 0;
}