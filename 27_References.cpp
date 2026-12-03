/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             REFERENCES IN C++                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a reference?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a reference is another NAME for a variable that
 *    already exists (an "alias"). 
 *  ✔ Using the reference = using the original variable.
 *  ✔ Simple words me: jaise "Rahul" ko ghar par "Bittu" bulate hain —
 *    insaan ek hi hai, naam do. Bittu ko chot lagi = Rahul ko chot lagi.
 *
 *  Syntax:
 *        type& name = existingVariable;
 *        int&  r    = x;             // r is another name for x
 *
 *        int  x = 10;
 *        int& r = x;
 *
 *              x   r                 ← two names ...
 *              └─┬─┘
 *            ┌───▼───┐
 *            │  10   │               ← ... ONE box in memory
 *            └───────┘
 *            address 1000   (&x == &r, same address)
 *
 *  ✔ Andar se compiler ise aksar pointer jaisa banata hai, par tumhe
 *    na & lagana padta hai na * — normal variable jaisa use karo.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE 4 RULES OF REFERENCES                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   RULE                                  EXAMPLE
 *   ────────────────────────────────────  ─────────────────────────────────
 *   1. must be initialized when created   int& r;          ✘ error
 *   2. can NEVER be re-bound to another   r = y;  copies y INTO x,
 *      variable                           r still refers to x
 *   3. there is no "null reference"       int& r = nullptr; ✘
 *   4. no reference-to-reference, no      int& arr[3];     ✘
 *      array of references
 *
 *  ⚠ Rule 2 sabse zyada confuse karta hai:
 *
 *        int x = 1, y = 99;
 *        int& r = x;
 *        r = y;              ← NOT "now r means y"
 *                            ← it means  x = 99  (value copied)
 *
 *            before            after r = y
 *        x,r ┌────┐   y      x,r ┌────┐   y
 *            │ 1  │  [99]        │ 99 │  [99]     r is STILL x
 *            └────┘              └────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  const REFERENCE  —  "read-only name"                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a const reference lets you READ the variable through
 *    it, but not change it.
 *
 *  Syntax:
 *        const type& name = something;
 *        const int&  r    = x;          // can read r, can't write r
 *
 *  ✔ Special power: a const& can bind to a TEMPORARY / literal, and
 *    keeps that temporary ALIVE as long as the reference lives:
 *        const int& a = 5;             ✔
 *        int&       b = 5;             ✘ (non-const can't)
 *        const string& s = string("hi") + "!";    ✔ temporary kept alive
 *
 *  ✔ Big objects ko function me bhejne ka BEST tarika:
 *        void print(const string& s);   → no copy + no accidental change
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  REFERENCES AS FUNCTION PARAMETERS                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PARAMETER       COPY MADE?   CAN CHANGE CALLER?   USE WHEN
 *   ──────────────  ───────────  ───────────────────  ─────────────────────
 *   T x             yes          no                   small types (int,
 *                                                     char, double)
 *   T& x            no           yes                  function must MODIFY
 *                                                     the caller's object
 *   const T& x      no           no                   big objects, read only
 *                                                     (string, vector …)
 *   T* x            no           yes                  "optional": may pass
 *                                                     nullptr
 *
 *        caller:  int a = 1;  byRef(a);
 *
 *        byValue(int n):   a ┌───┐   n ┌───┐   ← separate COPY
 *                            │ 1 │     │ 1 │
 *        byRef(int& n):    a,n ┌───┐           ← same box
 *                              │ 1 │
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  RETURNING A REFERENCE                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        type& functionName(...) { return someLongLivedObject; }
 *
 *  ✔ The caller gets the ORIGINAL object, not a copy → it can even be
 *    assigned to:  at(2) = 100;
 *  ✔ Used by: operator[] of vector, getters of big members, operator=
 *    (returns *this for chaining a = b = c), cout << chaining
 *
 *  ⚠ NEVER return a reference to a LOCAL variable — it dies when the
 *    function returns → "dangling reference" (garbage / crash)
 *
 *        int& bad() { int x = 5; return x; }   ✘ x is destroyed
 *        int& ok(vector<int>& v) { return v[0]; }  ✔ v outlives the call
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  REFERENCES IN LOOPS  (very common in real code)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   LOOP                          EACH x IS          USE WHEN
 *   ────────────────────────────  ─────────────────  ──────────────────────
 *   for (auto x : v)              a COPY             small types, or you
 *                                                    want a copy
 *   for (auto& x : v)             the real element   you MODIFY elements
 *   for (const auto& x : v)       the real element,  read big elements
 *                                 read-only          (strings, structs) ⭐
 *
 *  ⚠ for (auto x : v) { x = 0; }   → only the COPY changes, v same!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  lvalue vs rvalue REFERENCE  (preview)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int&  a = x;     // lvalue reference: binds to named things
 *        int&& b = 5;     // rvalue reference (C++11): binds to temporaries
 *
 *  ✔ Full detail → 41_MoveSemantics.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   POINTER vs REFERENCE  —  quick table                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT                POINTER (int* p)       REFERENCE (int& r)
 *   ───────────────────  ─────────────────────  ─────────────────────────
 *   what it is           a variable holding     another NAME for x
 *                        an address
 *   syntax to use        *p, p->m, &x to make   just r, r.m
 *   can be null?         yes (nullptr)          no
 *   change target later? yes (p = &y)           no (bound forever)
 *   must initialize?     no (but you should)    yes
 *   arithmetic (p++)?    yes                    no
 *   its own address?     yes, different         same as the original
 *   typical use          optional, heap,        function params, return
 *                        arrays, C APIs         values, loop variables
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.1 : reference basics (alias) + the "no re-binding" rule       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int  x = 10;
    int& r = x;                      // r is another name for x

    r = 20;                          // changes x
    cout << "x = " << x << ", r = " << r << endl;      // x = 20, r = 20
    cout << boolalpha << (&x == &r) << endl;           // true (same memory)

    int y = 99;
    r = y;                           // ⚠ NOT re-binding: copies 99 into x
    cout << "x = " << x << endl;     // x = 99
    y = 1;
    cout << "r = " << r << endl;     // r = 99   (r is still x, not y)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.2 : pass by value vs reference vs const reference             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void byValue(int n) {                   // changes a COPY
    n += 100;
    cout << "  inside byValue: n = " << n << endl;
}
void byRef(int& n)           { n += 100; }       // changes the original
void byConstRef(const int& n) {
    // n += 100;                 ✘ error: n is read-only
    cout << "  const ref can read: " << n << endl;
}

int main() {
    int a = 1;
    byValue(a);                      //   inside byValue: n = 101
    cout << "after byValue: a = " << a << endl;   // a = 1  (unchanged)
    byRef(a);     cout << "after byRef:   a = " << a << endl;   // a = 101
    byConstRef(a);                   //   const ref can read: 101
    byConstRef(5);                   //   const ref can read: 5
                                     // (int& would reject the literal 5)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.3 : const& avoids copying a big object                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Big {
    string data = string(1000000, 'x');      // 1 MB
    Big() = default;
    Big(const Big& o) : data(o.data) { cout << "  [1 MB COPIED!]" << endl; }
};

size_t lenCopy(Big b)        { return b.data.size(); }   // copy made
size_t lenRef(const Big& b)  { return b.data.size(); }   // no copy

int main() {
    Big big;
    cout << "lenCopy:" << endl;  lenCopy(big);    //   [1 MB COPIED!]
    cout << "lenRef:" << endl;   lenRef(big);     //   (nothing printed)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.4 : const& keeps a temporary alive                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

string makeName() { return "Ravi Kumar"; }

int main() {
    // string& bad = makeName();       ✘ error: non-const & to a temporary
    const string& name = makeName();   // ✔ the temporary lives as long
                                       //   as `name` lives
    cout << name << " (" << name.size() << " chars)" << endl;
    // Ravi Kumar (10 chars)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.5 : returning a reference                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int arr[5] = {1, 2, 3, 4, 5};

int& at(int i) { return arr[i]; }               // arr outlives the call ✔

int& larger(int& a, int& b) { return a > b ? a : b; }

int main() {

    at(2) = 100;                     // a function call on the LEFT of =
    for (int x : arr) cout << x << " ";
    cout << endl;                    // 1 2 100 4 5

    int p = 3, q = 8;
    larger(p, q) = 0;                // the bigger one becomes 0
    cout << "p = " << p << ", q = " << q << endl;   // p = 3, q = 0

    // ✘ WRONG:  int& bad() { int x = 5; return x; }   → dangling
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.6 : references in loops (copy vs reference)                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3};
    for (auto x : v) { x = 0; cout << x << " "; }  // ⚠ COPIES set to 0
    cout << "| v[0] still " << v[0] << endl;       // 0 0 0 | v[0] still 1
    for (auto& x : v) x *= x;           // ✔ changes the real elements
    for (const auto& x : v) cout << x << " ";
    cout << endl;                       // 1 4 9

    map<string, int> marks = {{"Shivani", 70}, {"Muskan", 85}};
    for (auto& [name, m] : marks) m += 5;       // structured binding by &
    for (const auto& [name, m] : marks)
        cout << name << " = " << m << endl;
    // Muskan = 90
    // Shivani = 75        ← a map keeps keys sorted (A-Z)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.7 : a reference member must be set in the constructor         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Printer {
    ostream& out;                       // refers to a stream we don't own
    string prefix;
public:
    Printer(ostream& o, string p) : out(o), prefix(move(p)) {}  // must init
    void print(const string& msg) { out << prefix << msg << endl; }
};

int main() {
    Printer info(cout, "[info] ");
    Printer err(cerr, "[error] ");
    info.print("server started");       // [info] server started
    err.print("disk full");             // [error] disk full  (to stderr)
    return 0;
}
// ⚠ A class with a reference member can't be copy-ASSIGNED (a
//   reference can't be re-bound) — use a pointer or
//   std::reference_wrapper if you need that.


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 27.8 : pointer vs reference side by side                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void incPtr(int* p) { if (p) (*p)++; }       // must check for null
void incRef(int& r) { r++; }                 // can never be null

int main() {

    int a = 5;
    incPtr(&a);                 // must write & at the call
    incRef(a);                  // looks like a normal call
    cout << "a = " << a << endl;                // a = 7

    incPtr(nullptr);            // pointer → "optional" argument is possible
    // incRef(nullptr);         ✘ compile error

    int b = 50;
    int* p = &a;
    p = &b;                     // a pointer CAN point somewhere else
    cout << "*p = " << *p << endl;              // *p = 50
    return 0;
}
