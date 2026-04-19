#include <iostream>
using namespace std;
class MyCin
{
// 在此处补充你的代码
//while(cin>>x)可以成功的本质：
public:
    MyCin(){}
    bool flag=true;
    MyCin& operator>>( int& x){
        if(!flag) return *this;  // 已经遇到过-1，直接跳过不读
        cin >> x;
        if(x == -1) flag = false;
        return *this;
    }
    operator bool(){
        return flag;
    }//这样写可以在需要时自动把MyCin类型转换为bool类型
};
int main()
{
    MyCin m;
    int n1,n2;
    while( m >> n1 >> n2) 
        cout  << n1 << " " << n2 << endl;
    return 0;
}