/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              POINTERS IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  First: what is a memory address?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ RAM is like a very long street of small boxes (1 byte each).
 *    Every box has a house number = its ADDRESS.
 *  ✔ Jab tum  int x = 10;  likhte ho, compiler 4 boxes reserve karta hai
 *    aur unme 10 rakh deta hai. x us jagah ka NAAM hai.
 *
 *        address:   1000  1001  1002  1003  1004 ...
 *                  ┌─────┬─────┬─────┬─────┬─────┐
 *        memory:   │       x = 10          │ ... │
 *                  └─────┴─────┴─────┴─────┴─────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  WHAT IS A POINTER?                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a pointer is a variable that stores the ADDRESS of
 *    another variable (not the value itself).
 *  ✔ Simple words me: pointer ek "chit" hai jisme kisi ghar ka address
 *    likha hai. Chit se tum us ghar tak pahunch ke andar ka saamaan
 *    dekh bhi sakte ho aur badal bhi sakte ho.
 *
 *  Syntax:
 *        type* name = &variable;
 *        int*  p    = &x;          // p stores the address of x
 *
 *        int  x = 10;
 *        int* p = &x;
 *
 *              x                          p
 *          ┌────────┐                ┌────────┐
 *          │   10   │ ◄───────────── │  1000  │  ← p ke andar x ka
 *          └────────┘                └────────┘    ADDRESS hai
 *          address 1000              address 2000
 *                                    (p ka apna address)
 *
 *  The two operators
 *  ────────────────────────────────────────────────────────────────────────────
 *   OPERATOR  NAME          EASY MEANING                    EXAMPLE
 *   ────────  ────────────  ──────────────────────────────  ─────────────
 *   &x        address-of    "give me the address of x"      &x  → 1000
 *   *p        dereference   "go to the address in p and     *p  → 10
 *                           use the value there"
 *
 *  ⚠ The * sign has TWO jobs — confuse mat hona:
 *        int* p = &x;      ← in a DECLARATION: "p is a pointer"
 *        *p = 25;          ← in an EXPRESSION: "the value p points to"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        int*    p = &x;          // pointer to int
 *        double* d = &y;          // pointer to double
 *        int*    q = nullptr;     // points nowhere (C++11) ✔
 *
 *  ✔ Pointer ka TYPE batata hai ki address par KIS type ki value hai
 *    (int* → wahan int milega). Isliye double* me int ka address nahi
 *    daal sakte.
 *  ✔ Pointer ka SIZE type pe depend nahi karta: sirf address store hota
 *    hai → 64-bit system par hamesha 8 bytes
 *
 *  ⚠ Common mistakes
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ int* a, b;   → sirf a pointer hai, b normal int hai!
 *    (safer: ek line me ek pointer declare karo)
 *  ✔ int* p;  *p = 5;   → "wild pointer": p me koi random address hai,
 *    likhne se crash / memory corruption. Hamesha initialize karo.
 *  ✔ NULL / 0 ki jagah hamesha nullptr likho (type-safe hai)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  NULLPTR  —  "points to nothing"                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: nullptr is a special value meaning "this pointer does
 *    not point to any object right now".
 *  ✔ *nullptr karna = crash (undefined behaviour). Isliye dereference
 *    se pehle check karo:
 *
 *        if (p != nullptr) { use *p }       // or simply:  if (p)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  POINTER ARITHMETIC                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: adding n to a pointer moves it n ELEMENTS forward
 *    (not n bytes). The compiler multiplies by sizeof(type) for you.
 *
 *        int arr[4] = {10, 20, 30, 40};      // int = 4 bytes
 *        int* p = arr;
 *
 *        address:  1000      1004      1008      1012      1016
 *                 ┌─────────┬─────────┬─────────┬─────────┐
 *                 │   10    │   20    │   30    │   40    │
 *                 └─────────┴─────────┴─────────┴─────────┘
 *                   ▲         ▲         ▲                   ▲
 *                   p        p+1       p+2               p+4 = "end"
 *                                                     (one PAST the last
 *                                                      — don't read it)
 *
 *   OPERATION      ALLOWED?   MEANING
 *   ─────────────  ─────────  ─────────────────────────────────────────
 *   p + n, p - n   ✔          move n elements forward / back
 *   p++, p--       ✔          next / previous element
 *   p2 - p1        ✔          how many elements between them
 *   p1 < p2, ==    ✔          compare positions (same array only)
 *   p1 + p2        ✘          adding two addresses makes no sense
 *   p * 2, p / 2   ✘          not allowed
 *
 *  ✔ Golden rule:   arr[i]  ==  *(arr + i)
 *    Array indexing andar se pointer arithmetic hi hai!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  POINTERS AND ARRAYS  —  "array decay"                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: when you use an array's name in most expressions, it
 *    turns into a pointer to its FIRST element. This is called "decay".
 *
 *        int arr[5];
 *        int* p = arr;          // same as  int* p = &arr[0];
 *
 *  ⚠ Decay ka side effect: function me array bhejo to sirf POINTER
 *    jaata hai, size kho jaata hai:
 *        void f(int a[])  ≡  void f(int* a)
 *        sizeof(a) inside f = 8 (pointer size), NOT the array size!
 *    Isliye size alag se bhejo, ya std::array / vector / span use karo.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  CONST AND POINTERS  —  read RIGHT to LEFT                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax (4 combinations):
 *        int*             p;   // pointer to int
 *        const int*       p;   // pointer to CONST int
 *        int* const       p;   // CONST pointer to int
 *        const int* const p;   // const pointer to const int
 *
 *  ✔ Trick: declaration ko right se left padho:
 *        const int* p        →  "p is a pointer to an int that is const"
 *        int* const p        →  "p is a const pointer to an int"
 *  ✔ Ya simple rule:  const  * ke LEFT me → VALUE locked
 *                     const  * ke RIGHT me → POINTER (address) locked
 *
 *   DECLARATION           CHANGE VALUE (*p = 5)?   CHANGE POINTER (p = &b)?
 *   ────────────────────  ───────────────────────  ────────────────────────
 *   int* p                ✔                        ✔
 *   const int* p          ✘                        ✔
 *   int* const p          ✔                        ✘
 *   const int* const p    ✘                        ✘
 *
 *  ✔ Function parameters me  const T*  use karo jab sirf PADHNA hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  SPECIAL KINDS OF POINTERS                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KIND               EASY DEFINITION                             SAFE?
 *   ─────────────────  ───────────────────────────────────────     ──────────
 *   null pointer       points to nothing (nullptr)                 ✔ if checked
 *   wild pointer       never initialized, random address           ✘ crash
 *   dangling pointer   points to memory that is already gone       ✘ crash
 *                      (freed / out of scope)   
 *   void*              can hold ANY type's address, but you        ⚠ careful
 *                      must cast it back before use   
 *   int** (double)     a pointer that stores the address of        ✔
 *                      another pointer   
 *   function pointer   stores a function's address → file 22       ✔
 *   smart pointer      owns heap memory,frees it itself → file 42  ✔✔ best
 *                      
 *
 *  Dangling pointer picture
 *  ────────────────────────────────────────────────────────────────────────────
 *        int* bad() { int x = 5; return &x; }
 *
 *        inside bad():   x ┌───┐ ◄── &x
 *                          │ 5 │
 *                          └───┘
 *        after return:   x is DESTROYED, but the caller still holds
 *                        the old address → reading it = garbage / crash
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  POINTER TO POINTER  (int**)                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a pointer that stores the address of another pointer.
 *  ✔ Kab chahiye? Jab function ko caller ka POINTER khud badalna ho
 *    (C-style APIs, 2D dynamic arrays).
 *
 *        int x = 5;   int* p = &x;   int** pp = &p;
 *
 *          pp ──────► p ──────► x
 *        ┌──────┐   ┌──────┐   ┌──────┐
 *        │ 2000 │   │ 1000 │   │  5   │
 *        └──────┘   └──────┘   └──────┘
 *        addr 3000  addr 2000  addr 1000
 *
 *        *pp  = p (address 1000)        **pp = x (value 5)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   9)  POINTERS WITH FUNCTIONS AND STRUCTS                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pass by pointer — function can change the caller's variable:
 *        void inc(int* p) { (*p)++; }        // call:  inc(&x);
 *
 *  Arrow operator — reach a member through a pointer:
 *        Student* sp = &s;
 *        sp->name        // same as  (*sp).name
 *
 *  ✔ (*sp).name me brackets zaroori hain, kyunki . ka priority * se
 *    zyada hai. Isliye -> banaya gaya — chhota aur clear.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   10)  POINTER vs REFERENCE  (preview of file 27)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINTER (int* p)                    REFERENCE (int& r)
 *   ──────────────────────────────────  ──────────────────────────────────
 *   stores an address                   is just another NAME for x
 *   can be nullptr                      must refer to something
 *   can point somewhere else later      bound once, forever
 *   use *p to reach the value           use r directly
 *   needed for: optional / re-pointing  preferred for function params
 *   / arrays / heap / C APIs
 *
 *  ✔ Modern C++ advice: references for parameters, smart pointers for
 *    owning heap memory, raw pointers only for "non-owning, may be
 *    null" situations
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.1 : & and * basics                                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int  x = 10;
    int* p = &x;                       // p stores the address of x

    cout << "x  = " << x  << endl;     // x  = 10
    cout << "&x = " << &x << endl;     // &x = 0x5ffe9c   (address varies)
    cout << "p  = " << p  << endl;     // p  = 0x5ffe9c   (same address)
    cout << "*p = " << *p << endl;     // *p = 10         (value via p)
    cout << "&p = " << &p << endl;     // &p = 0x5ffe90   (p's OWN address)

    *p = 25;                           // change x THROUGH the pointer
    cout << "after *p = 25, x = " << x << endl;     // after *p = 25, x = 25

    cout << "sizeof(p) = " << sizeof(p) << " bytes" << endl;   // 8 bytes
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.2 : nullptr + safe check                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void show(int* p) {
    if (p == nullptr) {                // or simply:  if (!p)
        cout << "null pointer, skipping" << endl;
        return;
    }
    cout << "value = " << *p << endl;
}

int main() {

    int  a  = 42;
    int* p1 = &a;
    int* p2 = nullptr;

    show(p1);                          // value = 42
    show(p2);                          // null pointer, skipping

    // ⚠ int* m, n;  → n is NOT a pointer
    int *m, n;
    (void)m;                           // avoid "unused" warning
    cout << "sizeof(n) = " << sizeof(n) << " (an int)" << endl;   // 4
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.3 : pointer arithmetic + arrays                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int arr[] = {10, 20, 30, 40, 50};
    int* p = arr;                         // same as &arr[0]

    cout << *p << endl;                   // 10
    cout << *(p + 2) << endl;             // 30   (same as arr[2])

    p++;                                  // move to the next element
    cout << *p << endl;                   // 20

    int* end = arr + 5;                   // one PAST the last element
    cout << end - arr << " elements" << endl;     // 5 elements

    for (int* q = arr; q != end; ++q) cout << *q << " ";
    cout << endl;                         // 10 20 30 40 50

    double d[2];
    cout << "int*    + 1 moves "
         << (char*)(arr + 1) - (char*)arr << " bytes" << endl;   // 4 bytes
    cout << "double* + 1 moves "
         << (char*)(d + 1) - (char*)d << " bytes" << endl;       // 8 bytes
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.4 : array decay -> the size is lost in a function             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void printSize(int a[]) {                 // really:  int* a
    cout << "inside function: " << sizeof(a) << " bytes" << endl;
}

void printAll(const int* a, int n) {      // ✔ pass the size separately
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    cout << "in main: " << sizeof(arr) << " bytes" << endl;
    // in main: 20 bytes
    printSize(arr);                       // inside function: 8 bytes
    printAll(arr, 5);                     // 1 2 3 4 5
    return 0;
}
// (g++ even warns: 'sizeof' on array function parameter will return
//  size of 'int*')


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.5 : pass by pointer -> swap + "returning" two values          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void swapByValue(int a, int b) {          // gets COPIES
    int t = a; a = b; b = t;
}
void swapByPointer(int* a, int* b) {      // gets ADDRESSES
    int t = *a; *a = *b; *b = t;
}

void minMax(const int arr[], int n, int* mn, int* mx) {   // output params
    *mn = *mx = arr[0];
    for (int i = 1; i < n; ++i) {
        if (arr[i] < *mn) *mn = arr[i];
        if (arr[i] > *mx) *mx = arr[i];
    }
}

int main() {

    int x = 1, y = 2;
    swapByValue(x, y);
    cout << "by value  : x=" << x << " y=" << y << endl;   // x=1 y=2 (same)
    swapByPointer(&x, &y);
    cout << "by pointer: x=" << x << " y=" << y << endl;   // x=2 y=1 (swapped)

    int a[] = {4, 9, 1, 7};
    int lo, hi;
    minMax(a, 4, &lo, &hi);
    cout << "min=" << lo << " max=" << hi << endl;         // min=1 max=9
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.6 : const + pointer (the 4 combinations)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int a = 1, b = 2;

    const int* p1 = &a;      // value locked
    // *p1 = 5;              ✘ error: value is const
    p1 = &b;                 // ✔ pointer can move
    cout << "*p1 = " << *p1 << endl;        // *p1 = 2

    int* const p2 = &a;      // pointer locked
    *p2 = 10;                // ✔ value can change
    // p2 = &b;              ✘ error: pointer is const
    cout << "a = " << a << endl;            // a = 10

    const int* const p3 = &b;               // both locked
    // *p3 = 1;  p3 = &a;    ✘ both errors
    cout << "*p3 = " << *p3 << endl;        // *p3 = 2
    return 0;
}
// ✔ const LEFT of *  → value locked
//   const RIGHT of * → pointer locked


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.7 : pointer to pointer (int**)                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void pointTo(int** pp, int* target) {   // change the CALLER's pointer
    *pp = target;
}

int main() {

    int   x  = 5;
    int*  p  = &x;
    int** pp = &p;

    cout << x << " " << *p << " " << **pp << endl;     // 5 5 5

    **pp = 50;                          // pp → p → x
    cout << "x = " << x << endl;        // x = 50

    int y = 99;
    pointTo(&p, &y);                    // now p points to y
    cout << "*p = " << *p << endl;      // *p = 99
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.8 : void* (generic pointer)                                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void printAny(void* data, char type) {
    switch (type) {                   // YOU must remember the real type
        case 'i': cout << *static_cast<int*>(data) << endl; break;
        case 'd': cout << *static_cast<double*>(data) << endl; break;
        case 'c': cout << *static_cast<char*>(data) << endl; break;
    }
}

int main() {

    int i = 7; double d = 3.5; char c = 'Z';
    printAny(&i, 'i');                // 7
    printAny(&d, 'd');                // 3.5
    printAny(&c, 'c');                // Z

    // ⚠ a void* can't be dereferenced or used in arithmetic directly
    // ✔ modern C++: templates / std::variant / std::any are safer
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.9 : pointer to struct  ( -> )                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int    marks;
};

void addBonus(Student* s, int bonus) {
    s->marks += bonus;                 // same as (*s).marks += bonus
}

int main() {

    Student s{"Khushi", 80};
    Student* sp = &s;

    cout << sp->name << " : " << (*sp).marks << endl;  // Khushi : 80
    addBonus(sp, 5);
    cout << "after bonus: " << s.marks << endl;        // after bonus: 85

    Student list[] = {{"A", 50}, {"B", 70}, {"C", 90}};
    for (Student* p = list; p != list + 3; ++p)
        cout << p->name << "=" << p->marks << " ";
    cout << endl;                                      // A=50 B=70 C=90
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.10 : dangling pointer -> the mistake and the fixes            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// ✘ WRONG: returns the address of a local that dies at return
// int* bad() { int x = 5; return &x; }

int good() { int x = 5; return x; }          // ✔ fix 1: return the VALUE

int* counter() {                             // ✔ fix 2: static local
    static int c = 0;                        //   (lives for the whole
    ++c;                                     //    program)
    return &c;
}

int main() {

    cout << "good() = " << good() << endl;       // good() = 5
    counter();
    int* c = counter();
    cout << "*counter() = " << *c << endl;       // *counter() = 2

    int* h = new int(10);                        // heap memory
    delete h;                                    // memory gone ...
    h = nullptr;                                 // ✔ ... so reset the pointer
    cout << (h == nullptr ? "h is safe (null)" : "h dangles") << endl;
    // h is safe (null)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.11 : pointer vs reference side by side                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void incPtr(int* p) { if (p) (*p)++; }       // may be null → check
void incRef(int& r) { r++; }                 // always valid, cleaner

int main() {
    int x = 1;

    incPtr(&x);                              // must pass the ADDRESS
    incRef(x);                               // pass x itself
    cout << "x = " << x << endl;             // x = 3

    int y = 100;
    int* p = &x;
    p = &y;                                  // ✔ a pointer can re-point
    int& r = x;
    r = y;                                   // ⚠ this COPIES y into x,
                                             //   r still refers to x
    cout << "*p = " << *p << ", x = " << x << endl;     // *p = 100, x = 100
    incPtr(nullptr);                         // safe: the check skips it
    return 0;
}
