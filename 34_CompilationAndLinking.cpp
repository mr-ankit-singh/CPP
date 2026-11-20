/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                COMPILATION PROCESS  &  MULTI-FILE PROGRAMS                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  .cpp file se .exe kaise banta hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   main.cpp ──► [1 PREPROCESS] ──► main.i   (#include paste,
 *                                              macros replace)
 *            ──► [2 COMPILE]    ──► main.s   (assembly code)
 *            ──► [3 ASSEMBLE]   ──► main.o   (machine code,
 *                                              object file)
 *   math.o  ─┐
 *   main.o  ─┼─► [4 LINK]       ──► app.exe  (sab .o + libraries
 *   libs    ─┘                                 jod diye)
 *
 *   STEP         COMMAND                 GALTI KA TYPE
 *   ───────────  ──────────────────────  ───────────────────────
 *   Preprocess   g++ -E main.cpp         file not found
 *   Compile      g++ -S main.cpp         syntax / type error
 *   Assemble     g++ -c main.cpp         (rare)
 *   Link         g++ main.o math.o       "undefined reference"
 *   Sab ek saath g++ main.cpp math.cpp -o app
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARATION vs DEFINITION                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   DECLARATION (batana)         DEFINITION (banana)
 *   ───────────────────────────  ───────────────────────────────
 *   int add(int, int);           int add(int a, int b) {...}
 *   extern int count;            int count = 0;
 *   class Car;   (forward)       class Car { ... };
 *
 *  ✔ Declaration kai baar ho sakti hai
 *  ✔ Definition sirf EK baar → ONE DEFINITION RULE (ODR)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  HEADER (.h)  vs  SOURCE (.cpp)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   project/
 *   ├── math_utils.h      ← DECLARATIONS (kya available hai)
 *   ├── math_utils.cpp    ← DEFINITIONS  (kaise kaam karta hai)
 *   └── main.cpp          ← #include "math_utils.h" karke use
 *
 *  ── math_utils.h ──────────────────────────────────────
 *        #pragma once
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
 *            Counter c; c.inc();
 *            std::cout << c.get() << "\n";
 *        }
 *
 *  Build:
 *        g++ -std=c++20 main.cpp math_utils.cpp -o app
 *
 *  ✔ Header mein kya rakho: declarations, class definitions,
 *    templates, inline / constexpr functions, constants
 *  ⚠ Header mein mat rakho: normal function definitions,
 *    non-inline global variables, "using namespace std;"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  LINKAGE                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   LINKAGE     MATLAB                    KAISE
 *   ──────────  ────────────────────────  ────────────────────────
 *   External    saari files dekh sakti    normal global / function
 *   Internal    sirf ye file              static / anonymous ns
 *   None        sirf ye block             local variables
 *
 *  ✔ const global → by default INTERNAL linkage (C++)
 *  ✔ inline function / variable (C++17) → header mein define
 *    karne par bhi ODR violate nahi hota
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  COMMON LINKER ERRORS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ERROR                          WAJAH
 *   ─────────────────────────────  ──────────────────────────────
 *   undefined reference to 'f'     declare kiya, define nahi /
 *                                  .cpp file compile mein nahi di
 *   multiple definition of 'x'     header mein definition, 2 jagah
 *                                  include hua
 *   undefined reference WinMain    main() hi nahi hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  USEFUL g++ FLAGS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FLAG                   KAAM
 *   ─────────────────────  ─────────────────────────────────────
 *   -std=c++20             C++ version
 *   -Wall -Wextra          zyada warnings (hamesha lagao!)
 *   -Werror                warning = error
 *   -O0 / -O2 / -O3        optimization level
 *   -g                     debug info (gdb ke liye)
 *   -fsanitize=address     memory bugs pakdo
 *   -fsanitize=undefined   UB pakdo
 *   -I folder              header kahan dhundhein
 *   -L folder -lname       library link karo
 *   -DNAME=value           macro define
 *   -c                     sirf .o banao (link nahi)
 *
 *  ✔ Bade projects → CMake (53 file) / Makefile
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  STATIC vs DYNAMIC LIBRARY                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT       STATIC (.a / .lib)     DYNAMIC (.so / .dll)
 *   ──────────  ─────────────────────  ─────────────────────────
 *   Kab judti   link time par exe mein runtime par load
 *   exe size    bada                   chhota
 *   Update      exe dobara banao       sirf dll badlo
 *   Deploy      ek file                exe + dll dono chahiye
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.1 : Declaration pehle, definition baad mein                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// ── "header" part (declarations) ──
int add(int a, int b);
extern int callCount;
class Counter {
public:
    void inc();
    int  get() const;
private:
    int value = 0;
};

// ── "main.cpp" part ──
int main() {
    cout << "add(2, 3) = " << add(2, 3) << endl;
    cout << "add(4, 5) = " << add(4, 5) << endl;
    cout << "calls     = " << callCount << endl;

    Counter c;
    c.inc(); c.inc();
    cout << "counter   = " << c.get() << endl;
    return 0;
}

// ── "math_utils.cpp" part (definitions) ──
int callCount = 0;
int add(int a, int b) { ++callCount; return a + b; }
void Counter::inc()       { ++value; }
int  Counter::get() const { return value; }

/*
 *  Output:
 *        add(2, 3) = 5
 *        add(4, 5) = 9
 *        calls     = 2
 *        counter   = 2
 *
 *  ✔ Real project mein upar ka header comment dekh kar teen
 *    alag files banao aur  g++ main.cpp math_utils.cpp  chalao
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.2 : Forward declaration (class)                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Engine;                         // forward declaration

class Car {
    Engine* engine;                   // pointer → poora class nahi
public:                               // chahiye, sirf naam kaafi
    explicit Car(Engine* e) : engine(e) {}
    void start();
};

class Engine {
public:
    string type = "V8";
};

void Car::start() {                   // yahan Engine poora pata hai
    cout << "Car start: " << engine->type << " engine" << endl;
}

int main() {
    Engine e;
    Car c(&e);
    c.start();
    return 0;
}

/*
 *  Output:
 *        Car start: V8 engine
 *
 *  ✔ Forward declaration se headers kam include hote hain →
 *    compile time tez + circular dependency se bachav
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.3 : Linkage → internal vs external                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int        externalVar = 1;    // external → dusri files bhi dekh sakti
static int internalVar = 2;    // internal → sirf ye file
const  int constVar    = 3;    // const global → internal (C++ rule)
inline int inlineVar   = 4;    // C++17 → header mein safe

namespace {
    int anonVar = 5;           // internal (modern)
}

int main() {
    cout << externalVar << " " << internalVar << " " << constVar
         << " " << inlineVar << " " << anonVar << endl;
    return 0;
}

/*
 *  Output:
 *        1 2 3 4 5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 34.4 : Optimization flag ka asar (-O0 vs -O2)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <chrono>
using namespace std;

int main() {

    auto start = chrono::steady_clock::now();

    volatile long long sum = 0;           // volatile → optimize na ho
    for (long long i = 0; i < 100'000'000; ++i) sum = sum + i;

    auto ms = chrono::duration_cast<chrono::milliseconds>(
                  chrono::steady_clock::now() - start).count();

    cout << "sum  = " << sum << endl;
    cout << "time = " << ms << " ms" << endl;
    return 0;
}

/*
 *  Output (machine ke hisaab se):
 *        sum  = 4999999950000000
 *        time = 250 ms         ← g++ -O0
 *        time = 60 ms          ← g++ -O2  (try karke dekho)
 */
