#include <iostream>
#include <iomanip> 
#include <cstring>
using namespace std;
template <class T>
class CArray3D
{
// 在此处补充你的代码
class CArray2D{
    public:t
    T** arr;
    int len1,len2;
    CArray2D():arr(nullptr),len1(0),len2(0){}
    void init(int a, int b) {
    len1 = a; len2 = b;
    T* pool = new T[len1 * len2]();  // 一整块，() 做零初始化
    arr = new T*[len1];
    for (int i = 0; i < len1; i++)
        arr[i] = pool + i * len2;    // 各行指向池内偏移
    }

    ~CArray2D() {
    if(arr) {    //加上判断，不为空指针时才delete
        delete[] arr[0];
        delete[] arr;
    }
    }
    T* operator [](int i){ 
        if(i>=len1){ //加上越界保护
            i=len1-1;
        }
        return arr[i];
    }
    operator T*(){return arr[0];}
};
public:
    int len1;
    CArray2D* arr;
    CArray3D(int a, int b, int c): len1(a){
        arr=new CArray2D [a];
        for(int i=0; i<a; i++){
            arr[i].init(b,c);
        }
    }
    ~CArray3D(){
        delete [] arr;
    }
    CArray2D& operator [](int i){
        if(i>=len1){
            i=len1-1;
        }
        return arr[i];
    }
    
};

CArray3D<int> a(3,4,5);
CArray3D<double> b(3,2,2);
void PrintA()
{
	for(int i = 0;i < 3; ++i) {
		cout << "layer " << i << ":" << endl;
		for(int j = 0; j < 4; ++j) {
			for(int k = 0; k < 5; ++k) 
				cout << a[i][j][k] << "," ;
			cout << endl;
		}
	}
}
void PrintB()
{
	for(int i = 0;i < 3; ++i) {
		cout << "layer " << i << ":" << endl;
		for(int j = 0; j < 2; ++j) {
			for(int k = 0; k < 2; ++k) 
				cout << b[i][j][k] << "," ;
			cout << endl;
		}
	}
}

int main()
{

	int No = 0;
	for( int i = 0; i < 3; ++ i ) {
		a[i];
		for( int j = 0; j < 4; ++j ) {
			a[j][i];
			for( int k = 0; k < 5; ++k )
				a[i][j][k] = No ++;
			a[j][i][i];	
		}
	}
	PrintA();
	memset(a[1],-1 ,20*sizeof(int));	
	memset(a[1],-1 ,20*sizeof(int));
	PrintA(); 
	memset(a[1][1],0 ,5*sizeof(int));	
	PrintA();

	for( int i = 0; i < 3; ++ i )
		for( int j = 0; j < 2; ++j )
			for( int k = 0; k < 2; ++k )
				b[i][j][k] = 10.0/(i+j+k+1);
	PrintB();
	int n = a[0][1][2];
	double f = b[0][1][1];
	cout << "****" << endl;
	cout << n << "," << f << endl;
		
	return 0;
}