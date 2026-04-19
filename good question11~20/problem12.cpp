#include <iostream>
using namespace std;
class B { 
	private: 
		int nBVal; 
	public: 
		void Print() 
		{ cout << "nBVal="<< nBVal << endl; } 
		void Fun() 
		{cout << "B::Fun" << endl; } 
		B ( int n ) { nBVal = n;} 
};
// 在此处补充你的代码
//类似多态，实则不是，根本没有虚函数
class D: public B{
    private:
        int nDval;
    public:
    D(int x):B(x*3),nDval(x){}
    void Print(){
        B::Print();
        cout << "nDVal="<< nDval << endl;
    }
    void Fun (){
        cout << "D::Fun"<<endl;
    }
    
};
int main() { 
	B * pb; D * pd; 
	D d(4); d.Fun(); 
	pb = new B(2); pd = new D(8); 
	pb -> Fun(); pd->Fun(); 
	pb->Print (); pd->Print (); 
	pb = & d; pb->Fun(); 
	pb->Print(); 
	return 0;
}