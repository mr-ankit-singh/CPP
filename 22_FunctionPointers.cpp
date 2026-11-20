/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             FUNCTION POINTERS  &  std::function  &  CALLBACKS             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Function pointer kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Function bhi memory mein rehta hai → uska ADDRESS hota hai
 *  ✔ Us address ko variable mein rakh sakte ho → function pointer
 *  ✔ Function ko DATA ki tarah pass / store / return kar sakte ho
 *  ✔ Use: callbacks, menus, strategy pattern, sort comparator
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  USE                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        return_type (*ptrName)(param_types);
 *
 *  Example:
 *        int add(int a, int b);
 *
 *        int (*fp)(int, int) = add;     // ya  = &add;
 *        int r = fp(2, 3);              // ya  (*fp)(2, 3);
 *
 *  ⚠ Brackets zaroori:
 *        int (*fp)(int);   → pointer to function
 *        int *fp(int);     → function jo int* return karta hai!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ALIAS SE SYNTAX SAAF KARO                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        typedef int (*Op)(int, int);       // purana
 *        using Op = int (*)(int, int);      // modern ✔
 *        Op fp = add;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  std::function  (C++11, <functional>)                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        std::function<return_type(param_types)> f = callable;
 *
 *  ✔ KOI BHI callable rakh sakta hai:
 *        normal function, lambda (capture ke saath bhi),
 *        functor (operator() wali class), member function (bind)
 *  ✔ Khaali ho sakta hai →  if (f)  se check karo
 *  ⚠ Function pointer se thoda SLOW (type erasure + heap)
 *
 *   POINT              FUNCTION POINTER    std::function
 *   ─────────────────  ──────────────────  ─────────────────────
 *   Capturing lambda   NAHI                HAAN
 *   Functor            NAHI                HAAN
 *   Speed              tez                 thoda slow
 *   Syntax             ajeeb               saaf
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  CALLBACK                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Ek function ko dusre function mein argument ki tarah dena,
 *    taaki wo "baad mein" usko call kare
 *  ✔ Example: sort(v.begin(), v.end(), compare);
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  MEMBER FUNCTION POINTER  &  std::invoke                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int (Calc::*mp)(int) = &Calc::square;
 *        (obj.*mp)(5);   (ptr->*mp)(5);      // 13 file dekho
 *        std::invoke(mp, obj, 5);            // C++17, sab ke liye
 *        auto f = std::bind(&Calc::square, &obj, _1);
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.1 : Function pointer basics                                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }

int main() {

    int (*fp)(int, int) = add;          // pointer bana
    cout << "fp = add  → " << fp(4, 5) << endl;

    fp = &mul;                          // & optional hai
    cout << "fp = mul  → " << (*fp)(4, 5) << endl;

    // Address print (function ka bhi address hota hai)
    cout << "add ka address : " << reinterpret_cast<void*>(add) << endl;

    return 0;
}

/*
 *  Output:
 *        fp = add  → 9
 *        fp = mul  → 20
 *        add ka address : 0x7ff6a1b21450   (alag hoga)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.2 : Array of function pointers → calculator                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

double add(double a, double b) { return a + b; }
double sub(double a, double b) { return a - b; }
double mul(double a, double b) { return a * b; }
double dvd(double a, double b) { return b != 0 ? a / b : 0; }

using Op = double (*)(double, double);     // alias

int main() {

    Op ops[]          = {add, sub, mul, dvd};
    const char syms[] = {'+', '-', '*', '/'};

    // switch ki jagah table lookup
    for (int i = 0; i < 4; ++i)
        cout << "12 " << syms[i] << " 4 = " << ops[i](12, 4) << endl;

    return 0;
}

/*
 *  Output:
 *        12 + 4 = 16
 *        12 - 4 = 8
 *        12 * 4 = 48
 *        12 / 4 = 3
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.3 : Callback → function ko argument banana                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

using Transform = int (*)(int);

int square(int x) { return x * x; }
int makeNegative(int x) { return -x; }   // "negate" naam std
                                          // mein pehle se hai

// "applyToAll" ko nahi pata kya karna hai → callback batata hai
void applyToAll(int arr[], int n, Transform fn) {
    for (int i = 0; i < n; ++i) arr[i] = fn(arr[i]);
}

void print(const int arr[], int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int a[] = {1, 2, 3, 4};

    applyToAll(a, 4, square);  print(a, 4);
    applyToAll(a, 4, makeNegative);  print(a, 4);

    // Non-capturing lambda bhi function pointer ban jaata hai
    applyToAll(a, 4, [](int x) { return x + 100; });
    print(a, 4);

    return 0;
}

/*
 *  Output:
 *        1 4 9 16
 *        -1 -4 -9 -16
 *        99 96 91 84
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.4 : Function ko RETURN karna                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

using Op = int (*)(int, int);

// Bina alias ke ye hota:  int (*pick(char c))(int, int)  😵
Op pick(char c) {
    return c == '+' ? add : sub;
}

int main() {
    cout << "pick('+')(10, 3) = " << pick('+')(10, 3) << endl;
    cout << "pick('-')(10, 3) = " << pick('-')(10, 3) << endl;
    return 0;
}

/*
 *  Output:
 *        pick('+')(10, 3) = 13
 *        pick('-')(10, 3) = 7
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.5 : std::function → har callable ek type mein                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <functional>
#include <vector>
#include <string>
using namespace std;

int twice(int x) { return 2 * x; }

struct AddN {                         // functor
    int n;
    int operator()(int x) const { return x + n; }
};

int main() {

    int bonus = 1000;

    vector<pair<string, function<int(int)>>> list = {
        {"normal fn  ", twice},
        {"lambda     ", [](int x) { return x * x; }},
        {"capture    ", [bonus](int x) { return x + bonus; }},
        {"functor    ", AddN{7}}
    };

    for (auto& [name, fn] : list)
        cout << name << "(5) = " << fn(5) << endl;

    // Khaali std::function → call karoge toh exception
    function<int(int)> empty;
    cout << boolalpha << "empty hai? " << !empty << endl;

    return 0;
}

/*
 *  Output:
 *        normal fn  (5) = 10
 *        lambda     (5) = 25
 *        capture    (5) = 1005
 *        functor    (5) = 12
 *        empty hai? true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.6 : Event system (callbacks register karna)                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <functional>
#include <vector>
#include <string>
using namespace std;

class Button {
    vector<function<void(const string&)>> listeners;
public:
    void onClick(function<void(const string&)> cb) {
        listeners.push_back(move(cb));
    }
    void click(const string& who) {
        for (auto& cb : listeners) cb(who);
    }
};

int main() {
    Button btn;
    int clickCount = 0;

    btn.onClick([](const string& w) { cout << "Log: " << w << "\n"; });
    btn.onClick([&clickCount](const string&) { ++clickCount; });

    btn.click("Ankit");
    btn.click("Khushi");

    cout << "Total clicks: " << clickCount << endl;
    return 0;
}

/*
 *  Output:
 *        Log: Ankit
 *        Log: Khushi
 *        Total clicks: 2
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 22.7 : Member function pointer, invoke, bind                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <functional>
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

    // Member function pointer
    int (Calc::*mp)(int) const = &Calc::addTo;
    cout << "(c.*mp)(5)        = " << (c.*mp)(5) << endl;

    // std::invoke → function, member, lambda sab ek tarike se
    cout << "invoke(mp, c, 7)  = " << invoke(mp, c, 7) << endl;

    // std::bind → kuch arguments pehle se fix
    auto square = bind(power, _1, 2);           // e = 2 fix
    auto addToC = bind(&Calc::addTo, &c, _1);
    cout << "square(9)         = " << square(9) << endl;
    cout << "addToC(1)         = " << addToC(1) << endl;

    // ✔ Modern style: bind ki jagah lambda zyada readable
    auto cube = [](int b) { return power(b, 3); };
    cout << "cube(3)           = " << cube(3) << endl;

    return 0;
}

/*
 *  Output:
 *        (c.*mp)(5)        = 15
 *        invoke(mp, c, 7)  = 17
 *        square(9)         = 81
 *        addToC(1)         = 11
 *        cube(3)           = 27
 */
