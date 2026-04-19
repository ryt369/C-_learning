#include <iostream>
using namespace std;
// 在此处补充你的代码
class Animal{
    public:
    static int number;
    Animal(){}
    virtual ~Animal(){
    }//必需写成virtual，否则用Animal初始化的类
    //析构后，将不会调用具体子类的析构函数
};
int Animal :: number=0;  //类外初始化
class Dog: public Animal{
    public:
    static int number;
    Dog(){
        Animal::number++;
        Dog::number++;
    }
    ~Dog(){
        Animal::number--;
        Dog::number--;
    }
};
int Dog :: number=0;

class Cat: public Animal{
    public:
    static int number;
    Cat(){
        Animal::number++;
        Cat::number++;
    }
    ~Cat(){
        Animal::number--;
        Cat::number--;
    }
};
int Cat :: number=0;

void print() {
	cout << Animal::number << " animals in the zoo, " << Dog::number << " of them are dogs, " << Cat::number << " of them are cats" << endl;
}

int main() {
	print();
	Dog d1, d2;
	Cat c1;
	print();
	Dog* d3 = new Dog();
	Animal* c2 = new Cat;
	Cat* c3 = new Cat;
	print();
	delete c3;
	delete c2;
	delete d3;
	print();
}