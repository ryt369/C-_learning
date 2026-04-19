#include<iostream>
#include<set>
using namespace std;

class MySet{
    multiset<int> ms;
    set<int> recording; //记录元素是否曾被加入ms
    public:
    MySet(){};
    void Add(int x){
        ms.insert(x);
        recording.insert(x);
        int count=ms.count(x);
        cout << count << endl;
    }
    void Del(int x){
        cout << ms.count(x) << endl;
        ms.erase(x);
    }
    void Ask(int x){
        int num=ms.count(x);
        int exist=recording.count(x);
        if(exist==0){cout << 0 << " ";}
        else{cout << 1 << " ";}
        cout << num << endl;
    }
};

int main(){
    int n;
    cin >> n;
    MySet MySet;
    for(int i=0; i<n; i++){
        string s;
        cin >> s;
        if(s=="add"){
            int x;
            cin >> x;
            MySet.Add(x);
        }
        else if(s=="ask"){
            int x;
            cin >> x;
            MySet.Ask(x);
        }
        else if(s=="del"){
            int x;
            cin >> x;
            MySet.Del(x);
        }
    }
}