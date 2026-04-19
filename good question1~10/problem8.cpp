#include <iostream>
#include <cstring>
using namespace std;

class Array2 {
// 在此处补充你的代码
int m;
int n;
int *matrix;
public:
    Array2():m(0), n(0){matrix=nullptr;}
    Array2(int x, int y) :m(x),n(y){
        matrix=new int [x*y];
    }
    Array2(Array2& arr){  //深拷贝
        if(arr.matrix==nullptr){cerr << "NUll ptr" <<endl;}
        m=arr.m;n=arr.n;
        matrix=new int [m*n];
        for(int i=0; i<m*n; i++){
            matrix[i]=arr.matrix[i];
        }
    }
    ~Array2(){delete[] matrix;}
    Array2& operator=(const Array2& arr) {
    if(this == &arr) return *this;  // 防止自赋值
    delete[] matrix;  // 先释放原来的
    m = arr.m;
    n = arr.n;
    matrix = new int[m * n];
    for(int i = 0; i < m * n; i++) {
        matrix[i] = arr.matrix[i];
    }
    return *this;
}
    int& operator()(int x, int y){ 
        return matrix[x*n+y];   //0开始的x不用先-1
    }
    class Row{
        int* row;
        public:
            Row(int* r):row(r){}
            int& operator[](int j){
                return row[j];
            }
    };
    Row operator[](int x){  //规定重载[]只能有一个参数
        return Row (matrix+x*n);   //想实现二维[][]访问，必需在定义一个row类
    }
};

int main() {
    Array2 a(3,4);
    int i,j;
    for(  i = 0;i < 3; ++i )
        for(  j = 0; j < 4; j ++ )
            a[i][j] = i * 4 + j;
    for(  i = 0;i < 3; ++i ) {
        for(  j = 0; j < 4; j ++ ) {
            cout << a(i,j) << ",";
        }
        cout << endl;
    }
    cout << "next" << endl;
    Array2 b;     b = a;//有这种操作就必须把=重载成深拷贝，防止delete同一块内存两次
    for(  i = 0;i < 3; ++i ) {
        for(  j = 0; j < 4; j ++ ) {
            cout << b[i][j] << ",";
        }
        cout << endl;
    }
    return 0;
}