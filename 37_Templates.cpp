/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             TEMPLATES IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        int    maxInt(int a, int b)          { return a > b ? a : b; }
 *        double maxDouble(double a, double b) { return a > b ? a : b; }
 *        string maxString(string a, string b) { return a > b ? a : b; }
 *
 *  ✔ Logic bilkul same hai, sirf TYPE badal raha hai. Har naye type ke
 *    liye copy-paste karna = bore + bugs (ek me fix kiya, baaki bhool
 *    gaye).
 *
 *  What is a template?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a template is a BLUEPRINT for a function or a class,
 *    with the TYPE left as a blank (a parameter like T). The compiler
 *    fills in the blank for every type you actually use.
 *  ✔ Simple words me: template ek "saancha" (mould) hai. Usme int daalo
 *    to int wala function banega, string daalo to string wala.
 *  ✔ STL poori isi par bani hai: vector<int>, vector<string>,
 *    map<string, int> …
 *
 *  How it works: INSTANTIATION (at compile time)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        template <typename T>                 you write ONE blueprint
 *        T myMax(T a, T b) { ... }
 *                 │
 *        myMax(3, 7)        ──► compiler writes  int    myMax(int, int)
 *        myMax(2.5, 1.5)    ──► compiler writes  double myMax(double, double)
 *        myMax(s1, s2)      ──► compiler writes  string myMax(string, string)
 *
 *  ✔ This happens at COMPILE time → no run-time cost at all. The
 *    program contains only the versions you used.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FUNCTION TEMPLATE                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a function template is a function written once that
 *    works for many types.
 *
 *  Syntax:
 *        template <typename T>               // or  template <class T>
 *        T functionName(T a, T b) { ... }    //    (both mean the same)
 *
 *        myMax(3, 5);              // T deduced as int   (automatic)
 *        myMax<double>(3, 5.5);    // T given explicitly
 *
 *  ✔ TYPE DEDUCTION: the compiler looks at the arguments and figures
 *    out T by itself. Both arguments must agree:
 *        myMax(3, 4.5);            ✘ T = int or double? → error
 *        myMax<double>(3, 4.5);    ✔ you decide: T = double
 *
 *  ✔ Several type parameters:  template <typename T, typename U>
 *  ✔ C++20 short form:  auto add(auto a, auto b) { return a + b; }
 *    (each `auto` parameter is secretly a template parameter)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  CLASS TEMPLATE                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a class template is a class whose member types are
 *    parameters — like a container that can hold any type.
 *
 *  Syntax:
 *        template <typename T>
 *        class Box {
 *            T value;
 *        public:
 *            Box(T v) : value(v) {}
 *            T get() const;                       // declared inside
 *        };
 *
 *        template <typename T>                    // defined OUTSIDE:
 *        T Box<T>::get() const { return value; }  // repeat template<>
 *                                                 // and write Box<T>::
 *        Box<int> b(5);            // you name the type
 *        Box s("hi");              // C++17 CTAD: type deduced from args
 *
 *  ✔ Box<int> and Box<string> are two COMPLETELY DIFFERENT classes
 *    made from the same blueprint (PROGRAM 37.9 proves it)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  NON-TYPE PARAMETERS  &  DEFAULT PARAMETERS                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a non-type parameter is a compile-time VALUE (like a
 *    number) instead of a type.
 *
 *  Syntax:
 *        template <typename T, int N>          // N must be known at
 *        class Array { T data[N]; };           // compile time
 *        Array<int, 5> a;                      // std::array works so
 *
 *        template <typename T = int>           // default type
 *        class Stack { ... };
 *        Stack<> s;                            // uses T = int
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  SPECIALIZATION  —  a special version for one type                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: specialization gives a DIFFERENT implementation of a
 *    template for a particular type (or family of types).
 *  ✔ Kab chahiye? Jab general logic kisi type ke liye galat ho:
 *    const char* ko == se compare karoge to ADDRESS compare hoga, text
 *    nahi → uske liye alag version likho.
 *
 *  Syntax:
 *        template <>                       // FULL: exactly this type
 *        class Printer<bool> { ... };
 *
 *        template <typename T>             // PARTIAL: a whole family,
 *        class Printer<T*> { ... };        // e.g. "any pointer"
 *                                          // (only for CLASS templates)
 *
 *        compiler picks the MOST specific match:
 *        Printer<int>    → general version
 *        Printer<bool>   → full specialization
 *        Printer<char*>  → partial specialization (T* with T = char)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  IMPORTANT RULES                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Put the WHOLE template (body too) in the HEADER file. The compiler
 *    must see the body to stamp out a version for each type; a body hidden
 *    in a .cpp gives "undefined reference" linker errors.
 *  ✔ Template errors can be VERY long → C++20 concepts (file 39) give
 *    short, clear errors
 *  ✔ typename vs class in  template <...>  → exactly the same
 *  ✔ A type that DEPENDS on T needs the word typename in front:
 *        typename T::value_type x;     // "value_type is a TYPE inside T"
 *    (without it the compiler assumes it's a value, not a type)
 *
 *   POINT               FUNCTION OVERLOADING     TEMPLATE
 *   ──────────────────  ───────────────────────  ─────────────────────────
 *   logic               written once PER type    written ONCE
 *   new type appears    write a new function     works automatically
 *   different logic     easy (separate bodies)   use specialization
 *   per type
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.1 : function template basics                                  │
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

    cout << myMax(3, 7) << endl;                    // 7       (T = int)
    cout << myMax(2.5, 1.5) << endl;                // 2.5     (T = double)
    cout << myMax(string("apple"), string("mango")) << endl;   // mango
    cout << myMax<double>(3, 4.5) << endl;          // 4.5     (T given)
    // myMax(3, 4.5);      ✘ T = int or double? the compiler can't decide

    string x = "first", y = "second";
    swapValues(x, y);
    cout << x << " " << y << endl;                  // second first
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.2 : several type parameters + auto return type                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

template <typename T, typename U>
auto add(T a, U b) {                  // the compiler works out the type
    return a + b;
}

auto multiply(auto a, auto b) { return a * b; }    // C++20 short form

template <typename T>
void printArray(const T arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

int main() {

    cout << add(2, 3.5) << endl;          // 5.5   (int + double = double)
    cout << add('A', 1) << endl;          // 66    (char + int = int)
    cout << multiply(4, 2.5) << endl;     // 10

    int    a[] = {1, 2, 3};
    string s[] = {"x", "y"};
    printArray(a, 3);                     // 1 2 3
    printArray(s, 2);                     // x y
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.3 : class template -> a generic Stack                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

template <typename T>
class Stack {
    vector<T> data;
public:
    void push(const T& v) { data.push_back(v); }
    T    pop();                               // defined outside below
    bool empty() const { return data.empty(); }
};

template <typename T>                         // repeat the template line
T Stack<T>::pop() {                           // and use Stack<T>::
    if (data.empty()) throw out_of_range("stack is empty");
    T top = data.back();
    data.pop_back();
    return top;
}

int main() {

    Stack<int> nums;
    for (int i = 1; i <= 3; ++i) nums.push(i * 10);
    while (!nums.empty()) cout << nums.pop() << " ";
    cout << endl;                             // 30 20 10

    Stack<string> words;
    words.push("C++"); words.push("love"); words.push("I");
    while (!words.empty()) cout << words.pop() << " ";
    cout << endl;                             // I love C++
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.4 : non-type parameter + default type                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstddef>
#include <iostream>
using namespace std;

template <typename T = int, size_t N = 3>
class FixedArray {
    T data[N] = {};                       // N is a compile-time number
public:
    T& operator[](size_t i) { return data[i]; }
    constexpr size_t size() const { return N; }
};

template <int Times>                      // a value parameter in a function
void repeat(const char* msg) {
    for (int i = 0; i < Times; ++i) cout << msg;
    cout << endl;
}

int main() {

    FixedArray<double, 5> a;
    a[0] = 1.5; a[4] = 9.9;
    cout << a.size() << " " << a[4] << endl;      // 5 9.9

    FixedArray<> b;                               // T = int, N = 3
    cout << b.size() << endl;                     // 3

    repeat<3>("Hi ");                             // Hi Hi Hi
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.5 : CTAD (C++17) -> the type is deduced from the arguments    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
using namespace std;

template <typename A, typename B>
struct Pair {
    A first;
    B second;
    Pair(A a, B b) : first(a), second(b) {}
};

int main() {

    Pair p(1, string("one"));          // no need to write Pair<int, string>
    cout << p.first << " = " << p.second << endl;   // 1 = one

    vector v = {1.1, 2.2, 3.3};        // vector<double>
    cout << v.size() << endl;          // 3

    pair q('x', 3.14);                 // std::pair<char, double>
    cout << q.first << " " << q.second << endl;     // x 3.14
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.6 : full specialization                                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstring>
#include <iostream>
#include <string>
using namespace std;

template <typename T>                     // general version
class Printer {
public:
    void print(const T& v) { cout << "value: " << v << endl; }
};

template <>                               // special version for bool
class Printer<bool> {
public:
    void print(bool v) { cout << "bool: " << (v ? "YES" : "NO") << endl; }
};

template <typename T>
bool isEqual(T a, T b) { return a == b; }

template <>                               // C-strings: compare the TEXT
bool isEqual<const char*>(const char* a, const char* b) {
    return strcmp(a, b) == 0;             // not the addresses
}

int main() {
    Printer<int>().print(42);             // value: 42
    Printer<string>().print("hello");     // value: hello
    Printer<bool>().print(true);          // bool: YES

    const char* s1 = "abc";
    char buf[] = "abc";                   // same text, different address
    cout << boolalpha << isEqual<const char*>(s1, buf) << endl;   // true
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.7 : partial specialization (any pointer, any array)           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstddef>
#include <iostream>
using namespace std;

template <typename T>
struct TypeInfo {
    static void show() { cout << "normal type" << endl; }
};

template <typename T>
struct TypeInfo<T*> {                     // ANY pointer type
    static void show() { cout << "pointer type" << endl; }
};

template <typename T, size_t N>
struct TypeInfo<T[N]> {                   // ANY array type
    static void show() { cout << "array of " << N << endl; }
};

int main() {
    TypeInfo<int>::show();                // normal type
    TypeInfo<double*>::show();            // pointer type
    TypeInfo<char[10]>::show();           // array of 10
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.8 : templates + operators + a dependent type                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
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

template <typename Container>
auto sum(const Container& c) {
    typename Container::value_type total{};   // "value_type is a TYPE"
    for (const auto& x : c) total = total + x;
    return total;
}

int main() {
    Vec2<int>    a{1, 2}, b{3, 4};
    Vec2<double> c{0.5, 1.5};
    cout << a + b << "  " << c * 2.0 << endl;       // (4, 6)  (1, 3)

    vector<Vec2<int>> pts = {{1, 1}, {2, 2}, {3, 3}};
    cout << sum(pts) << endl;                       // (6, 6)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 37.9 : every instantiation is a SEPARATE type                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <type_traits>
using namespace std;

template <typename T>
struct Counter {
    static inline int created = 0;        // one counter PER T
    Counter() { ++created; }
};

int main() {
    Counter<int> a, b, c;
    Counter<string> d;
    cout << "Counter<int>:    " << Counter<int>::created << endl;     // 3
    cout << "Counter<string>: " << Counter<string>::created << endl;  // 1
    cout << boolalpha
         << is_same_v<Counter<int>, Counter<string>> << endl;         // false
    return 0;
}
