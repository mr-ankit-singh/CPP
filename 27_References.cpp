/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             REFERENCES IN C++                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Reference kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Kisi existing variable ka DUSRA NAAM (alias)
 *  ✔ Reference par jo karo → original par hota hai
 *  ✔ Andar se compiler ise pointer jaisa hi banata hai,
 *    lekin syntax normal variable jaisa
 *
 *  Syntax:
 *        int  x = 10;
 *        int& r = x;        // r = x ka doosra naam
 *
 *           x / r
 *        ┌──────┐
 *        │  10  │     ← ek hi memory, do naam
 *        └──────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RULES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Declare karte waqt hi INITIALIZE karna zaroori
 *        int& r;          ✘ error
 *  ✔ Ek baar bind hua → kisi aur ko refer NAHI kar sakta
 *        r = y;   → r ko y se bind nahi karta, x = y copy karta
 *  ✔ Null reference nahi hota
 *  ✔ Reference ka reference / array of references NAHI
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  const REFERENCE                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        const int& r = x;   // sirf padh sakte, badal nahi
 *
 *  ✔ Temporary / literal se bhi bind ho jaata hai
 *        const int& r = 5;        ✔ (int& r = 5;  ✘)
 *  ✔ Bade objects ko function mein bhejne ka BEST tarika
 *        void print(const string& s);   → copy nahi, safe
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  FUNCTION MEIN REFERENCE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PARAMETER          COPY?   ORIGINAL BADLE?  KAB USE
 *   ─────────────────  ──────  ───────────────  ───────────────────
 *   T x                HAAN    NAHI             chhote types (int)
 *   T& x               NAHI    HAAN             badalna ho
 *   const T& x         NAHI    NAHI             bade objects, read
 *   T* x               NAHI    HAAN             optional (null ok)
 *
 *  ✔ Return by reference → chaining, operator[] , getters
 *  ⚠ Local variable ka reference RETURN mat karo (dangling)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  lvalue vs rvalue REFERENCE  (preview)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int&  a = x;     // lvalue reference (naam wali cheez)
 *        int&& b = 5;     // rvalue reference (temporary) C++11
 *
 *  ✔ Detail → 41_MoveSemantics.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  Pointer vs Reference                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT                 POINTER            REFERENCE
 *   ────────────────────  ─────────────────  ──────────────────
 *   Syntax                *p, &x, ->         normal jaisa
 *   Null ho sakta?        HAAN (nullptr)     NAHI
 *   Baad mein badlo       HAAN               NAHI
 *   Initialize zaroori    NAHI               HAAN
 *   Arithmetic            HAAN (p++)         NAHI
 *   Apna address          alag               original wala hi
 *   Kab use               optional, dynamic  function params,
 *                         memory, arrays     return, aliases
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.1 : Reference basics (alias)                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int  x = 10;
    int& r = x;

    r = 20;                          // x badal gaya
    cout << "x = " << x << ", r = " << r << endl;

    cout << boolalpha;
    cout << "&x == &r ? " << (&x == &r) << "  (same memory)\n";

    // ⚠ r = y  → rebind nahi, sirf value copy
    int y = 99;
    r = y;
    cout << "r = y ke baad x = " << x << "  (x ab 99)\n";
    y = 1;
    cout << "y = 1 ke baad r = " << r << "  (r abhi bhi x hai)\n";

    return 0;
}

/*
 *  Output:
 *        x = 20, r = 20
 *        &x == &r ? true  (same memory)
 *        r = y ke baad x = 99  (x ab 99)
 *        y = 1 ke baad r = 99  (r abhi bhi x hai)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.2 : Pass by value vs reference vs const ref                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

void byValue(int n)          { n += 100; }
void byRef(int& n)           { n += 100; }
void byConstRef(const int& n) {
    // n += 100;  ✘ error → const
    cout << "  const ref padh sakta: " << n << endl;
}

int main() {
    int a = 1;
    byValue(a);    cout << "byValue    → a = " << a << endl;
    byRef(a);      cout << "byRef      → a = " << a << endl;
    byConstRef(a);
    byConstRef(5); // ✔ literal bhi chalega (int& mein nahi)
    return 0;
}

/*
 *  Output:
 *        byValue    → a = 1
 *        byRef      → a = 101
 *          const ref padh sakta: 101
 *          const ref padh sakta: 5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.3 : const ref → bade object ki copy bachao                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Big {
    string data = string(1000000, 'x');      // 1 MB
    Big() = default;
    Big(const Big& o) : data(o.data) { cout << "  [COPY hui! 1 MB]\n"; }
};

size_t lenCopy(Big b)            { return b.data.size(); }
size_t lenRef(const Big& b)      { return b.data.size(); }

int main() {
    Big big;
    cout << "lenCopy:\n";  lenCopy(big);
    cout << "lenRef:\n";   lenRef(big);
    cout << "  (koi copy nahi)\n";
    return 0;
}

/*
 *  Output:
 *        lenCopy:
 *          [COPY hui! 1 MB]
 *        lenRef:
 *          (koi copy nahi)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.4 : Return by reference                                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int arr[5] = {1, 2, 3, 4, 5};

// Reference return → caller seedha element badal sakta hai
int& at(int i) { return arr[i]; }

// Larger wala variable return (reference)
int& larger(int& a, int& b) { return a > b ? a : b; }

int main() {

    at(2) = 100;                     // function call = left side!
    for (int x : arr) cout << x << " ";
    cout << endl;

    int p = 3, q = 8;
    larger(p, q) = 0;                // jo bada tha wo 0 ho gaya
    cout << "p = " << p << ", q = " << q << endl;

    // ⚠ GALAT:  int& bad() { int x = 5; return x; }  → dangling
    return 0;
}

/*
 *  Output:
 *        1 2 100 4 5
 *        p = 3, q = 0
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.5 : Reference in range-for + structured binding               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3};
    for (auto& x : v) x *= x;           // reference → original badla
    for (const auto& x : v) cout << x << " ";
    cout << endl;

    map<string, int> marks = {{"Shivani", 70}, {"Muskan", 85}};
    for (auto& [name, m] : marks) m += 5;   // C++17 binding by ref
    for (const auto& [name, m] : marks)
        cout << name << " = " << m << endl;

    return 0;
}

/*
 *  Output:
 *        1 4 9
 *        Muskan = 90
 *        Shivani = 75        ← map naam ke order (A-Z) mein
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.6 : Pointer vs reference side-by-side                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void incPtr(int* p) { if (p) (*p)++; }       // null check zaroori
void incRef(int& r) { r++; }                  // null ho hi nahi sakta

int main() {

    int a = 5;

    incPtr(&a);           // & lagana padta
    incRef(a);            // normal jaisa
    cout << "a = " << a << endl;

    incPtr(nullptr);      // pointer → "optional" argument possible
    // incRef(nullptr);   ✘ compile error

    // Pointer rebind ho sakta, reference nahi
    int b = 50;
    int* p = &a;  p = &b;
    cout << "*p = " << *p << "  (ab b ko point karta hai)\n";

    return 0;
}

/*
 *  Output:
 *        a = 7
 *        *p = 50  (ab b ko point karta hai)
 */
