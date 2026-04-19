#include <iostream>
#include <list>
#include <string>
using namespace std;

template <class T1,class T2>
void Copy(T1 s,T1 e, T2 x)
{
	for(; s != e; ++s,++x)
		*x = *s;
}

 
template<class T>
class myostream_iteraotr
{
// 在此处补充你的代码
//本质是写一个输出流的伪迭代器
string sep;
ostream& o;
public:
    myostream_iteraotr(ostream& os, string s):o(os),sep(s){}
    //本题核心，唯一做事的
    //把赋值操作劫持为输出操作
    myostream_iteraotr& operator=(const T& val){
        o << val <<sep;
        return *this;
    }
    myostream_iteraotr& operator *(){
        return *this;
    }
    //属于编译必须有，但语义啥也不做
    // ++（前置）
    myostream_iteraotr& operator++() {
        return *this;
    }

    // ++（后置）
    myostream_iteraotr operator++(int) {
        return *this;
    }
};


int main()
{	const int SIZE = 5;
	int a[SIZE] = {5,21,14,2,3};
	double b[SIZE] = { 1.4, 5.56,3.2,98.3,3.3};
	list<int> lst(a,a+SIZE);
	myostream_iteraotr<int> output(cout,",");
	Copy( lst.begin(),lst.end(),output); 
	cout << endl;
	myostream_iteraotr<double> output2(cout,"--");
	Copy(b,b+SIZE,output2);
	return 0;
}