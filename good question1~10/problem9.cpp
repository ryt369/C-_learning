#include <iostream> 
#include <cstring> 
#include <cstdlib> 
#include <cstdio> 
using namespace std;
const int MAX = 110; 
class CHugeInt {
private:
    int a[210];   // 关键：❗️倒序存储❗️
    int len;      //因为是从个位开始运算的，不用手动对齐，进位也方便

public:
    // 默认构造
    CHugeInt() {
        memset(a, 0, sizeof(a));
        len = 1;
    }

    // 从字符串构造
    CHugeInt(const char *s) {
        memset(a, 0, sizeof(a));
        len = strlen(s);
        for (int i = 0; i < len; i++)
            a[i] = s[len - 1 - i] - '0';
    }                    // -'0'的ASCII码，把字符类型转化为int

    // 从int构造
    CHugeInt(int n) {
        memset(a, 0, sizeof(a));  //把一块内存都设成某个值
        len = 0;
        if (n == 0) {
            len = 1;
            return;
        }
        while (n) {
            a[len++] = n % 10;
            n /= 10;
        }
    }

    // 核心：高精度加法
    CHugeInt operator+(const CHugeInt &b) const {
        CHugeInt res;
        res.len = max(len, b.len);
        int carry = 0;

        for (int i = 0; i < res.len; i++) {
            res.a[i] = a[i] + b.a[i] + carry;
            carry = res.a[i] / 10;
            res.a[i] %= 10;
        }

        if (carry) res.a[res.len++] = carry;
        return res;
    }

    // CHugeInt + int
    CHugeInt operator+(int n) const {
        return *this + CHugeInt(n);
    }

    // int + CHugeInt
    friend CHugeInt operator+(int n, const CHugeInt &a) {
        return a + n;
    }

    // +=
    CHugeInt& operator+=(int n) {
        *this = *this + n;
        return *this;
    }

    // 前置++
    CHugeInt& operator++() {
        *this += 1;
        return *this;
    }

    // 后置++
    CHugeInt operator++(int) {
        CHugeInt temp = *this;
        *this += 1;
        return temp;
    }

    // 输出
    friend ostream& operator<<(ostream &out, const CHugeInt &x) {
        for (int i = x.len - 1; i >= 0; i--)
            out << x.a[i];
        return out;
    }
};
int  main() 
{ 
	char s[210];
	int n;

	while (cin >> s >> n) {
		CHugeInt a(s);
		CHugeInt b(n);

		cout << a + b << endl;
		cout << n + a << endl;
		cout << a + n << endl;
		b += n;
		cout  << ++ b << endl;
		cout << b++ << endl;
		cout << b << endl;
	}
	return 0;
} 