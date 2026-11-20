/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       DIFFERENCE BETWEEN C AND C++                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌─────────────────────────────┬────────────────────────────────────────────┐
 *  │            C                │            C++                             │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Procedural & Structured     │ Multi-Paradigm language hai                │
 *  │ programming follow karta    │ (OOP + Procedural + Generic)               │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Data insecure hota hai      │ Data secure hota hai                       │
 *  │ (no encapsulation)          │ (encapsulation available)                  │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Middle-level (hardware ke   │ Middle-level + high-level                  │
 *  │ kareeb)                     │ features (class, template)                 │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Function Oriented hai       │ Object Oriented hai                        │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Top-Down approach           │ Bottom-Up approach                         │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Function Overloading        │ Function Overloading                       │
 *  │ supported NAHI hai          │ supported hai ✔                            │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ main() → int (purane C mein │ main() → hamesha int                       │
 *  │ "implicit int" chalta tha)  │ (void main ✘ allowed nahi)                 │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Default arguments NAHI      │ Default arguments ✔                        │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Reference variable NAHI     │ Reference (int& r = x) ✔                   │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ malloc() / free()           │ new / delete (+ malloc bhi)                │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ struct mein sirf data       │ struct / class mein data +                 │
 *  │                             │ functions + access specifiers              │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Templates NAHI              │ Templates + STL ✔                          │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ printf() / scanf()          │ cout / cin (+ printf bhi)                  │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Strings = char array        │ std::string class ✔                        │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ bool C99 se (_Bool /        │ bool built-in keyword                      │
 *  │ <stdbool.h>)                │                                            │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Exception Handling          │ Exception Handling                         │
 *  │ supported NAHI              │ supported hai (try/catch)                  │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ Namespace NAHI hota         │ Namespace hota hai                         │
 *  │                             │ (e.g. using namespace std)                 │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ File extension → .c         │ File extension → .cpp / .cc /              │
 *  │                             │ .cxx  (header → .h / .hpp)                 │
 *  └─────────────────────────────┴────────────────────────────────────────────┘
 *
 *  ✔ C++ lagbhag C ka SUPERSET hai → zyada tar C code C++ mein
 *    chal jaata hai (kuch exceptions: 10 file ka table dekho)
 *  ✔ C ki libraries C++ mein:  <stdio.h> → <cstdio>,
 *    <math.h> → <cmath>, <string.h> → <cstring>
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         PRE-PROCESSOR DIRECTIVES                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Pre-processor directive ek special instruction hoti hai
 *  jo compiler ko compilation se PEHLE execute hoti hai.
 *
 *  KEY POINTS:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Yeh compilation se pehle run hoti hai (pre = pehle)
 *  ✔ C++ ko highly portable banati hai
 *    → ek machine ka program doosri machine pe chal sakta hai
 *  ✔ Compilation ke time ek duplicate image banta hai
 *    original program ka
 *  ✔ Main function se pehle likhi jaati hai (usually)
 *    lekin zaroorat pade toh baad mein bhi likh sakte hain
 *  ✔ Semicolon ( ; ) se TERMINATE nahi hoti ← important!
 *  ✔ User apni khud ki pre-processor directive bana sakta hai
 *  ✔ Har directive # (hash) symbol se start hoti hai
 *
 *
 *  TYPES OF PRE-PROCESSOR DIRECTIVES
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   1) # include      → Header file ko program mein add karna
 *   2) # define       → Macro declaration (constant ya shortcut)
 *   3) # error        → Error generation (custom error message)
 *   4) # undef        → Predefined macro ko undefine karna
 *   5) # if / ifdef   → Conditional compilation
 *      # ifndef
 *      # else
 *      # endif
 *   6) # pragma       → Compiler-specific special instructions
 *
 *
 *  # include  →  DETAIL
 *  ────────────────────────────────────────────────────────────────────────────
 *  Kaam : Header file ko program file mein add karna
 *
 *  Syntax (2 tarike hote hain):
 *
 *    #include <filename.h>   → System/Library header files
 *    #include "filename.h"   → User-defined header files
 *
 *  Example:
 *    #include <iostream>     → input/output ke liye
 *    #include <math.h>       → maths functions ke liye
 *    #include <string.h>     → string functions ke liye
 *
 *
 *  HEADER FILE  →  DETAIL
 *  ────────────────────────────────────────────────────────────────────────────
 *  Header file ek program file hoti hai jisme:
 *
 *  ✔ Library functions ki definitions hoti hain
 *  ✔ Pre-defined functions ke declarations hote hain
 *    (e.g. cout, cin, sqrt, strlen, etc.)
 *  ✔ User apna khud ka header file bhi bana sakta hai
 *    (extension → .h ya .hpp)
 *
 *  Common Header Files:
 *  ┌──────────────────┬───────────────────────────────────────────────────────┐
 *  │  Header File     │  Kaam                                                 │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  <iostream>      │  cin, cout (input/output)                             │
 *  │  <cmath>         │  sqrt, pow, abs (maths)                               │
 *  │  <cstring>       │  strlen, strcpy (strings)                             │
 *  │  <algorithm>     │  sort, min, max                                       │
 *  │  <vector>        │  dynamic arrays                                       │
 *  │  <fstream>       │  file read/write                                      │
 *  └──────────────────┴───────────────────────────────────────────────────────┘
 *
 *  ✔ # define, # if, macros ki poori detail → 33_Preprocessor.cpp
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Same kaam → C style vs C++ style
// ─────────────────────────────────────────────────────────────────────────────

#include <cstdio>          // C ka printf
#include <cstdlib>         // C ka malloc / free
#include <iostream>        // C++ ka cout
#include <string>
using namespace std;

int main() {

    // ── C style ──
    printf("C style   : %d + %d = %d\n", 2, 3, 2 + 3);
    int* arrC = (int*)malloc(3 * sizeof(int));   // cast zaroori (C++)
    arrC[0] = 10;
    printf("malloc    : %d\n", arrC[0]);
    free(arrC);

    // ── C++ style ──
    cout << "C++ style : " << 2 << " + " << 3 << " = " << 2 + 3 << endl;
    int* arrCpp = new int[3]{10, 20, 30};
    cout << "new       : " << arrCpp[0] << endl;
    delete[] arrCpp;

    string name = "C++";                 // C mein char name[] = ...
    cout << "string    : " << name + " rocks" << endl;

    return 0;
}

/*
 *  Output:
 *        C style   : 2 + 3 = 5
 *        malloc    : 10
 *        C++ style : 2 + 3 = 5
 *        new       : 10
 *        string    : C++ rocks
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : C++ ke features jo C mein nahi hain
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

namespace Math {                                  // 1. namespace
    int square(int x)       { return x * x; }     // 2. overloading
    double square(double x) { return x * x; }
}

void greet(const char* name = "Guest") {          // 3. default arg
    cout << "Hello, " << name << endl;
}

void addOne(int& n) { n++; }                      // 4. reference

struct Point {                                    // 5. struct + fn
    int x, y;
    void show() const { cout << "(" << x << ", " << y << ")\n"; }
};

int main() {

    cout << Math::square(4) << " " << Math::square(2.5) << endl;

    greet();
    greet("Ankit");

    int a = 5;
    addOne(a);
    cout << "a = " << a << endl;

    Point p{3, 4};
    p.show();

    bool ok = true;                               // 6. bool keyword
    cout << boolalpha << "ok = " << ok << endl;

    try {                                         // 7. exceptions
        throw 42;
    } catch (int e) {
        cout << "exception pakda: " << e << endl;
    }

    return 0;
}

/*
 *  Output:
 *        16 6.25
 *        Hello, Guest
 *        Hello, Ankit
 *        a = 6
 *        (3, 4)
 *        ok = true
 *        exception pakda: 42
 */