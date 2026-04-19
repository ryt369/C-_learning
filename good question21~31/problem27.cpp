#include<iostream>
#include<unordered_map>
#include<algorithm>
#include<vector>
using namespace std;
class mapvector{
    unordered_map<int,vector<int>> mv;
    public:
    void New(int id){
        mv[id]=vector<int>();
    }
    void Add(int id, int num){
        mv[id].push_back(num);
    }
    void merge(int id1, int id2){
        if(id1==id2){return ;}
        vector<int>& v1=mv[id1];vector<int>& v2=mv[id2];
        // 直接拼接（比你手写归并更简单）
        v1.insert(v1.end(), v2.begin(), v2.end());

        v2.clear();
    }
    void Unique(int id){
        vector<int>& v=mv[id]; //必需加引用，否则是拷贝，创建了新的vector
        sort(v.begin(),v.end());
        auto new_end=unique(v.begin(),v.end());
        v.erase(new_end,v.end());
    }
    void Out(int id){
        vector<int> v=mv[id];
        sort(v.begin(),v.end());
        if(v.empty()){          // ⭐关键修复
        cout << endl;
        return;
        }
        auto i=v.begin();
        for(;i<v.end(); i++){
            cout << *i;
            if(i!=v.end()-1){cout << " ";}
            else{cout << endl;}

        }
    }
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    mapvector mp;
    string cmd;

    while(n--){
        cin >> cmd;

        if(cmd == "new"){
            int id;
            cin >> id;
            mp.New(id);
        }
        else if(cmd == "add"){
            int id, num;
            cin >> id >> num;
            mp.Add(id, num);
        }
        else if(cmd == "merge"){
            int id1, id2;
            cin >> id1 >> id2;
            mp.merge(id1, id2);
        }
        else if(cmd == "unique"){
            int id;
            cin >> id;
            mp.Unique(id);
        }
        else if(cmd == "out"){
            int id;
            cin >> id;
            mp.Out(id);
        }
    }

    return 0;
}