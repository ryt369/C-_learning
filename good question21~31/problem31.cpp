#include <iostream>
#include <string>
#include <map>
#include <iterator>
#include <algorithm>
using namespace std;
// 在此处补充你的代码
template<class K,class V>
ostream & operator << (ostream & o, const pair<K,V> & p) {
    o << "(" << p.first << "," << p.second << ")";
    return o;
}                                                 
template <typename K, typename V, class Cmp= greater<K> > //题目要求从大到小用greater
class MyMultimap{
    multimap <K,V,Cmp> mp;
    public:
    typedef typename multimap<K,V,Cmp>::iterator iterator;
    iterator begin(){return mp.begin();}
    iterator end(){return mp.end();}
    iterator find(K k){return mp.find(k);}
    void insert(pair<K, V> p){mp.insert(p);}
    void clear(){mp.clear();}
    void Set(K k, V v){
        auto range=mp.equal_range(k);//返回开头结尾两个迭代器的pair
        for(auto it=range.first; it!=range.second; ++it){
            it->second=v;
        }
    }
};
struct Student 
{
	string name;
	int score;
};
template <class T>
void Print(T first,T last) {
	for(;first!= last; ++ first)
		cout << * first << ",";
	cout << endl;
}
int main()
{
	
	Student s[] = { {"Tom",80},{"Jack",70},
					{"Jone",90},{"Tom",70},{"Alice",100} };
	
	MyMultimap<string,int> mp;
	for(int i = 0; i<5; ++ i)
		mp.insert(make_pair(s[i].name,s[i].score));
	Print(mp.begin(),mp.end()); //按姓名从大到小输出

	mp.Set("Tom",78); //把所有名为"Tom"的学生的成绩都设置为78
	Print(mp.begin(),mp.end());
	
	
	
	MyMultimap<int,string,less<int> > mp2;
	for(int i = 0; i<5; ++ i) 
		mp2.insert(make_pair(s[i].score,s[i].name));
	
	Print(mp2.begin(),mp2.end()); //按成绩从小到大输出
	mp2.Set(70,"Error");          //把所有成绩为70的学生，名字都改为"Error"
	Print(mp2.begin(),mp2.end());
	cout << "******" << endl;
	
	mp.clear();
	
	string name;
	string cmd;
	int score;		
	while(cin >> cmd ) {
		if( cmd == "A") {
			cin >> name >> score;
			if(mp.find(name) != mp.end() ) {
				cout << "erroe" << endl;
			}
			mp.insert(make_pair(name,score));
		}
		else if(cmd == "Q") {
			cin >> name;
			MyMultimap<string,int>::iterator p = mp.find(name);
			if( p!= mp.end()) {
				cout << p->second << endl;
			}
			else {
				cout << "Not Found" << endl; 
			}		
		}
	}
	return 0;
}