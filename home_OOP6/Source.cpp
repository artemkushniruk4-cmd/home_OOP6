#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>  
#include <cstring>    
using namespace std;

class Vector {
    vector<int> data;

public:
    Vector() = default;
    Vector(initializer_list<int> list) : data(list) {}

    Vector operator+(const Vector& other) const {
        Vector result = *this;
        result.data.insert(result.data.end(), other.data.begin(), other.data.end());
        return result;
    }

    Vector operator-(const Vector& other) const {
        Vector result;
        for (int x : data) {
            if (std::find(other.data.begin(), other.data.end(), x) == other.data.end())
                result.data.push_back(x);
        }
        return result;
    }

    Vector operator*(const size_t& n) const {
        Vector result = *this;
        for (int& x : result.data)
            x = static_cast<int>(x * n);
        return result;
    }

    explicit operator int() const {
        int sum = 0;
        for (int x : data) sum += x;
        return sum;
    }

    explicit operator char* () const {
        stringstream ss;
        for (size_t i = 0; i < data.size(); ++i) {
            ss << data[i];
            if (i != data.size() - 1) ss << " ";
        }
        string str = ss.str();
        char* cstr = new char[str.size() + 1];
        strcpy_s(cstr, str.size() + 1, str.c_str());
        return cstr;
    }

    void pushBack(const int& value) {
        data.push_back(value);
    }

    void pushFront(const int& value) {
        data.insert(data.begin(), value);
    }

    void insert(const int& value, const size_t& index) {
        if (index <= data.size())
            data.insert(data.begin() + index, value);
    }

    void popBack() {
        if (!data.empty()) data.pop_back();
    }

    void popFront() {
        if (!data.empty()) data.erase(data.begin());
    }

    void remove(const size_t& index) {
        if (index < data.size())
            data.erase(data.begin() + index);
    }

    int find(const int& value) const {
        auto it = std::find(data.begin(), data.end(), value);
        if (it == data.end()) return -1;
        return static_cast<int>(it - data.begin());
    }

    friend ostream& operator<<(ostream& os, const Vector& v) {
        for (int x : v.data) os << x << " ";
        return os;
    }
};

int main() {
    Vector arr{ 2, 8, 5, 1, 10, 5, 9, 9, 3, 5 };
    Vector splice{ 5, 1, 10, 22, 33, 44 };

    cout << "arr + splice = " << (arr + splice) << endl;
    cout << "arr - splice = " << (arr - splice) << endl;
    cout << "arr * 2 = " << (arr * 2) << endl;

    int sum = (int)arr;
    cout << "sum(arr) = " << sum << endl;

    char* str = (char*)arr;
    cout << "char*(arr) = " << str << endl;
    delete[] str;

    arr.pushFront(100);
    arr.pushBack(200);
    arr.insert(999, 3);
    cout << "after insertions: " << arr << endl;

    arr.popFront();
    arr.popBack();
    arr.remove(2);
    cout << "after removals: " << arr << endl;

    cout << "find(9) = " << arr.find(9) << endl;

    return 0;
}
