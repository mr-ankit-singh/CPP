/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             FUNCTION POINTERS  &  std::function  &  CALLBACKS             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  First: functions also have addresses
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Jab program chalta hai, har function ka compiled code bhi memory
 *    me kahin rakha hota hai (TEXT / code area). To uska bhi ek ADDRESS
 *    hota hai — bilkul variable ki tarah.
 *
 *        CODE AREA
 *        ┌──────────────────────────┐
 *        │ 0x401000:  add(...)      │ ◄── fp holds 0x401000
 *        │ 0x401050:  mul(...)      │
 *        └──────────────────────────┘
 *
 *  What is a function pointer?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a function pointer is a variable that stores the
 *    ADDRESS of a function. Calling through it runs that function.
 *  ✔ Simple words me: function ko bhi DATA ki tarah treat kar sakte ho
 *    — variable me rakho, doosre function ko bhejo, array me rakho,
 *    return karo. "Kaunsa function chalana hai" run time par decide.
 *  ✔ Uses: callbacks, menus / command tables, sort comparators,
 *    plug-in style code (Strategy pattern)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  USE  —  syntax                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        return_type (*pointerName)(parameter_types);
 *
 *        int add(int a, int b);              // a normal function
 *
 *        int (*fp)(int, int) = add;          // or  = &add;
 *        int r = fp(2, 3);                   // or  (*fp)(2, 3);
 *
 *  Reading the declaration piece by piece
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        int   (*fp)   (int, int)
 *        ───   ─────   ──────────
 *         │      │         └── it takes (int, int) ...
 *         │      └──────────── fp is a POINTER ...
 *         └─────────────────── ... to a function returning int
 *
 *        → "fp is a pointer to a function that takes two ints and
 *           returns an int"
 *
 *  ✔ The pointer's type must MATCH the function exactly: same return
 *    type, same parameter types. int(*)(int,int) can't hold
 *    double add(double, double).
 *
 *  ⚠ The brackets around *fp are compulsory:
 *        int (*fp)(int);   → pointer to a function returning int  ✔
 *        int *fp(int);     → a FUNCTION named fp returning int*   ✘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  MAKE THE SYNTAX READABLE WITH AN ALIAS                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        using Op = int (*)(int, int);       // modern ✔
 *        typedef int (*Op)(int, int);        // old style, same meaning
 *
 *        Op fp = add;                        // now it reads like a type
 *        Op ops[] = {add, sub, mul};         // array of function pointers
 *        Op pick(char c);                    // function RETURNING one
 *
 *  ✔ Bina alias ke "function returning a function pointer" aisa dikhta
 *    hai:   int (*pick(char c))(int, int);    — isliye alias use karo
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  CALLBACKS                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a callback is a function you PASS to another function,
 *    so that the other function can CALL it later at the right moment.
 *
 *        applyToAll(arr, n, square);
 *                            │
 *                            ▼
 *        void applyToAll(int a[], int n, Transform fn) {
 *            for each element:  a[i] = fn(a[i]);   ← "calls you back"
 *        }
 *
 *  ✔ applyToAll ko nahi pata KYA karna hai — woh sirf loop chalata hai.
 *    "Kya karna hai" tum callback se batate ho → ek hi function, kai kaam.
 *  ✔ Real examples: std::sort(b, e, compare), button click handlers,
 *    timers, thread functions
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  std::function  —  one type for ANY callable  (C++11)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: std::function is a wrapper that can hold any
 *    "callable thing" with a given signature: a function, a lambda (even
 *    one that captures variables), a functor object, or a bound member
 *    function.
 *
 *  Syntax:
 *        #include <functional>
 *        std::function<return_type(parameter_types)> name = callable;
 *        std::function<int(int)> f = [](int x) { return x * 2; };
 *
 *  ✔ It can be EMPTY → check with  if (f)  before calling (calling an
 *    empty one throws std::bad_function_call)
 *
 *   POINT                    FUNCTION POINTER     std::function
 *   ───────────────────────  ───────────────────  ──────────────────────
 *   holds normal functions   ✔                    ✔
 *   lambda WITHOUT capture   ✔ (converts)         ✔
 *   lambda WITH capture      ✘                    ✔
 *   functor objects          ✘                    ✔
 *   speed                    fastest              a little slower (may
 *                                                 allocate, indirect call)
 *   syntax                   confusing            clear
 *
 *  ✔ In templates you can also just take `auto` / a template parameter
 *    for the callable — zero overhead (that's what std::sort does)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  POINTERS TO MEMBER FUNCTIONS  +  std::invoke / std::bind            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        return_type (ClassName::*name)(params) = &ClassName::method;
 *        int (Calc::*mp)(int) const = &Calc::addTo;
 *
 *        (obj.*mp)(5);        // call on an object        (file 13)
 *        (ptr->*mp)(5);       // call through a pointer
 *        std::invoke(mp, obj, 5);    // C++17: ONE way to call anything
 *        auto f = std::bind(&Calc::addTo, &obj, std::placeholders::_1);
 *
 *  ✔ A member function needs an OBJECT to run on (it uses `this`), so
 *    you always supply the object when calling
 *  ✔ Modern advice: prefer a lambda over std::bind — easier to read:
 *        auto f = [&obj](int x) { return obj.addTo(x); };
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.1 : function pointer basics                                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }

int main() {

    int (*fp)(int, int) = add;          // fp points to add
    cout << "fp(4, 5) = " << fp(4, 5) << endl;          // fp(4, 5) = 9

    fp = &mul;                          // & is optional
    cout << "(*fp)(4, 5) = " << (*fp)(4, 5) << endl;    // (*fp)(4, 5) = 20

    cout << "address of add: " << reinterpret_cast<void*>(add) << endl;
    // address of add: 0x7ff6a1b21450   (differs every build)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.2 : array of function pointers -> a calculator table          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double dvd(double a, double b) { return b != 0 ? a / b : 0; }

using Op = double (*)(double, double);     // alias: readable type

int main() {

    Op ops[]          = {add, sub, mul, dvd};
    const char syms[] = {'+', '-', '*', '/'};

    for (int i = 0; i < 4; ++i)            // table lookup instead of switch
        cout << "12 " << syms[i] << " 4 = " << ops[i](12, 4) << endl;
    // 12 + 4 = 16
    // 12 - 4 = 8
    // 12 * 4 = 48
    // 12 / 4 = 3
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.3 : callback -> pass a function as an argument                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

using Transform = int (*)(int);

int square(int x) { return x * x; }
int makeNegative(int x) { return -x; }

void applyToAll(int arr[], int n, Transform fn) {   // doesn't know WHAT
    for (int i = 0; i < n; ++i) arr[i] = fn(arr[i]); // to do — fn decides
}

void print(const int arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int a[] = {1, 2, 3, 4};

    applyToAll(a, 4, square);        print(a, 4);   // 1 4 9 16
    applyToAll(a, 4, makeNegative);  print(a, 4);   // -1 -4 -9 -16

    // a lambda WITHOUT captures also converts to a function pointer
    applyToAll(a, 4, [](int x) { return x + 100; });
    print(a, 4);                                    // 99 96 91 84
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.4 : a function that RETURNS a function pointer                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

using Op = int (*)(int, int);

// without the alias:  int (*pick(char c))(int, int)   ← hard to read
Op pick(char c) {
    return c == '+' ? add : sub;
}

int main() {
    cout << pick('+')(10, 3) << endl;       // 13
    cout << pick('-')(10, 3) << endl;       // 7
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.5 : std::function -> every kind of callable in one list       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <functional>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int twice(int x) { return 2 * x; }

struct AddN {                         // functor = object with operator()
    int n;
    int operator()(int x) const { return x + n; }
};

int main() {

    int bonus = 1000;
    vector<pair<string, function<int(int)>>> list = {
        {"normal fn", twice},
        {"lambda",    [](int x) { return x * x; }},
        {"capture",   [bonus](int x) { return x + bonus; }},   // ✘ for fn ptr
        {"functor",   AddN{7}},                                // ✘ for fn ptr
    };

    for (auto& [name, fn] : list)
        cout << name << "(5) = " << fn(5) << endl;
    // normal fn(5) = 10
    // lambda(5) = 25
    // capture(5) = 1005
    // functor(5) = 12

    function<int(int)> empty;
    cout << boolalpha << "empty? " << !empty << endl;   // empty? true
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.6 : an event system -> register callbacks, call them later    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <functional>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Button {
    vector<function<void(const string&)>> listeners;
public:
    void onClick(function<void(const string&)> cb) {     // register
        listeners.push_back(move(cb));
    }
    void click(const string& who) {                      // "call back"
        for (auto& cb : listeners) cb(who);
    }
};

int main() {
    Button btn;
    int clickCount = 0;

    btn.onClick([](const string& w) { cout << "log: " << w << endl; });
    btn.onClick([&clickCount](const string&) { ++clickCount; });

    btn.click("Ankit");                     // log: Ankit
    btn.click("Khushi");                    // log: Khushi
    cout << "total clicks: " << clickCount << endl;      // total clicks: 2
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.7 : member function pointer, std::invoke, std::bind           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <functional>
#include <iostream>
using namespace std;
using namespace std::placeholders;    // _1, _2 ...

class Calc {
public:
    int base = 10;
    int addTo(int x) const { return base + x; }
};

int power(int b, int e) { int r = 1; while (e--) r *= b; return r; }

int main() {

    Calc c;
    int (Calc::*mp)(int) const = &Calc::addTo;   // pointer to a member fn
    cout << (c.*mp)(5) << endl;                  // 15   (needs an object)
    cout << invoke(mp, c, 7) << endl;            // 17   (C++17)

    auto square = bind(power, _1, 2);            // fix e = 2
    auto addToC = bind(&Calc::addTo, &c, _1);    // fix the object
    cout << square(9) << " " << addToC(1) << endl;   // 81 11

    auto cube = [](int b) { return power(b, 3); };   // ✔ lambda: clearer
    cout << cube(3) << endl;                     // 27
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.8 : comparator callbacks for sorting                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool byLength(const string& a, const string& b) {    // plain function
    return a.size() < b.size();
}

int main() {
    vector<string> v = {"banana", "fig", "apple", "kiwi"};

    sort(v.begin(), v.end(), byLength);              // function pointer
    for (auto& s : v) cout << s << " ";
    cout << endl;                                    // fig kiwi apple banana

    bool descending = true;                          // capture → lambda
    sort(v.begin(), v.end(), [descending](const string& a, const string& b) {
        return descending ? a > b : a < b;
    });
    for (auto& s : v) cout << s << " ";
    cout << endl;                                    // kiwi fig banana apple
    return 0;
}
