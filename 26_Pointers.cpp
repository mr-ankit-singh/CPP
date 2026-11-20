/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              POINTERS IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pointer kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek variable jo kisi dusre variable ka ADDRESS rakhta hai
 *  ✔ Address ke through original value padh / badal sakte ho
 *
 *        int  x = 10;
 *        int* p = &x;
 *
 *           x                     p
 *        ┌──────┐              ┌──────┐
 *        │  10  │ ◄──────────  │ 1000 │
 *        └──────┘              └──────┘
 *        addr 1000             addr 2000
 *
 *   OPERATOR   NAAM          KAAM
 *   ─────────  ────────────  ──────────────────────────────
 *   &x         address-of    x ka address do
 *   *p         dereference   p jis address par hai, wahan
 *                            ki value
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int*    p = &x;          // int ka pointer
 *        double* d = &y;
 *        int*    q = nullptr;     // kahin point nahi (C++11) ✔
 *
 *  ⚠ int* a, b;   → sirf a pointer hai, b normal int!
 *  ⚠ Uninitialized pointer = "wild pointer" → crash
 *  ✔ NULL / 0 ki jagah hamesha nullptr likho
 *  ✔ Pointer size type par depend nahi:  64-bit = 8 byte
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  POINTER ARITHMETIC                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ p + 1  → agle ELEMENT par (sizeof(type) bytes aage)
 *        int* p  → +4 bytes     double* p → +8 bytes
 *  ✔ Allowed:  p++, p--, p + n, p - n, p2 - p1 (gap), compare
 *  ⚠ NOT allowed: p1 + p2, p * 2
 *  ✔ arr[i]  ==  *(arr + i)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  const AUR POINTER  (padho RIGHT se LEFT)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   DECLARATION           VALUE BADLO?  POINTER BADLO?
 *   ────────────────────  ────────────  ──────────────
 *   int* p                HAAN          HAAN
 *   const int* p          NAHI          HAAN   (pointer to const)
 *   int* const p          HAAN          NAHI   (const pointer)
 *   const int* const p    NAHI          NAHI
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  SPECIAL POINTERS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE             MATLAB
 *   ───────────────  ───────────────────────────────────────────
 *   nullptr          kahin point nahi karta
 *   void*            kisi bhi type ka address (cast karke use)
 *   int**            pointer to pointer (double pointer)
 *   Wild pointer     initialize hi nahi kiya
 *   Dangling pointer jis memory ko point karta tha wo free ho gayi
 *   Function pointer 22 file dekho
 *   Smart pointer    42 file dekho (modern C++ ✔)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  POINTER  &  FUNCTION                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Pass by pointer → function original badal sakta hai
 *        void inc(int* p) { (*p)++; }    inc(&x);
 *  ⚠ Local variable ka address RETURN mat karo → dangling
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  POINTER TO STRUCT / OBJECT  ( -> )                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Student* sp = &s;
 *        sp->name     ==   (*sp).name
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.1 : & aur * basics                                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int  x = 10;
    int* p = &x;                       // p mein x ka address

    cout << "x        = " << x  << endl;
    cout << "&x       = " << &x << endl;
    cout << "p        = " << p  << "   (same address)\n";
    cout << "*p       = " << *p << "   (value via pointer)\n";
    cout << "&p       = " << &p << "   (pointer ka apna address)\n";

    *p = 25;                           // pointer se x badla
    cout << "*p = 25 ke baad x = " << x << endl;

    cout << "sizeof(p) = " << sizeof(p) << " bytes\n";
    return 0;
}

/*
 *  Output (address alag honge):
 *        x        = 10
 *        &x       = 0x5ffe9c
 *        p        = 0x5ffe9c   (same address)
 *        *p       = 10   (value via pointer)
 *        &p       = 0x5ffe90   (pointer ka apna address)
 *        *p = 25 ke baad x = 25
 *        sizeof(p) = 8 bytes
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.2 : nullptr + safe check                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void show(int* p) {
    if (p == nullptr) {                // ya  if (!p)
        cout << "pointer null hai, skip\n";
        return;
    }
    cout << "value = " << *p << endl;
}

int main() {

    int  a = 42;
    int* p1 = &a;
    int* p2 = nullptr;

    show(p1);
    show(p2);                          // *nullptr = crash, check bachata

    // ⚠ int* a, b;  → b pointer NAHI hai
    int *m, n;
    (void)m;                           // unused warning hatane ke liye
    cout << "sizeof(n) = " << sizeof(n) << "  (int, pointer nahi)\n";
    return 0;
}

/*
 *  Output:
 *        value = 42
 *        pointer null hai, skip
 *        sizeof(n) = 4  (int, pointer nahi)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.3 : Pointer arithmetic + array                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int arr[] = {10, 20, 30, 40, 50};
    int* p = arr;                         // = &arr[0]

    cout << "*p       = " << *p       << endl;
    cout << "*(p + 2) = " << *(p + 2) << "   (= arr[2])\n";

    p++;                                  // agla element
    cout << "p++ → *p = " << *p << endl;

    int* end = arr + 5;                   // aakhri ke BAAD
    cout << "end - arr = " << end - arr << "  elements\n";

    // Pointer se loop
    cout << "loop     : ";
    for (int* q = arr; q != end; ++q) cout << *q << " ";
    cout << endl;

    double d[2];
    cout << "int* +1 → "
         << (char*)(arr + 1) - (char*)arr << " bytes aage\n";
    cout << "double* +1 → "
         << (char*)(d + 1) - (char*)d << " bytes aage\n";

    return 0;
}

/*
 *  Output:
 *        *p       = 10
 *        *(p + 2) = 30   (= arr[2])
 *        p++ → *p = 20
 *        end - arr = 5  elements
 *        loop     : 10 20 30 40 50
 *        int* +1 → 4 bytes aage
 *        double* +1 → 8 bytes aage
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.4 : Pass by pointer → swap                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void swapByValue(int a, int b)     { int t = a; a = b; b = t; }
void swapByPointer(int* a, int* b) { int t = *a; *a = *b; *b = t; }

// Kai values "return" karna → output parameters
void minMax(const int arr[], int n, int* mn, int* mx) {
    *mn = *mx = arr[0];
    for (int i = 1; i < n; ++i) {
        if (arr[i] < *mn) *mn = arr[i];
        if (arr[i] > *mx) *mx = arr[i];
    }
}

int main() {

    int x = 1, y = 2;
    swapByValue(x, y);
    cout << "by value   : x=" << x << " y=" << y << "  (nahi badla)\n";
    swapByPointer(&x, &y);
    cout << "by pointer : x=" << x << " y=" << y << "  (badal gaya)\n";

    int a[] = {4, 9, 1, 7};
    int lo, hi;
    minMax(a, 4, &lo, &hi);
    cout << "min=" << lo << " max=" << hi << endl;

    return 0;
}

/*
 *  Output:
 *        by value   : x=1 y=2  (nahi badla)
 *        by pointer : x=2 y=1  (badal gaya)
 *        min=1 max=9
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.5 : const + pointer (4 combinations)                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int a = 1, b = 2;

    const int* p1 = &a;      // value const
    // *p1 = 5;              ✘ error
    p1 = &b;                 // ✔ pointer badal sakte
    cout << "const int* p1     → *p1 = " << *p1 << endl;

    int* const p2 = &a;      // pointer const
    *p2 = 10;                // ✔ value badal sakte
    // p2 = &b;              ✘ error
    cout << "int* const p2     → a   = " << a << endl;

    const int* const p3 = &b;
    // *p3 = 1; p3 = &a;     ✘ dono error
    cout << "const int* const  → *p3 = " << *p3 << endl;

    return 0;
}

/*
 *  Output:
 *        const int* p1     → *p1 = 2
 *        int* const p2     → a   = 10
 *        const int* const  → *p3 = 2
 *
 *  ✔ Trick: '*' ke LEFT const → value const
 *           '*' ke RIGHT const → pointer const
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.6 : Pointer to pointer (int**)                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// Pointer ko hi function mein badalna ho → pointer ka pointer
void pointTo(int** pp, int* target) { *pp = target; }

int main() {

    int   x  = 5;
    int*  p  = &x;
    int** pp = &p;

    cout << "x     = " << x    << endl;
    cout << "*p    = " << *p   << endl;
    cout << "**pp  = " << **pp << endl;

    **pp = 50;
    cout << "**pp = 50 → x = " << x << endl;

    int y = 99;
    pointTo(&p, &y);
    cout << "pointTo ke baad *p = " << *p << endl;

    return 0;
}

/*
 *  Output:
 *        x     = 5
 *        *p    = 5
 *        **pp  = 5
 *        **pp = 50 → x = 50
 *        pointTo ke baad *p = 99
 *
 *        pp ──► p ──► x
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.7 : void* (generic pointer)                                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void printAny(void* data, char type) {
    switch (type) {                   // type khud batana padta hai
        case 'i': cout << *static_cast<int*>(data)    << endl; break;
        case 'd': cout << *static_cast<double*>(data) << endl; break;
        case 'c': cout << *static_cast<char*>(data)   << endl; break;
    }
}

int main() {

    int i = 7; double d = 3.5; char c = 'Z';
    printAny(&i, 'i');
    printAny(&d, 'd');
    printAny(&c, 'c');

    // ⚠ void* ko dereference nahi kar sakte, arithmetic bhi nahi
    // ✔ Modern C++ mein templates / std::any / std::variant better
    return 0;
}

/*
 *  Output:
 *        7
 *        3.5
 *        Z
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.8 : Pointer to struct  ( -> )                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int    marks;
};

void addBonus(Student* s, int bonus) {
    s->marks += bonus;                 // (*s).marks += bonus
}

int main() {

    Student s{"Khushi", 80};
    Student* sp = &s;

    cout << sp->name << " : " << (*sp).marks << endl;
    addBonus(sp, 5);
    cout << "bonus ke baad : " << s.marks << endl;

    // Array of structs + pointer
    Student list[] = {{"A", 50}, {"B", 70}, {"C", 90}};
    for (Student* p = list; p != list + 3; ++p)
        cout << p->name << "=" << p->marks << " ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        Khushi : 80
 *        bonus ke baad : 85
 *        A=50 B=70 C=90
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 26.9 : ⚠ Dangling pointer (galti samjho)                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// ✘ GALAT: local variable ka address return
// int* bad() { int x = 5; return &x; }   ← x function ke baad mar gaya

// ✔ SAHI 1: value return karo
int good() { int x = 5; return x; }

// ✔ SAHI 2: static local (program bhar zinda rehta hai)
int* counter() { static int c = 0; ++c; return &c; }

int main() {

    cout << "good()      = " << good() << endl;
    counter();
    int* c = counter();
    cout << "*counter()  = " << *c << endl;

    // Heap memory delete ke baad bhi dangling
    int* h = new int(10);
    delete h;
    h = nullptr;                       // ✔ delete ke baad null karo
    cout << "h null hai? " << (h == nullptr ? "haan" : "nahi") << endl;

    return 0;
}

/*
 *  Output:
 *        good()      = 5
 *        *counter()  = 2
 *        h null hai? haan
 */
