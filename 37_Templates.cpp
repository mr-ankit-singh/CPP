/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             TEMPLATES IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Template kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek baar code likho, KISI BHI type ke liye chalao
 *  ✔ Generic programming → STL (vector<int>, vector<string>)
 *    isi par bani hai
 *  ✔ Compiler har use kiye gaye type ke liye ALAG code banata
 *    hai → "template instantiation" (compile time, no runtime
 *    cost)
 *
 *  Problem:
 *        int    maxInt(int a, int b);
 *        double maxDouble(double a, double b);   ← same logic
 *        string maxString(string a, string b);     baar baar
 *  Solution:
 *        template <typename T>
 *        T myMax(T a, T b) { return a > b ? a : b; }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FUNCTION TEMPLATE                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        template <typename T>        // ya  <class T>  (same)
 *        T func(T a, T b) { ... }
 *
 *        func(3, 5);                  // T = int  (deduce)
 *        func<double>(3, 5.5);        // T explicitly diya
 *
 *  ✔ Kai type parameters:  template <typename T, typename U>
 *  ✔ C++20 short:  auto add(auto a, auto b) { return a + b; }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  CLASS TEMPLATE                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        template <typename T>
 *        class Box {
 *            T value;
 *        public:
 *            Box(T v) : value(v) {}
 *            T get() const;
 *        };
 *        template <typename T>
 *        T Box<T>::get() const { return value; }   // bahar define
 *
 *        Box<int> b(5);
 *        Box s("hi");          // C++17 CTAD → type khud deduce
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  NON-TYPE  &  DEFAULT PARAMETERS                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        template <typename T, int N>         // N = compile-time
 *        class Array { T data[N]; };          // value
 *        Array<int, 5> a;
 *
 *        template <typename T = int>          // default type
 *        class Stack { ... };
 *        Stack<> s;                           // T = int
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  SPECIALIZATION                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Kisi KHAAS type ke liye alag code
 *
 *        template <>                          // FULL
 *        class Printer<bool> { ... };
 *
 *        template <typename T>                // PARTIAL (sirf
 *        class Printer<T*> { ... };           // class ke liye)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  IMPORTANT RULES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Template ka POORA code header (.h) mein rakho
 *    (compiler ko instantiate karne ke liye body dikhni chahiye)
 *  ✔ Template galti ka error message bahut lamba hota hai
 *    → C++20 concepts (19.2) se saaf errors
 *  ✔ typename vs class → template parameter mein same
 *  ✔ Dependent type ke aage  typename  likhna padta hai:
 *        typename T::value_type x;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  Overloading vs Template                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT              OVERLOADING           TEMPLATE
 *   ─────────────────  ────────────────────  ────────────────────
 *   Logic              har type ka alag      ek hi logic
 *   Naya type aaye     naya function likho   apne aap chalega
 *   Code size          jitne likhe           jitne use hue
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.1 : Function template basics                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

template <typename T>
T myMax(T a, T b) {
    return a > b ? a : b;
}

template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

int main() {

    cout << myMax(3, 7)                          << endl;   // int
    cout << myMax(2.5, 1.5)                      << endl;   // double
    cout << myMax(string("apple"), string("mango")) << endl;
    cout << myMax<double>(3, 4.5)                << endl;   // explicit

    string x = "first", y = "second";
    swapValues(x, y);
    cout << x << " " << y << endl;

    return 0;
}

/*
 *  Output:
 *        7
 *        2.5
 *        mango
 *        4.5
 *        second first
 *
 *  ⚠ myMax(3, 4.5) → error: T int hai ya double? (confused)
 *    Isliye myMax<double>(3, 4.5) likha
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.2 : Multiple type parameters + auto return                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

template <typename T, typename U>
auto add(T a, U b) {                  // return type compiler nikale
    return a + b;
}

// C++20 abbreviated template
auto multiply(auto a, auto b) { return a * b; }

template <typename T>
void printArray(const T arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

int main() {

    cout << add(2, 3.5)    << endl;       // int + double = double
    cout << add('A', 1)    << endl;       // char + int = int (66)
    cout << multiply(4, 2.5) << endl;

    int    a[] = {1, 2, 3};
    string s[] = {"x", "y"};
    printArray(a, 3);
    printArray(s, 2);

    return 0;
}

/*
 *  Output:
 *        5.5
 *        66
 *        10
 *        1 2 3
 *        x y
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.3 : Class template → generic Stack                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;

template <typename T>
class Stack {
    vector<T> data;
public:
    void push(const T& v) { data.push_back(v); }
    T    pop();                               // bahar define
    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }
};

template <typename T>
T Stack<T>::pop() {
    if (data.empty()) throw out_of_range("stack khaali");
    T top = data.back();
    data.pop_back();
    return top;
}

int main() {

    Stack<int> nums;
    for (int i = 1; i <= 3; ++i) nums.push(i * 10);
    cout << "int stack pop : ";
    while (!nums.empty()) cout << nums.pop() << " ";
    cout << endl;

    Stack<string> words;
    words.push("C++");
    words.push("love");
    words.push("I");
    cout << "string stack  : ";
    while (!words.empty()) cout << words.pop() << " ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        int stack pop : 30 20 10
 *        string stack  : I love C++
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.4 : Non-type parameter + default type                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename T = int, size_t N = 3>
class FixedArray {
    T data[N] = {};
public:
    T& operator[](size_t i) { return data[i]; }
    constexpr size_t size() const { return N; }
};

// Non-type parameter function mein
template <int Times>
void repeat(const char* msg) {
    for (int i = 0; i < Times; ++i) cout << msg;
    cout << endl;
}

int main() {

    FixedArray<double, 5> a;
    a[0] = 1.5; a[4] = 9.9;
    cout << "size = " << a.size() << ", a[4] = " << a[4] << endl;

    FixedArray<> b;                        // T=int, N=3
    cout << "default size = " << b.size() << endl;

    repeat<3>("Hi ");
    return 0;
}

/*
 *  Output:
 *        size = 5, a[4] = 9.9
 *        default size = 3
 *        Hi Hi Hi
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.5 : CTAD (C++17) → type khud deduce                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
using namespace std;

template <typename A, typename B>
struct Pair {
    A first;
    B second;
    Pair(A a, B b) : first(a), second(b) {}
};

int main() {

    Pair p(1, string("one"));          // Pair<int, string> likhna nahi
    cout << p.first << " = " << p.second << endl;

    vector v = {1.1, 2.2, 3.3};        // vector<double>
    cout << "vector size = " << v.size() << endl;

    pair q('x', 3.14);                 // std::pair<char, double>
    cout << q.first << " " << q.second << endl;

    return 0;
}

/*
 *  Output:
 *        1 = one
 *        vector size = 3
 *        x 3.14
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.6 : Full specialization                                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <cstring>
using namespace std;

// General version
template <typename T>
class Printer {
public:
    void print(const T& v) { cout << "Value: " << v << endl; }
};

// bool ke liye khaas version
template <>
class Printer<bool> {
public:
    void print(bool v) { cout << "Bool: " << (v ? "YES" : "NO") << endl; }
};

// Function template specialization
template <typename T>
bool isEqual(T a, T b) { return a == b; }

template <>
bool isEqual<const char*>(const char* a, const char* b) {
    return strcmp(a, b) == 0;          // address nahi, text compare
}

int main() {
    Printer<int>().print(42);
    Printer<string>().print("hello");
    Printer<bool>().print(true);

    const char* s1 = "abc";
    char buf[] = "abc";
    cout << boolalpha << "isEqual(c-strings) : "
         << isEqual<const char*>(s1, buf) << endl;
    return 0;
}

/*
 *  Output:
 *        Value: 42
 *        Value: hello
 *        Bool: YES
 *        isEqual(c-strings) : true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.7 : Partial specialization (pointer types)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename T>
struct TypeInfo {
    static void show() { cout << "normal type" << endl; }
};

template <typename T>
struct TypeInfo<T*> {                  // KOI BHI pointer type
    static void show() { cout << "pointer type" << endl; }
};

template <typename T, size_t N>
struct TypeInfo<T[N]> {                // koi bhi array
    static void show() { cout << "array of " << N << endl; }
};

int main() {
    TypeInfo<int>::show();
    TypeInfo<double*>::show();
    TypeInfo<char[10]>::show();
    return 0;
}

/*
 *  Output:
 *        normal type
 *        pointer type
 *        array of 10
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.8 : Template + operator overloading (generic)                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename T>
struct Vec2 {
    T x, y;
    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator*(T s) const           { return {x * s, y * s}; }
};

template <typename T>
ostream& operator<<(ostream& os, const Vec2<T>& v) {
    return os << "(" << v.x << ", " << v.y << ")";
}

// Generic sum → kisi bhi container / type par
template <typename Container>
auto sum(const Container& c) {
    typename Container::value_type total{};   // dependent type
    for (const auto& x : c) total = total + x;
    return total;
}

#include <vector>

int main() {
    Vec2<int>    a{1, 2}, b{3, 4};
    Vec2<double> c{0.5, 1.5};
    cout << a + b << "  " << c * 2.0 << endl;

    vector<Vec2<int>> pts = {{1, 1}, {2, 2}, {3, 3}};
    cout << "sum of points = " << sum(pts) << endl;
    return 0;
}

/*
 *  Output:
 *        (4, 6)  (1, 3)
 *        sum of points = (6, 6)
 */
