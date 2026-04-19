#include <iostream>
#include <vector>
#include<algorithm>
#include <string>
#include <iomanip>

using namespace std;

// 武士名字数组，方便通过索引访问
string warriorNames[5] = { "dragon", "ninja", "iceman", "lion", "wolf" };

class Fighter;
//武器基类
class Weapon{
    public:
    int type; // 0/1/2分别代表sword/bomb/arrow
    int used_time; //arrow的使用次数，初始为0，使用一次加1，剩余使用次数=2-used_time
    Weapon(int t): type(t), used_time(0){}
};
  


//武器列表
string weapons[3]={"sword","bomb","arrow"};

//控制每个士兵得到武器的函数(x为武器编号，y是战士伤害值)
Weapon* GetWeapon(int id){ 
    return new Weapon(id%3);
}

//武器库类
class WeaponsInventory{
    public:
    vector<Weapon*> ws; //武器队列，存武器的指针

    //添加武器到武器库
    void AddWeapon(Weapon* w){
        if(ws.size()<10){
        ws.push_back(w);

    }
    } 
    //报告武器情况
    void ReportWeapons(){
        if(ws.empty()){
            cout << "no weapon";
            return;
        }
        int count[3]={0}; 
        for(Weapon* w: ws){
            count[w->type]++;
        }
        for(int i=0; i<3; i++){
            if(count[i]>0){
                cout << count[i] << " " << weapons[i];
                if(i!=2){cout << " ";}
            }
        }
    } 
};
//武士基类
class Fighter{
    public:
        int id;
        double attack; //攻击力
        int health;
        string side;   //武士的阵营(蓝方/红方)
        string race;
        int loyalty;
    
        WeaponsInventory wq;  //武器队列(存武器的指针)
        //构造函数
        Fighter(int i, int h, string c, string r, int a): id(i), health(h), side(c), race(r),attack(a){
            Weapon* w=GetWeapon(id%3);
            wq.AddWeapon(w);
        }
        Fighter(int i, int h, string c, string r, int a, int l): id(i), health(h), side(c), race(r),attack(a), loyalty(l) {
                Weapon* w=GetWeapon(id%3);
                wq.AddWeapon(w);
        }
        int Gethealth(){return health;}             //获取战士生命值
        double GetAttack(){return attack;}          //获取战士攻击力
        int GetId(){return id;}                     //获取战士编号
        string GetRace(){return race;}              //获取战士种族
        string GetSide(){return side;}              //获取战士阵营
        int Getloyalty(){return loyalty;}           //获取战士忠诚度(仅对lion有)

        bool HaveWeapon(){return !wq.ws.empty();}   //是否还有武器
        WeaponsInventory& GetWq(){return wq;}       //获取武器库，一定要返回引用，确保能真正修改
        Weapon* LoseWeapon(){                       //失去武器的函数
            if(this->HaveWeapon()){
                return wq.ws.front();
            }else{return nullptr;}
        }
        
        bool IsDead(){return health<=0;}            //战士是否挂了
        void Take_damage(double d){health-=d;}      //受到伤害
        void SortInventory(){                            //战斗前武器排序，sword < bomb < arrow，arrow用过的排在后面
            sort(wq.ws.begin(), wq.ws.end(), [](Weapon* a, Weapon* b) {
                if (a->type != b->type) return a->type < b->type; 
                if (a->type == 2) return a->used_time == 0; // arrow没用过的排在前面
                return false;
            });
        }
        
        
        virtual void yell(int hour, int minute){}   //基类的欢呼啥也不干(dragon的有欢呼内容)
        virtual void march(){}  //基类的前进啥也不干(iceman的会掉血)
        virtual void rob(Fighter* enemy, int Cityid, int hour, int minute){}    //基类的抢夺啥也不干(wolf类会抢夺别人的武器)
        virtual ~Fighter(){}
};

class dragon :public Fighter{
    double morale;
    public:
    dragon(int i, int h, string c, string r, int a): Fighter(i,h,c,r,a) {
        string name=weapons[id%3];
        wq.ws.push_back(GetWeapon(id%3));
        morale=0;  //默认为0,记得改
    }
    double& GetMorale(){return morale;}
    int SayWeapon(){
        Weapon* w1=wq.ws.front();
        return w1->type;
    }
    void yell(int hour, int minute) override{
        cout << setfill('0') << setw(3) << hour << ":" << setw(2) << setfill('0') << minute << " " 
        << side << " " << race << " " << id;
    }
    friend class Headquarter;
};

class ninja: public Fighter{
     
     friend class Headquarter;
     public:
     ninja(int id, int h, string c, string r, int a): Fighter(id,h,c,r,a) {
        Weapon* w1;
        Weapon* w2;
        w1=GetWeapon(id%3);
        w2=GetWeapon((id+1)%3);
        wq.ws.push_back(w1);wq.ws.push_back(w2);
    }
    int SayWeapon1(){Weapon* w1=wq.ws.front();return w1->type;}
    int SayWeapon2(){Weapon* w2=wq.ws.front();return w2->type;}
};

class iceman:public Fighter{
    
    public:
    friend class Headquarter;
    iceman(int id, int h,string c, string r, int a): Fighter(id,h,c,r,a){
        Weapon* w;
        w=GetWeapon(id%3);
        wq.ws.push_back(w);
    }
    void march() override{
        health-=health*1/10;
    }
    int SayWeapon(){Weapon* w=wq.ws.front();return w->type;}
};

class lion:public Fighter{
    
    public:
    friend class Headquarter;
    lion(int id, int h, int loy, string c, string r, int a): Fighter(id,h,c,r,a, loy) {}
};

class wolf:public Fighter{
    public:
    friend class Headquarter;
    wolf(int id, int h, string c, string r, int a):Fighter(id,h,c,r,a){}

    void rob(Fighter* enemy, int cityId, int hour, int minute) override {
        if(enemy == nullptr || enemy->GetRace() == "wolf") return;
        enemy->SortInventory();
        auto& ews = enemy->GetWq().ws;
        if(ews.empty()) return;
    
        int targetType = ews[0]->type;
        int count = 0;  // 记录抢了几件
    
        auto it = ews.begin();
        while(it != ews.end() && (*it)->type == targetType) {
            if(wq.ws.size() >= 10) break;
            wq.ws.push_back(*it);
            it = ews.erase(it);
            count++;
        }
    
        if(count > 0) {
            //用printf写输出似乎更方便点
            printf("%03d:%02d %s wolf %d took %d %s from %s %s %d in city %d\n",
                hour, minute,
                side.c_str(), id,
                count, weapons[targetType].c_str(),
                enemy->GetSide().c_str(), enemy->GetRace().c_str(), enemy->GetId(),cityId);
        }
    }
};

// 战斗核心函数
void ExecuteAttack(Fighter* attacker, Fighter* victim, int& weaponIdx) {
    auto& v = attacker->wq.ws;
    Weapon* w = v[weaponIdx];
    int force = attacker->GetAttack();
    
    // 所有的计算逻辑都在这里，不再分布在各个类里
    if (w->type == 0) { // sword
        victim->Take_damage(force * 2 / 10);
        // 不消失，不用处理 vector，weaponIdx 在外层递增
    } 
    else if (w->type == 1) { // bomb
        int dmg = force * 4 / 10;
        victim->Take_damage(dmg);
        if (attacker->GetRace() != "ninja") attacker->Take_damage(dmg / 2);
        
        delete w; 
        v.erase(v.begin() + weaponIdx);
        weaponIdx--; // 抵消外层的 weaponIdx++，因为 vector 缩短了
    }
    else if (w->type == 2) { // arrow
        victim->Take_damage(force * 3 / 10);
        w->used_time++;
        if (w->used_time >= 2) {
            delete w;
            v.erase(v.begin() + weaponIdx);
            weaponIdx--; 
        }
    }
}

class City{
    protected:
    City* next;
    City* prev;
    int id;
    public:
    Fighter* red;
    Fighter* blue;
    string redRace, blueRace;
    int redId, blueId;
    City*& GetPrev(){return prev;}
    City*& GetNext(){return next;}
    int result;  //指示战斗结果，0->都没死，1->红死了，2->蓝死了，3->都死了

    //战斗前准备(武器排好序，方便抢夺 )
    void Prepare(){red->SortInventory();blue->SortInventory();}

    //查看此时的伤亡情况：0->都没死，1->红死了，2->蓝死了，3->都死了(和开战函数配合使用)
    int Check(){
        int result=0;
        if(blue->IsDead() && red->IsDead()){
            result=3;
            delete blue;delete red;
            blue=nullptr; red=nullptr;

        }
        else if(blue->IsDead()){result=2;delete blue;blue=nullptr;}
        else if(red->IsDead()){result=1;delete red;red=nullptr;}
        return result;
    }


void ReportResult(int hour, int minute){
    if(result==0){
        printf("%03d:%02d both red %s %d and blue %s %d were alive in city %d\n",
            hour, minute, redRace.c_str(), redId, blueRace.c_str(), blueId, id);
    }
    else if(result==1){
        // red死了，用blue的当前生命值（blue还活着）
        printf("%03d:%02d blue %s %d killed red %s %d in city %d remaining %d elements\n",
            hour, minute, blueRace.c_str(), blueId, redRace.c_str(), redId, id, blue->Gethealth());
    }
    else if(result==2){
        printf("%03d:%02d red %s %d killed blue %s %d in city %d remaining %d elements\n",
            hour, minute, redRace.c_str(), redId, blueRace.c_str(), blueId, id, red->Gethealth());
    }
    else{
        printf("%03d:%02d both red %s %d and blue %s %d died in city %d\n",
            hour, minute, redRace.c_str(), redId, blueRace.c_str(), blueId, id);
    }
}
    //看是否有lion逃跑，决定要不要输出
    bool IsEscape(){
        if(red->GetRace()=="lion" || blue->GetRace()=="lion"){
            if(red->Getloyalty()<=0 || blue->Getloyalty()<=0){
                return true;
            }
        }
        else{return false;}
    }
    //控制lion逃跑的输出及操作(前还需输出时间)
    void Lion_Escape(int hour, int minute){
        if(red!=nullptr && red->GetRace()=="lion"){
            if(red->Getloyalty()<=0){
                cout << setfill('0') << setw(3) << hour << ":" << setw(2) << setfill('0') << minute << " " ;
                cout << "red lion " << red->GetId() << "ran away" << endl;
                red=nullptr;
            }
        }
        else if(blue!=nullptr && blue->GetRace()=="lion"){
            if(blue->Getloyalty()<=0){
                cout << setfill('0') << setw(3) << hour << ":" << setw(2) << setfill('0') << minute << " " ;
                cout << "blue lion " << blue->GetId() << "ran away" << endl;
                blue=nullptr;
            }
        }
        else{return ;}
    }



    void DragonYell(int hour, int minute){
        if(red!=nullptr && red->GetRace()=="dragon" && !red->IsDead()){
            red->yell(hour,minute);
            cout << " yelled in city " << id << endl;
        }
        if(blue!=nullptr && blue->GetRace()=="dragon" && !blue->IsDead()){
            blue->yell(hour,minute);
            cout << " yelled in city " << id << endl;
        }
    }

    //武士报告情况
    void EveryFighterReport(int hour, int minute, Fighter* f){
        cout << setw(3) << setfill('0') << hour << ":" << setw(2) << setfill('0') << minute << " " <<
        f->GetSide() << " " << f->GetRace() <<  " " << f->GetId() <<" has ";
        f->GetWq().ReportWeapons();
        cout << " and " << f->Gethealth() << " elements" << endl;
    }
};




class Headquarter : public City{
private:
    int health;          // 剩余生命元
    string color;        // 司令部颜色
    int totalCount;      // 总武士数量
    int order[5];        // 制造顺序索引
    int curIndex;        // 当前尝试制造第几个
    int counts[5];       // 每种武士的数量统计
    int costs[5];        // 每种武士消耗的生命元
    bool isStopped;      // 是否已经停止制造
    int damages[5];      //每个武士的伤害值

public:
    Headquarter(string c, int m, int ord[], int co[], int ds[]) {
        color = c;
        health = m;
        totalCount = 0;
        curIndex = 0;
        isStopped = false;
        for (int i = 0; i < 5; ++i) {
            order[i] = ord[i];
            costs[i] = co[i];  //战士的花费(也是初始生命值)
            damages[i]=ds[i];
            counts[i] = 0;
        }
        Fighter* fighters[2];
    }
    int GetHealth(){return health;}
    //创建并输出让每个武士的特别输出(创建一定要new，记得武士死的时候delete)
    void Create_and_Print(int n){  //完全基于costs的顺序是dragon, ninja, iceman, lion, wolf
            if(n==0){
                dragon* f=new dragon(totalCount, costs[0], color, "dragon",damages[0]);
                if(color=="red"){red=f;}   //直接赋值没问题，会让Fighter*的指针指向内存中的dragon
                else{blue=f;}              //当调用虚函数时可以正确执行(这就是动态多态的原理)
                f->GetMorale()=(double)health/costs[n];
            }
            if(n==1){
                ninja* n=new ninja(totalCount,costs[1],color, "ninja",damages[1]);
                if(color=="red"){red=n;}
                else{blue=n;}
            }
            if(n==2){
                iceman* i=new iceman(totalCount,costs[2], color, "iceman",damages[2]);
                if(color=="red"){red=i;}
                else{blue=i;}
            }
            if(n==3){
                lion* l=new lion(totalCount, costs[3], health, color, "lion",damages[3]);
                cout << "It's loyalty is " << l->loyalty <<endl;
                if(color=="red"){red=l;}
                else{blue=l;}
            }
            if(n==4){
                wolf* w=new wolf(totalCount, costs[4], color, "wolf",damages[4]);
                if(color=="red"){red=w;}
                else{blue=w;}
            }    
        }
    
    // 尝试制造武士，成功返回true，彻底无法制造返回false
    bool produce(int hour, int minute) {
        if (isStopped) return false;

        // 尝试一轮，看是否能造出武士
        int tried = 0;
        while (1) {
            int typeIdx = order[curIndex];
            if (health >= costs[typeIdx]) {
                // 成功制造
                health -= costs[typeIdx];
                totalCount++;
                counts[typeIdx]++;
                
                // 格式化输出：000 red iceman 1 born with strength 5,1 iceman in red headquarter
                cout << setfill('0') << setw(3) << hour << ":" << setw(2) << setfill('0') << minute << " " 
                << color << " " << warriorNames[typeIdx] << " " << totalCount << " born" << endl;
        
                Create_and_Print(typeIdx);
                curIndex = (curIndex + 1) % 5;
                return true;
            }
            else{break;}
            
        }

        // 如果五种都试过了都不行
        isStopped = true;
        cout << setfill('0') << setw(3) << hour << ":" << setw(2) << setfill('0') << minute << color << " headquarter stops making warriors" << endl;
        return false;
    }

    bool stopped() { return isStopped; }
    bool Ended(){
                if(color=="red" && blue!=nullptr){return true;}
                if(color=="blue" && red!=nullptr){return true;}
                else{return false;}
            }
    bool Occupied(){
        if(color=="red" && blue!=nullptr){return true;}
        else if(color=="blue" && red!=nullptr){return true;}
        else{return false;}
    }
    //指示哪一方占领了哪一方的基地，返回的为占领对方基地的武士
    Fighter* WhoOcupy(){
        if(color=="red" && blue!=nullptr){return blue;}
        else if(color=="blue" && red!=nullptr){return red;}
    }
    //被占领后的播报输出
    void AnnounceOccupied(int hour, int minute){
        Fighter* f=WhoOcupy();
        string c;
        if(color=="red"){c="blue";}
        else{c="red";}
        cout << setw(3) << setfill('0') << hour << ":" 
        << setw(2) << setfill('0') << minute << " "
        << c << f->GetRace() << " " << f->GetId() << " reached " << color << " headquarter with " <<
        f->Gethealth() << " elements and force " << f->GetAttack() << endl;

    }
};

//初始化城市群的函数
void Init_cities(City** cities, int N){
    for(int i=0; i<N+2; i++){
            if(i==0){
                City*& c=cities[i]->GetPrev();
                c=nullptr;
            }
            else if(i!=0){
                City*& prev=cities[i]->GetPrev();
                prev=cities[i-1];
            }
            if(i==N+1){
                City*& c=cities[i]->GetNext();
                c=nullptr;
            }
            else if(i!=N+1){
                City*& next= cities[i]->GetNext();
                next=cities[i+1];
            }
        }
}

//控制移动的函数
void Move(City** cities, int N, int hour, int minute){
    // 红武士向右移动，从右往左遍历防止重复移动
    for (int i = N; i >= 0; i--) {
        if (cities[i]->red != nullptr) {
            Fighter* cur = cities[i]->red;
            cur->march();  // 保证iceman动的时候掉血
            cities[i+1]->red = cities[i]->red;
            cities[i]->red = nullptr;
            if(i+1 == N+1) {
                printf("%03d:%02d red %s %d reached blue headquarter with %d elements and force %.0f\n",
                    hour, minute, cur->GetRace().c_str(), cur->GetId(),
                    cur->Gethealth(), cur->GetAttack());
            } else {
                printf("%03d:%02d red %s %d marched to city %d with %d elements and force %.0f\n",
                    hour, minute, cur->GetRace().c_str(), cur->GetId(),
                    i+1, cur->Gethealth(), cur->GetAttack());
            }
        }
    }
    // 蓝武士向左移动
    for (int i = 1; i <= N+1; i++) {
        if (cities[i]->blue != nullptr) {
            Fighter* cur = cities[i]->blue;
            cur->march();  // iceman掉血
            cities[i-1]->blue = cities[i]->blue;
            cities[i]->blue = nullptr;
            if(i-1 == 0) {
                printf("%03d:%02d blue %s %d reached red headquarter with %d elements and force %.0f\n",
                    hour, minute, cur->GetRace().c_str(), cur->GetId(),
                    cur->Gethealth(), cur->GetAttack());
            } else {
                printf("%03d:%02d blue %s %d marched to city %d with %d elements and force %.0f\n",
                    hour, minute, cur->GetRace().c_str(), cur->GetId(),
                    i-1, cur->Gethealth(), cur->GetAttack());
            }
        }
    }
}

//司令部报告生命源数量
void EndPrint(int hour, int minute, Headquarter* red, Headquarter* blue){
    cout << setw(3) << setfill('0') << hour << ":" << setw(2) << setfill('0') << minute << " " <<
    red->GetHealth() << " elements in red headquarter" << endl;
    cout << setw(3) << setfill('0') << hour << ":" << setw(2) << setfill('0') << minute << " " <<
    blue->GetHealth() << " elements in blue headquarter" << endl;
}

struct BattleResult {
    int winner; // 0:平局, 1:红胜, 2:蓝胜, 3:同归于尽
};

// 战斗前的武器排序准则(用过的排前面，sword < bomb < arrow)
void SortForBattle(vector<Weapon*>& v) {
    sort(v.begin(), v.end(), [](Weapon* a, Weapon* b) {
        if (a->type != b->type) return a->type < b->type; // sword(0) < bomb(1) < arrow(2)
        if (a->type == 2) return a->used_time == 1; // arrow用过的(剩余1次)排在前面
        return false;
    });
}

//武士决斗的函数，返回战斗结果
BattleResult ConductBattle(Fighter* red, Fighter* blue, int cityId) {
    // 1. 战斗前准备：如果没有武器，直接平局
    if (!red->HaveWeapon() && !blue->HaveWeapon()) return {0};

    // 2. 初始排序
    SortForBattle(red->wq.ws);
    SortForBattle(blue->wq.ws);

    int redIdx = 0, blueIdx = 0;
    bool redAttacker = (cityId % 2 != 0); // 奇数红先攻，偶数蓝先攻

    while (true) {
        // 记录回合开始前的状态，用于判断平局
        int pre_rhp = red->Gethealth(), pre_bhp = blue->Gethealth();
        int pre_rws = red->wq.ws.size(), pre_bws = blue->wq.ws.size();
        // 这里还需要更精细的逻辑记录arrow的使用次数状态...

        // 轮流攻击逻辑
        if (redAttacker) {
            if (!red->wq.ws.empty()) {
                ExecuteAttack(red, blue, redIdx);
                redIdx = (red->wq.ws.empty()) ? 0 : (redIdx + 1) % red->wq.ws.size();
            }
            if (blue->Gethealth() <= 0 || red->Gethealth() <= 0) break;

            if (!blue->wq.ws.empty()) {
                ExecuteAttack(blue, red, blueIdx);
                blueIdx = (blue->wq.ws.empty()) ? 0 : (blueIdx + 1) % blue->wq.ws.size();
            }
        } else {
            if (!blue->wq.ws.empty()) {
                ExecuteAttack(blue, red, blueIdx);
                blueIdx = (blue->wq.ws.empty()) ? 0 : (blueIdx + 1) % blue->wq.ws.size();
            }
            if (red->health <= 0 || blue->health <= 0) break;

            if (!red->wq.ws.empty()) {
                ExecuteAttack(red, blue, redIdx);
                redIdx = (red->wq.ws.empty()) ? 0 : (redIdx + 1) % red->wq.ws.size();
            }
        }

        // 3. 平局判定：如果一轮攻击后，双方血量和武器状态都没变，跳出循环
        if (red->Gethealth() == pre_rhp && blue->Gethealth() == pre_bhp && 
            red->wq.ws.size() == pre_rws && blue->wq.ws.size() == pre_bws) {
            return {0};
        }
        if (red->Gethealth() <= 0 || blue->Gethealth() <= 0) break;
    }

}

//赢者抢走输家武器的操作
void WinnerTake(BattleResult r, City* c, int cityId, int hour, int minute){
    if(r.winner==0 || r.winner==3){return;}
    else if(r.winner==1){
        //红胜，红抢蓝
        c->red->rob(c->blue, cityId, hour, minute);
    }
    else if(r.winner==2){
        //蓝胜，蓝抢红
        c->blue->rob(c->red, cityId, hour, minute);
    }
}


int main() {
    int cases;
    cin >> cases;
    for (int t = 1; t <= cases; ++t) {
        int M; cin >> M; //司令部初始生命源
        int N; cin >> N; //司令部之间的城市个数
        int K; cin >>K;  //lion每走一步，忠诚度降低多少
        int T; cin >>T;  //到时间T为止结束
       

        int initCosts[5]; // dragon, ninja, iceman, lion, wolf (也是初始生命值)
        for (int i = 0; i < 5; ++i) cin >> initCosts[i];

        int damages[5];   //gragon ninja iceman lion wolf的攻击力
        for(int i=0; i<5; i++){cin >> damages[i];}  
        // 制造顺序映射到 warriorNames 的索引
        int redOrder[5] = { 2, 3, 4, 1, 0 }; // iceman, lion, wolf, ninja, dragon
        int blueOrder[5] = { 3, 0, 1, 2, 4 }; // lion, dragon, ninja, iceman, wolf

        Headquarter red("red", M, redOrder, initCosts, damages);
        Headquarter blue("blue", M, blueOrder, initCosts, damages);

        City* cities[N+2]; //城市(0是红军司令部，N+1是蓝军司令部)
        cities[0]=&blue;cities[N+1]=&red;
        Init_cities(cities,N);

        cout << "Case :" << t << endl;

        int time=0;

        for(time ;time<T; time++){
            int hour=time/60;
            int minute=time%60;
            switch(minute){
                case 0:
                    red.produce(hour,minute);
                    blue.produce(hour,minute);
                    break;
                case 5:
                    for(int i=1; i<N+1; i++){
                        cities[i]->Lion_Escape(hour,minute);
                    }
                    break;
                case 10:
                    Move(cities,N,hour,minute);
                    break;
                case 35:
                    for(int i = 1; i <= N; i++) {
                        if(cities[i]->red != nullptr && cities[i]->blue != nullptr) {
                            cities[i]->red->rob(cities[i]->blue, i, hour, minute);
                            cities[i]->blue->rob(cities[i]->red, i, hour, minute);
                        }
                    }
                    break;
                case 40:
                    for(int i=0; i<=N; i++){
                        ConductBattle(cities[i]->red, cities[i]->blue, i);
                        cities[i]->ReportResult(hour,minute);
                    }
                    for(int i=0; i<=N; i++){
                        cities[i]->DragonYell(hour,minute);
                    }
                    break;
                
                case 50 :
                    EndPrint(hour,minute,&red,&blue);
                    break;
                case 55 :
                    for(int i=0; i<N+2; i++){
                        Fighter* cur1=cities[i]->red;
                        Fighter* cur2=cities[i]->blue;
                        if(cur1!=nullptr){cities[i]->EveryFighterReport(hour,minute,cur1);}
                        if(cur2!=nullptr){cities[i]->EveryFighterReport(hour,minute,cur2);}
                        else{continue;}
                    }
                    break;
            }
            if(red.Occupied() || blue.Occupied()){break;}
        }
    }
    return 0;
}




