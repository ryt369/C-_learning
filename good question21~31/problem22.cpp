#include <iostream>
using namespace std;


template <class T>
struct GoodCopy {
// 在此处补充你的代码
GoodCopy(){}
void operator()(T* p1, T* p2, T* p3){
        int len = p2 - p1;
        if (p3 > p1) {
            // 目标在源后面，从后往前复制
            //防止还没读到a[2]就已经被a[0]覆盖了
            for (int i = len - 1; i >= 0; i--) {
                p3[i] = p1[i];
            }
        } else {
            // 目标在源前面，从前往后复制
            for (int i = 0; i < len; i++) {
                p3[i] = p1[i];
            }
        }
    }
};

int a[200];
int b[200];
string c[200];
string d[200];

template <class T>
void Print(T s,T e) {
	for(; s != e; ++s)
		cout << * s << ",";
	cout << endl;
}

int main()
{
	int t;
	cin >> t;
	while( t -- ) {
		int m ;
		cin >> m;
		for(int i = 0;i < m; ++i)
			cin >> a[i];
		GoodCopy<int>()(a,a+m,b);
		Print(b,b+m);
		GoodCopy<int>()(a,a+m,a+m/2);
		Print(a+m/2,a+m/2 + m);

		for(int i = 0;i < m; ++i)
			cin >> c[i];
		GoodCopy<string>()(c,c+m,d);
		Print(c,c+m);
		GoodCopy<string>()(c,c+m,c+m/2);
		Print(c+m/2,c+m/2 + m);
	}
	return 0;
}