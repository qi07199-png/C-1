#include <iostream>
using namespace std;

class Point {
private:
    int x, y;

public:
    Point(int a = 0, int b = 0) : x(a), y(b) {}

    // 前缀自增：先修改，再返回当前对象的引用
    Point& operator++() {
        ++x;
        ++y;
        return *this;
    }

    // 后缀自增：保存并返回修改前的值
    Point operator++(int) {
        Point old = *this;
        ++(*this);
        return old;
    }

    // 前缀自减
    Point& operator--() {
        --x;
        --y;
        return *this;
    }

    // 后缀自减
    Point operator--(int) {
        Point old = *this;
        --(*this);
        return old;
    }

    void show() const {
        cout << "(" << x << ", " << y << ")";
    }
};

void showResult(const char* op, const Point& result, const Point& p) {
    cout << op << " returns ";
    result.show();
    cout << ", p = ";
    p.show();
    cout << endl;
}

int main() {
    Point p(2, 3), result;
    cout << "Initial p = ";
    p.show();
    cout << endl;

    result = ++p;
    showResult("++p", result, p);
    result = p++;
    showResult("p++", result, p);
    result = --p;
    showResult("--p", result, p);
    result = p--;
    showResult("p--", result, p);
    return 0;
}
