#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class MyString {
    char * p;
public:
    MyString(const char * s) {
        if(s) {
            p = new char[strlen(s) + 1];
            strcpy(p, s);
        } else p = NULL;
    }
    ~MyString() { if(p) delete [] p; }
    // 拷贝构造函数
    MyString(const MyString& s) {
        if(s.p) {
            p = new char[strlen(s.p) + 1];
            strcpy(p, s.p);
        } else p = NULL;
    }

    // 赋值运算符 (对象之间)
    MyString& operator=(const MyString& s) {
        if(this == &s) return *this;
        if(p) delete [] p;
        if(s.p) {
            p = new char[strlen(s.p) + 1];
            strcpy(p, s.p);
        } else p = NULL;
        return *this;
    }

    // 赋值运算符 (字符串赋值)
    MyString& operator=(const char* s) {
        if(p) delete [] p;
        if(s) {
            p = new char[strlen(s) + 1];
            strcpy(p, s);
        } else p = NULL;
        return *this;
    }

    // Copy函数也要安全，先看p有没有空间
    void Copy(const char* str1) {
        if(p) delete [] p;
        if(str1) {
            p = new char[strlen(str1) + 1];
            strcpy(p, str1);
        } else p = NULL;
    }



    // 修正：一定要用 const MyString&
    friend ostream& operator<<(ostream& os, const MyString& ms);
};

ostream& operator<<(ostream& os, const MyString& ms) {
    if(ms.p) os << ms.p;
    return os;
}

int main() {
    char w1[200], w2[100];
    while(cin >> w1 >> w2) {
        MyString s1(w1), s2 = s1;
        MyString s3(NULL);
        s3.Copy(w1);
        cout << s1 << "," << s2 << "," << s3 << endl;

        s2 = w2;    //赋值不同于初始化，必需重载" = "
        s3 = s2;
        s1 = s3;
        cout << s1 << "," << s2 << "," << s3 << endl;
    }
    return 0;
}