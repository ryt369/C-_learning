#include<iostream>
#include<map>
#include<set>
using namespace std;

int main(){
    int n;
    cin >> n;

    map<int, set<int>> mp;
    mp[1000000000].insert(1);

    for(int i=0;i<n;i++){
        int id, s;
        cin >> id >> s;

        int best_id = -1;
        int gap = 1e9;

        auto it = mp.lower_bound(s);

        // 右边
        if(it != mp.end()){
            int d = abs(it->first - s);
            gap = d;
            best_id = *it->second.begin(); // 最小id
        }

        // 左边
        if(it != mp.begin()){
            auto it2 = prev(it);
            int d = abs(it2->first - s);

            int cand_id = *it2->second.begin();

            if(d < gap || (d == gap && cand_id < best_id)){
                gap = d;
                best_id = cand_id;
            }
        }

        cout << id << " " << best_id << endl;

        mp[s].insert(id);
    }
}