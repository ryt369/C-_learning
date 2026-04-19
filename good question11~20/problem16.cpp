#include <iostream>
#include <string>
using namespace std;
// 在此处补充你的代码
//可以以函数作为参数传给函数，写成模版就行
template <class T, typename Func>
void MyForeach(T* p1, T* p2, Func func){
    for(int i=0; i<abs(p2-p1); i++){
        func(*(p1+i));
    }
}
void Print(string s)
{
	cout << s;
}
void Inc(int & n)
{
	++ n;
}
string array1[100]; //注意不要用array，这是一个std库里的名字
int a[100];
int main() {
	int m,n;
	while(cin >> m >> n) {
		for(int i = 0;i < m; ++i)
			cin >> array1[i];
		for(int j = 0; j < n; ++j)
			cin >> a[j];
		MyForeach(array1,array1+m,Print);		 
		cout << endl;
		MyForeach(a,a+n,Inc);		 
		for(int i = 0;i < n; ++i)
			cout << a[i] << ",";
		cout << endl;
	}
	return 0;
}