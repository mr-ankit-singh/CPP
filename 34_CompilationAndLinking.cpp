/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                COMPILATION PROCESS  &  MULTI-FILE PROGRAMS                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  How does a .cpp file become an .exe?  (4 steps)
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   main.cpp ──► [1 PREPROCESS] ──► main.i   #include text pasted in,
 *                                             macros replaced
 *            ──► [2 COMPILE]    ──► main.s   C++ → assembly code
 *            ──► [3 ASSEMBLE]   ──► main.o   assembly → machine code
 *                                             ("object file")
 *   math.o  ─┐
 *   main.o  ─┼─► [4 LINK]       ──► app.exe  all .o files + libraries
 *   libs    ─┘                                joined into ONE program
 *
 *   STEP         EASY DEFINITION                     ITS TYPICAL ERROR
 *   ───────────  ──────────────────────────────────  ─────────────────────
 *   preprocess   a text tool: pastes headers,        "file not found"
 *                replaces macros, handles #if
 *   compile      checks C++ rules, turns ONE .cpp    syntax / type errors
 *                into assembly
 *   assemble     turns assembly into machine code    (rare)
 *                (an .o file per .cpp)
 *   link         connects the .o files: every        "undefined reference"
 *                function used must exist somewhere  "multiple definition"
 *
 *   COMMAND                          STOPS AFTER
 *   ───────────────────────────────  ─────────────────────────────────────
 *   g++ -E main.cpp                  preprocessing (prints the result)
 *   g++ -S main.cpp                  compiling   → main.s
 *   g++ -c main.cpp                  assembling  → main.o
 *   g++ main.o math.o -o app         linking     → app.exe
 *   g++ main.cpp math.cpp -o app     everything in one go
 *
 *  ✔ Important idea: every .cpp is compiled ALONE (it is called a
 *    "translation unit"). While compiling main.cpp the compiler knows
 *    NOTHING about math.cpp — it only trusts the DECLARATIONS it sees.
 *    The LINKER later checks that the promised functions really exist.
 *  ✔ Simple shabdon me: compiler har file ko ALAG se padhta hai aur
 *    "promise" (declaration) par bharosa karta hai. Linker baad me sab
 *    files jodta hai aur check karta hai ki promise poora hua ya nahi.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARATION vs DEFINITION                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition — DECLARATION: tells the compiler that something
 *    EXISTS (its name and type), so the code can use it.
 *  ✔ Definition — DEFINITION: actually CREATES it (the function body,
 *    the variable's memory, the class's full layout).
 *
 *   DECLARATION ("promise")       DEFINITION ("the real thing")
 *   ────────────────────────────  ─────────────────────────────────────
 *   int add(int, int);            int add(int a, int b) { return a+b; }
 *   extern int count;             int count = 0;
 *   class Car;   (forward decl)   class Car { ... };
 *
 *  ✔ Declarations can appear MANY times
 *  ✔ A definition must appear EXACTLY ONCE in the whole program →
 *    ONE DEFINITION RULE (ODR)
 *  ✔ Yaad rakhne ka tareeka: declaration = "main hoon" (naam batao),
 *    definition = "yeh raha main" (asli cheez banao). Naam 10 baar
 *    bata sakte ho, par asli cheez sirf 1 baar banti hai.
 *
 *  What the linker does with them
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        main.o                                math.o
 *        ┌───────────────────────────┐        ┌───────────────────────────┐
 *        │ calls add(int,int)        │        │ DEFINES add(int,int)      │
 *        │ "I NEED: add"             │───────►│ "I HAVE: add"             │
 *        │ "I NEED: callCount"       │───────►│ "I HAVE: callCount"       │
 *        └───────────────────────────┘        └───────────────────────────┘
 *
 *        NEED with no HAVE            → "undefined reference to add"
 *        the same HAVE in two files   → "multiple definition of add"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  HEADER (.h)  vs  SOURCE (.cpp)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Header = the "menu card": what is available (declarations)
 *  ✔ Source = the "kitchen": how it is made (definitions)
 *  ✔ Customer (main.cpp) ko sirf menu dikhta hai — kitchen ka andar ka
 *    kaam usse chhupa rehta hai. Kitchen badlo, menu same → baaki files
 *    ko dobara compile nahi karna padta.
 *
 *   project/
 *   ├── math_utils.h      ← DECLARATIONS
 *   ├── math_utils.cpp    ← DEFINITIONS
 *   └── main.cpp          ← #include "math_utils.h", then use it
 *
 *  ── math_utils.h ──────────────────────────────────────
 *        #pragma once                  // include this file only once
 *        int  add(int a, int b);
 *        extern int callCount;
 *        class Counter {
 *        public:
 *            void inc();
 *            int  get() const;
 *        private:
 *            int value = 0;
 *        };
 *
 *  ── math_utils.cpp ────────────────────────────────────
 *        #include "math_utils.h"
 *        int callCount = 0;
 *        int add(int a, int b) { ++callCount; return a + b; }
 *        void Counter::inc()       { ++value; }
 *        int  Counter::get() const { return value; }
 *
 *  ── main.cpp ──────────────────────────────────────────
 *        #include <iostream>
 *        #include "math_utils.h"
 *        int main() {
 *            std::cout << add(2, 3) << "\n";
 *        }
 *
 *  Build:   g++ -std=c++20 main.cpp math_utils.cpp -o app
 *
 *   PUT IN A HEADER ✔                  KEEP OUT OF A HEADER ✘
 *   ─────────────────────────────────  ─────────────────────────────────
 *   function declarations              normal function bodies
 *   class definitions                  non-inline global variables
 *   templates (whole body)             using namespace std;
 *   inline / constexpr functions
 *   constants (constexpr / inline)
 *
 *  ✔ #include "x.h" = literally copy-paste x.h's text at that spot.
 *    Include guards (#pragma once / #ifndef) stop the same header being
 *    pasted twice into one .cpp → PROGRAM 34.5
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  LINKAGE  —  who can see a name?                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   LINKAGE     MEANING                          HOW YOU GET IT
 *   ──────────  ───────────────────────────────  ─────────────────────────
 *   external    visible from ALL .cpp files      normal global / function
 *   internal    visible only in THIS .cpp file   static, anonymous
 *                                                namespace, const global
 *   none        visible only in this block       local variables
 *
 *  ✔ Socho: external = "public notice board" (sab files padh sakti
 *    hain), internal = "ghar ki diary" (sirf yahi file padhti hai)
 *  ✔ A const global has INTERNAL linkage by default in C++
 *  ✔ inline functions / variables (C++17) may be DEFINED in a header
 *    included by many .cpp files without breaking the ODR
 *  ✔ Detail → 31_StorageClasses.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON LINKER ERRORS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ERROR                          REASON / FIX
 *   ─────────────────────────────  ───────────────────────────────────────
 *   undefined reference to 'f'     declared but never defined, OR the .cpp
 *                                  with the definition wasn't given to g++
 *                                  → add that file to the build command
 *   multiple definition of 'x'     a definition in a header included by 2
 *                                  .cpp files → move it to one .cpp, or
 *                                  make it inline
 *   undefined reference to         no main() function in the program
 *   'WinMain' / 'main'
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  USEFUL g++ FLAGS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FLAG                   WHAT IT DOES
 *   ─────────────────────  ─────────────────────────────────────────────
 *   -std=c++20             choose the C++ version
 *   -Wall -Wextra          more warnings (always use them!)
 *   -Werror                treat warnings as errors
 *   -O0 / -O2 / -O3        optimization level (0 = none, for debugging)
 *   -g                     add debug info (for gdb / VS Code debugger)
 *   -fsanitize=address     find memory bugs at run time
 *   -fsanitize=undefined   find undefined behaviour at run time
 *   -I folder              where to look for headers
 *   -L folder -lname       where to find a library, and link it
 *   -DNAME=value           define a macro from the command line
 *   -c                     compile only (make .o, don't link)
 *
 *  ✔ Big projects use a build system: CMake (file 53) / Makefile
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  STATIC vs DYNAMIC LIBRARIES                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a library is pre-compiled code you link into your
 *    program (math, networking, GUI …).
 *
 *   POINT          STATIC (.a / .lib)           DYNAMIC (.so / .dll)
 *   ─────────────  ───────────────────────────  ───────────────────────────
 *   joined when?   at LINK time, copied into    at RUN time, loaded from
 *                  the exe                      a separate file
 *   exe size       bigger                       smaller
 *   update         rebuild the exe              replace only the dll
 *   deploy         one file                     exe + dll both needed
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.1 : declarations first, definitions later                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// ── the "header" part (declarations = promises) ──
int add(int a, int b);
extern int callCount;
class Counter {
public:
    void inc();
    int  get() const;
private:
    int value = 0;
};

// ── the "main.cpp" part ──
int main() {
    cout << "add(2, 3) = " << add(2, 3) << endl;    // add(2, 3) = 5
    cout << "add(4, 5) = " << add(4, 5) << endl;    // add(4, 5) = 9
    cout << "calls = " << callCount << endl;        // calls = 2

    Counter c;
    c.inc(); c.inc();
    cout << "counter = " << c.get() << endl;        // counter = 2
    return 0;
}

// ── the "math_utils.cpp" part (definitions = the real things) ──
int callCount = 0;
int add(int a, int b) { ++callCount; return a + b; }
void Counter::inc()       { ++value; }
int  Counter::get() const { return value; }

// ✔ In a real project: split into the 3 files shown in section 2 and
//   build with  g++ main.cpp math_utils.cpp -o app


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.2 : forward declaration of a class                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Engine;                         // forward declaration: "it exists"

class Car {
    Engine* engine;                   // a pointer only needs the NAME,
public:                               // not the full class
    explicit Car(Engine* e) : engine(e) {}
    void start();
};

class Engine {                        // the full definition comes later
public:
    string type = "V8";
};

void Car::start() {                   // here Engine is fully known
    cout << "Car start: " << engine->type << " engine" << endl;
}

int main() {
    Engine e;
    Car c(&e);
    c.start();                        // Car start: V8 engine
    return 0;
}
// ✔ Forward declarations mean fewer #includes → faster builds, and
//   they break circular dependencies (A needs B, B needs A)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.3 : linkage -> internal vs external                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int        externalVar = 1;    // external: other .cpp files can use it
static int internalVar = 2;    // internal: this file only
const  int constVar    = 3;    // const global: internal by default
inline int inlineVar   = 4;    // C++17: safe to define in a header

namespace {
    int anonVar = 5;           // internal (the modern way)
}

int main() {
    cout << externalVar << " " << internalVar << " " << constVar
         << " " << inlineVar << " " << anonVar << endl;    // 1 2 3 4 5
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.4 : effect of an optimization flag (-O0 vs -O2)               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <chrono>
#include <iostream>
using namespace std;

int main() {

    auto start = chrono::steady_clock::now();

    volatile long long sum = 0;           // volatile: can't be optimized away
    for (long long i = 0; i < 100'000'000; ++i) sum = sum + i;

    auto ms = chrono::duration_cast<chrono::milliseconds>(
                  chrono::steady_clock::now() - start).count();

    cout << "sum  = " << sum << endl;     // sum  = 4999999950000000
    cout << "time = " << ms << " ms" << endl;
    // time = 250 ms    with g++ -O0
    // time = 60 ms     with g++ -O2   (try both on your machine)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.5 : what #include really does + include guards                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// Imagine this block is the file "point.h" and it got included TWICE
// (main.cpp includes point.h AND shape.h, and shape.h also includes it).
// Without a guard, struct Point would be defined twice → compile error.

#ifndef POINT_H               // first paste: POINT_H not defined yet
#define POINT_H               // → define it and keep the content
struct Point { int x, y; };
#endif

#ifndef POINT_H               // second paste: POINT_H already defined
#define POINT_H               // → everything until #endif is SKIPPED
struct Point { int x, y; };   //   (so no "redefinition" error)
#endif

int main() {
    Point p{3, 4};
    cout << p.x << ", " << p.y << endl;     // 3, 4
    return 0;
}
// ✔ #pragma once at the top of a header does the same job in one line
//   (supported by all major compilers)
