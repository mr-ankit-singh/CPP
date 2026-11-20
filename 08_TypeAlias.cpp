/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             TYPE ALIAS IN C++                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Type Alias kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Kisi existing data type ko ek naya naam dena → Type Alias
 *  ✔ Original type change nahi hoti → sirf doosra naam milta hai
 *  ✔ Code readable aur short ho jaata hai
 *  ✔ Long/complex type names ko simple naam dete hain
 *
 *  C++ mein Type Alias ke 2 tarike hain:
 *
 *       1) typedef  →  C se aaya (old style)
 *       2) using    →  C++11 se aaya (modern, recommended)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   WAY 1  :  typedef  (Old C Style)                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        typedef  existing_type  new_name ;
 *
 *  ✔ typedef → "type define" ka short form
 *  ✔ C aur C++ dono mein kaam karta hai
 *  ✔ Older codebase mein commonly milta hai
 *
 *  Example:
 *        typedef  int        myInt   ;   // myInt  = int
 *        typedef  double     myDouble;   // myDouble = double
 *        typedef  long long  ll      ;   // ll = long long
 *
 *        myInt x = 10;      // int x = 10; jaisa hi
 *        ll    n = 9999999; // long long n = 9999999;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   WAY 2  :  using  (Modern C++11 Style)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        using  new_name  =  existing_type ;
 *
 *  ✔ C++11 se introduce hua
 *  ✔ typedef se zyada readable hai
 *  ✔ Templates ke saath bhi kaam karta hai ← typedef nahi kar sakta
 *  ✔ Modern C++ mein yahi recommended hai
 *
 *  Example:
 *        using myInt    = int       ;   // myInt    = int
 *        using myDouble = double    ;   // myDouble = double
 *        using ll       = long long ;   // ll       = long long
 *
 *        myInt  x = 10;      // int x = 10; jaisa hi
 *        ll     n = 9999999; // long long n;
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         typedef  vs  using  COMPARISON                                   │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌──────────────────────────┬───────────────────────────────────────────────┐
 *  │   typedef                │   using                                       │
 *  ├──────────────────────────┼───────────────────────────────────────────────┤
 *  │ Old C style              │ Modern C++11 style                            │
 *  │ C aur C++ dono mein      │ Sirf C++ mein                                 │
 *  │ Templates ke saath ❌    │ Templates ke saath ✔                          │
 *  │ Thoda confusing syntax   │ Clean aur readable syntax                     │
 *  │ typedef int myInt;       │ using myInt = int;                            │
 *  └──────────────────────────┴───────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TYPE ALIAS KE USES                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 1 → Simple Type Rename                                              │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Long names ko short karna → competitive programming mein
 *    bahut common hai
 *
 *        using ll  = long long ;         // ll  ki jagah long long
 *        using ull = unsigned long long; // ull
 *        using ld  = long double ;       // ld
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 2 → Complex Type Simplify karna                                     │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ vector, pair, map jaise complex types ko simple naam dena
 *
 *        // Bina alias → bahut lamba likhna padta
 *        vector<pair<int,int>> points;
 *
 *        // Alias ke saath → clean
 *        using Point  = pair<int, int>          ;
 *        using Points = vector<pair<int, int>>  ;
 *
 *        Points pts;   // vector<pair<int,int>> jaisa hi
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 3 → Function Pointer ko Simple karna                                │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Function pointer ka syntax bahut complex hota hai
 *  ✔ Alias se simple ho jaata hai
 *
 *        // Bina alias → confusing
 *        void (*funcPtr)(int, int);
 *
 *        // using se → clean
 *        using FuncPtr = void(*)(int, int);
 *        FuncPtr fp;   // same thing, much cleaner
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 4 → Template Alias  (sirf using kar sakta hai)                      │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Template ke saath alias → sirf using kaam karta hai
 *  ✔ typedef → templates ke saath nahi chalta
 *
 *        template<typename T>
 *        using MyPair = pair<T, T>;
 *
 *        MyPair<int>    p1;   // pair<int,int>
 *        MyPair<double> p2;   // pair<double,double>
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 5 → Platform Independent Code                                       │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Alag alag platforms pe int ka size alag hota hai
 *  ✔ Alias se ek hi jagah change karo → poora code update
 *
 *        using int32  = int          ;   // 32-bit integer
 *        using int64  = long long    ;   // 64-bit integer
 *        using uint32 = unsigned int ;   // unsigned 32-bit
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         IMPORTANT POINTS                                                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Alias ek naya type nahi banata → sirf doosra naam hota hai
 *  ✔ Original type aur alias → completely interchangeable hain
 *  ✔ Scope ke bahar alias accessible nahi hoga
 *  ✔ Naam meaningful rakhna chahiye → code clear hota hai
 *
 *  ⚠ Common Mistake:
 *        using ll = long long;
 *        ll x     = 9999999999;   // ✔ Sahi
 *        ll y     = 9999999999L;  // ✔ L suffix bhi laga sakte ho
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 6 → Class ke andar alias (member type)                              │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ STL containers yahi karte hain:  vector<int>::value_type,
 *    string::size_type, map<K,V>::iterator
 *
 *        class Stack {
 *        public:
 *            using value_type = int;
 *            using size_type  = std::size_t;
 *        };
 *        Stack::value_type x = 5;
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  USE 7 → C-style typedef struct                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        typedef struct { int x, y; } Point;   // C mein common
 *  ✔ C++ mein zaroorat nahi → struct Point { int x, y; };
 *    likhne ke baad seedha  Point p;  likh sakte ho
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  using / typedef  vs  #define                                            │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        #define IntPtr int*
 *        IntPtr a, b;      // ✘ int* a, b;  → b sirf int hai!
 *
 *        using IntPtr2 = int*;
 *        IntPtr2 c, d;     // ✔ dono int*
 *
 *  ✔ Alias compiler samajhta hai (type-safe, scope follow karta)
 *  ✘ #define sirf text replace (33 file)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  ⚠ ALIAS NAYA TYPE NAHI HAI  →  "strong type"                            │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        using Meters = double;
 *        using Kg     = double;
 *        Meters m = 5;  Kg w = m;   // ✔ compile ho jaata hai (bug!)
 *
 *  ✔ Sach mein alag type chahiye → struct wrapper / enum class:
 *        struct Meters { double value; };
 *        struct Kg     { double value; };   // ab mix nahi honge
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : typedef → Basic Use
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// typedef → old style aliases
typedef int         myInt   ;
typedef double      myDouble;
typedef long long   ll      ;
typedef char        myChar  ;

int main() {

    myInt    age    = 21       ;
    myDouble price  = 99.99    ;
    ll       bigNum = 999999999;
    myChar   grade  = 'A'      ;

    cout << "── typedef Aliases ──"              << endl;
    cout << "myInt    age    = " << age          << endl;  // 21
    cout << "myDouble price  = " << price        << endl;  // 99.99
    cout << "ll       bigNum = " << bigNum       << endl;  // 999999999
    cout << "myChar   grade  = " << grade        << endl;  // A

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : using → Modern Style
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// using → modern C++11 aliases
using myInt    = int        ;
using myDouble = double     ;
using ll       = long long  ;
using ull      = unsigned long long;
using ld       = long double;

int main() {

    myInt    age     = 21            ;
    myDouble height  = 5.9           ;
    ll       bigNum  = 9999999999    ;
    ull      bigPos  = 18446744073   ;
    ld       precise = 3.14159265358 ;

    cout << "── using Aliases ──"                  << endl;
    cout << "myInt  age      = " << age            << endl;
    cout << "myDouble height = " << height         << endl;
    cout << "ll     bigNum   = " << bigNum         << endl;
    cout << "ull    bigPos   = " << bigPos         << endl;
    cout << "ld     precise  = " << precise        << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Complex Types Simplify karna
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <map>
using namespace std;

// Complex types ko alias se simple banana
using ll       = long long                    ;
using Point    = pair<int, int>               ;
using Points   = vector<pair<int, int>>       ;
using Matrix   = vector<vector<int>>          ;
using StrToInt = map<string, int>             ;

int main() {

    // Point → pair<int,int>
    Point  p1 = {3, 4}  ;
    Point  p2 = {10, 20};
    cout << "── Point (pair<int,int>) ──"          << endl;
    cout << "p1 = (" << p1.first << "," << p1.second << ")" << endl;
    cout << "p2 = (" << p2.first << "," << p2.second << ")" << endl;

    // Points → vector<pair<int,int>>
    Points pts = {{1,2}, {3,4}, {5,6}};
    cout << "\n── Points (vector of pairs) ──"     << endl;
    for (auto& p : pts) {
        cout << "(" << p.first << "," << p.second << ") ";
    }
    cout << endl;

    // Matrix → vector<vector<int>>
    Matrix mat = {{1,2,3}, {4,5,6}, {7,8,9}};
    cout << "\n── Matrix ──"                       << endl;
    for (auto& row : mat) {
        for (auto val : row) {
            cout << val << " ";
        }
        cout << endl;
    }

    // StrToInt → map<string,int>
    StrToInt marks;
    marks["Dev"] = 95;
    marks["Nandini"] = 88;
    marks["Shivani"]  = 76;
    cout << "\n── StrToInt (map) ──"               << endl;
    for (auto& m : marks) {
        cout << m.first << " : " << m.second       << endl;
    }

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Function Pointer Alias
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Function pointer alias → using se clean ho jaata hai
using Operation = int(*)(int, int);

int add(int a, int b)      { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }

// Function jo alias accept karta hai
void calculate(Operation op, int x, int y) {
    cout << "Result : " << op(x, y) << endl;
}

int main() {

    cout << "── Function Pointer Alias ──"     << endl;

    // Operation alias use karo → function pointer ki tarah
    Operation op;

    op = add;
    cout << "Add      : " << op(10, 5)         << endl;  // 15

    op = subtract;
    cout << "Subtract : " << op(10, 5)         << endl;  // 5

    op = multiply;
    cout << "Multiply : " << op(10, 5)         << endl;  // 50

    // Function mein pass karo
    cout << "\n── Via Function ──"              << endl;
    calculate(add,      20, 10);
    calculate(subtract, 20, 10);
    calculate(multiply, 20, 10);

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Template Alias
//              (sirf using kar sakta hai)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
using namespace std;

// Template alias → typedef se nahi hoga
template<typename T>
using MyPair = pair<T, T>;

template<typename T>
using MyVec = vector<T>;

int main() {

    // MyPair<int>    → pair<int, int>
    MyPair<int>    intPair    = {10, 20}   ;
    MyPair<double> doublePair = {3.14, 2.71};
    MyPair<string> strPair    = {"Hello", "World"};

    cout << "── Template Alias (MyPair) ──"             << endl;
    cout << "intPair    : " << intPair.first
                   << ", " << intPair.second            << endl;
    cout << "doublePair : " << doublePair.first
                   << ", " << doublePair.second         << endl;
    cout << "strPair    : " << strPair.first
                   << ", " << strPair.second            << endl;

    // MyVec<int>     → vector<int>
    MyVec<int>    nums  = {1, 2, 3, 4, 5};
    MyVec<string> names = {"Dev", "Nandini", "Shivani"};

    cout << "\n── Template Alias (MyVec) ──"            << endl;
    cout << "nums  : ";
    for (auto n : nums)  cout << n << " ";
    cout << endl;

    cout << "names : ";
    for (auto& s : names) cout << s << " ";
    cout << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Competitive Programming Style
//              (Common Aliases)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <map>
using namespace std;

// Competitive programming mein commonly use hone wale aliases
using ll    = long long             ;
using ull   = unsigned long long    ;
using ld    = long double           ;
using vi    = vector<int>           ;
using vll   = vector<long long>     ;
using pii   = pair<int, int>        ;
using vpii  = vector<pair<int,int>> ;
using msi   = map<string, int>      ;

int main() {

    ll   n   = 1000000007 ;
    vi   arr = {5,3,1,4,2};
    pii  pt  = {3, 7}     ;

    cout << "── Competitive Programming Aliases ──"     << endl;
    cout << "ll  n   = "  << n                          << endl;
    cout << "pii pt  = (" << pt.first
                  << "," << pt.second << ")"            << endl;

    cout << "vi  arr = ";
    for (auto x : arr) cout << x << " ";
    cout << endl;

    // vpii → vector of pairs
    vpii points = {{1,2},{3,4},{5,6}};
    cout << "\nvpii points :"                           << endl;
    for (auto& p : points) {
        cout << "  (" << p.first << "," << p.second << ")" << endl;
    }

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Member type alias + #define ka gotcha
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <type_traits>
using namespace std;

class Inventory {
public:
    using item_type = int;                 // member alias
    using container = vector<item_type>;
    container items = {5, 10, 15};
};

#define IntPtrMacro int*
using IntPtr = int*;

int main() {

    Inventory inv;
    Inventory::item_type total = 0;
    for (Inventory::item_type x : inv.items) total += x;
    cout << "total = " << total << endl;

    vector<double>::value_type d = 2.5;    // STL ka member alias
    cout << "vector<double>::value_type = " << d << endl;

    IntPtrMacro a, b;                      // int* a, b;  (b = int!)
    IntPtr      c, d2;                     // dono int*
    cout << boolalpha;
    cout << "macro: b pointer?  " << is_pointer_v<decltype(b)>  << endl;
    cout << "using: d2 pointer? " << is_pointer_v<decltype(d2)> << endl;
    (void)a; (void)c;
    return 0;
}

/*
 *  Output:
 *        total = 30
 *        vector<double>::value_type = 2.5
 *        macro: b pointer?  false
 *        using: d2 pointer? true
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Alias naya type nahi → strong type banana
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <type_traits>
using namespace std;

using MetersAlias = double;
using KgAlias     = double;

struct Meters { double value; };           // strong types
struct Kg     { double value; };

double bmi(Kg w, Meters h) { return w.value / (h.value * h.value); }

int main() {

    MetersAlias m = 1.75;
    KgAlias     w = m;                     // ⚠ compile ho gaya (bug!)
    cout << boolalpha << "alias same type? "
         << is_same_v<MetersAlias, KgAlias> << ", w = " << w << endl;

    // bmi(Meters{1.75}, Kg{70});          ✘ error → order galat pakda
    cout << "BMI = " << bmi(Kg{70}, Meters{1.75}) << endl;
    return 0;
}

/*
 *  Output:
 *        alias same type? true, w = 1.75
 *        BMI = 22.8571
 */
