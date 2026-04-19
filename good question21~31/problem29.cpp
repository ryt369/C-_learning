#include<iostream>
#include<set>
using namespace std;

class Member{
    int id;
    int strength;
public:
    Member(){}
    Member(int x, int y): id(x), strength(y){}

    bool operator<(const Member& m) const{
        return strength < m.strength;
    }
    int GetId() const{
        return id;
    }
    int GetStrength() const{
        return strength;
    }
};

class FighterClub{
    set<Member> members;
public:
    void Add_member(Member m){
        members.insert(m);
    }

    int Find_oppo(Member m1){ //set查找快，找上下数即可，遍历会炸
        auto it = members.lower_bound(m1);

        Member best;
        int gap = 1e9;

        if(it != members.end()){
            int d = abs(it->GetStrength() - m1.GetStrength());
            gap = d;
            best = *it;
        }

        if(it != members.begin()){
            auto it2 = prev(it);
            int d = abs(it2->GetStrength() - m1.GetStrength());

            if(d < gap || (d == gap && it2->GetStrength() < m1.GetStrength())){
                best = *it2;
            }
        }

        return best.GetId();
    }
};

int main(){
    int n;
    cin >> n;

    FighterClub FC;
    FC.Add_member(Member(1, 1000000000));

    for(int i=0; i<n; i++){
        int x,y;
        cin >> x >> y;

        Member m(x,y);
        int oppo_id = FC.Find_oppo(m);

        cout << x << " " << oppo_id << endl;

        FC.Add_member(m); // ⚠️ 别忘了
    }
}
