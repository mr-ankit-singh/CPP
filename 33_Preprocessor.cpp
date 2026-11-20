/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    PREPROCESSOR DIRECTIVES  &  MACROS                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Preprocessor kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ COMPILE hone se PEHLE chalne wala text-replacement tool
 *  ✔ #  se shuru hone wali lines → directives
 *  ✔ Ye C++ samajhta nahi, sirf TEXT copy / replace karta hai
 *  ✔ Output dekhna ho:  g++ -E file.cpp
 *
 *   DIRECTIVE        KAAM
 *   ───────────────  ─────────────────────────────────────────
 *   #include         dusri file ka content yahan paste
 *   #define          macro (naam → text replace)
 *   #undef           macro hatao
 *   #if / #elif      condition par code rakho / hatao
 *   #else / #endif
 *   #ifdef / #ifndef macro defined hai / nahi?
 *   #error           compile ROK do message ke saath
 *   #pragma          compiler-specific instruction
 *   #line            line number badlo (rare)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  #include                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        #include <iostream>     → system / library folders mein
 *        #include "myfile.h"     → pehle current folder mein
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  OBJECT-LIKE  &  FUNCTION-LIKE MACROS                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        #define PI 3.14159
 *        #define SQUARE(x) ((x) * (x))
 *
 *  ⚠ Brackets bhool gaye toh galat answer:
 *        #define BAD(x) x * x
 *        BAD(2 + 3)  →  2 + 3 * 2 + 3  =  11   (25 nahi!)
 *  ⚠ Side effects: SQUARE(i++) → i do baar badhega (UB)
 *  ⚠ Koi type check nahi, debugger mein naam nahi dikhta
 *
 *  ✔ Modern replacement:
 *        #define PI 3.14       →  constexpr double PI = 3.14;
 *        #define SQ(x) ...     →  constexpr / inline function
 *                                 ya template
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SPECIAL OPERATORS  #  aur  ##                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        #define STR(x)   #x          // x ko "string" bana do
 *        #define JOIN(a,b) a##b       // do tokens jod do
 *
 *        STR(hello)      →  "hello"
 *        JOIN(var, 1)    →  var1
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  CONDITIONAL COMPILATION                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        #ifdef DEBUG
 *            std::cout << "debug info";
 *        #endif
 *
 *        #if defined(_WIN32)
 *            // Windows code
 *        #elif defined(__linux__)
 *            // Linux code
 *        #endif
 *
 *  ✔ Command line se macro do:  g++ -DDEBUG file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  INCLUDE GUARDS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Header do baar include → "redefinition" error. Bachav:
 *
 *        // math.h                      // math.h (short)
 *        #ifndef MATH_H                 #pragma once
 *        #define MATH_H                 ... code ...
 *        ... code ...
 *        #endif
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  PREDEFINED MACROS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MACRO          MATLAB
 *   ─────────────  ─────────────────────────────────────────────
 *   __FILE__       current file ka naam
 *   __LINE__       current line number
 *   __DATE__       compile date
 *   __TIME__       compile time
 *   __func__       current function ka naam (ye C++ hai, macro
 *                  nahi, par same tarah use)
 *   __cplusplus    C++ version (201703, 202002 ...)
 *   _WIN32         Windows par defined
 *   __linux__      Linux par defined
 *   NDEBUG         defined ho toh assert() band
 *
 *  ✔ C++20:  std::source_location  → __FILE__/__LINE__ ka
 *    type-safe version
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.1 : #define constants vs constexpr                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define PI_MACRO 3.14159             // text replace, no type
constexpr double PI_CONST = 3.14159; // type-safe ✔

#define APP_NAME "LearnCpp"

int main() {
    double r = 2;
    cout << "macro area    : " << PI_MACRO * r * r << endl;
    cout << "constexpr area: " << PI_CONST * r * r << endl;
    cout << "app           : " << APP_NAME << endl;

#undef APP_NAME                       // ab APP_NAME exist nahi
    return 0;
}

/*
 *  Output:
 *        macro area    : 12.5664
 *        constexpr area: 12.5664
 *        app           : LearnCpp
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.2 : Function-like macros → brackets ka khel                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define BAD_SQ(x)   x * x
#define GOOD_SQ(x)  ((x) * (x))
#define MAX(a, b)   ((a) > (b) ? (a) : (b))

// ✔ Modern: template + constexpr
template <typename T>
constexpr T square(T x) { return x * x; }

int main() {
    cout << "BAD_SQ(2 + 3)  = " << BAD_SQ(2 + 3)  << "   ✘ (2+3*2+3)\n";
    cout << "GOOD_SQ(2 + 3) = " << GOOD_SQ(2 + 3) << endl;
    cout << "square(2 + 3)  = " << square(2 + 3)  << endl;
    cout << "MAX(4, 9)      = " << MAX(4, 9)      << endl;

    // ⚠ Side effect: MAX(i++, j) mein i do baar badh sakta hai
    return 0;
}

/*
 *  Output:
 *        BAD_SQ(2 + 3)  = 11   ✘ (2+3*2+3)
 *        GOOD_SQ(2 + 3) = 25
 *        square(2 + 3)  = 25
 *        MAX(4, 9)      = 9
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.3 : # (stringize) aur ## (token paste)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define STR(x)        #x
#define SHOW(expr)    cout << #expr << " = " << (expr) << endl
#define MAKE_VAR(n)   int var##n = n * 10

int main() {

    cout << STR(Hello World) << endl;

    int a = 5, b = 3;
    SHOW(a + b);                      // expression ka text bhi print
    SHOW(a * b - 1);

    MAKE_VAR(1);                      // int var1 = 10
    MAKE_VAR(2);                      // int var2 = 20
    cout << "var1 = " << var1 << ", var2 = " << var2 << endl;

    return 0;
}

/*
 *  Output:
 *        Hello World
 *        a + b = 8
 *        a * b - 1 = 14
 *        var1 = 10, var2 = 20
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.4 : Conditional compilation (DEBUG mode)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define DEBUG                        // hata do → debug lines gayab
                                     // ya:  g++ -DDEBUG file.cpp
#ifdef DEBUG
    #define LOG(msg) cout << "[DEBUG] " << msg << endl
#else
    #define LOG(msg)                 // kuch nahi
#endif

int main() {

    LOG("program shuru");
    int sum = 0;
    for (int i = 1; i <= 3; ++i) {
        sum += i;
        LOG("i = " << i << ", sum = " << sum);
    }
    cout << "Result = " << sum << endl;

#if 0
    cout << "ye code compile hi nahi hoga (#if 0 = bada comment)";
#endif

    return 0;
}

/*
 *  Output:
 *        [DEBUG] program shuru
 *        [DEBUG] i = 1, sum = 1
 *        [DEBUG] i = 2, sum = 3
 *        [DEBUG] i = 3, sum = 6
 *        Result = 6
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.5 : Platform detection                                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

#if defined(_WIN32)
    cout << "OS       : Windows" << endl;
    const char* clearCmd = "cls";
#elif defined(__APPLE__)
    cout << "OS       : macOS" << endl;
    const char* clearCmd = "clear";
#elif defined(__linux__)
    cout << "OS       : Linux" << endl;
    const char* clearCmd = "clear";
#else
    cout << "OS       : Unknown" << endl;
    const char* clearCmd = "";
#endif

    cout << "clear cmd: " << clearCmd << endl;

#if __cplusplus >= 202002L
    cout << "Standard : C++20 ya naya" << endl;
#else
    cout << "Standard : C++20 se purana" << endl;
#endif

    return 0;
}

/*
 *  Output (Windows):
 *        OS       : Windows
 *        clear cmd: cls
 *        Standard : C++20 ya naya
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.6 : Predefined macros + source_location (C++20)               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <source_location>
using namespace std;

void logHere(const char* msg,
             source_location loc = source_location::current()) {
    cout << "[" << loc.function_name() << " : line " << loc.line()
         << "] " << msg << endl;
}

int main() {

    cout << "__LINE__   : " << __LINE__ << endl;
    cout << "__func__   : " << __func__ << endl;
    cout << "__DATE__   : " << __DATE__ << endl;
    cout << "__TIME__   : " << __TIME__ << endl;

    logHere("source_location se log");
    return 0;
}

/*
 *  Output:
 *        __LINE__   : 15
 *        __func__   : main
 *        __DATE__   : Nov 13 2026
 *        __TIME__   : 23:30:12
 *        [int main() : line 22] source_location se log
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.7 : assert, static_assert, #error                             │
// └───────────────────────────────────────────────────────────────────────────┘

// #define NDEBUG          // ← uncomment karo → assert band
#include <iostream>
#include <cassert>
using namespace std;

// Compile time check → galat ho toh compile hi nahi hoga
static_assert(sizeof(int) >= 4, "int kam se kam 4 byte chahiye");

#if __cplusplus < 201703L
    #error "Is program ke liye C++17 chahiye"
#endif

int divide(int a, int b) {
    assert(b != 0 && "b zero nahi hona chahiye");   // runtime check
    return a / b;
}

int main() {
    cout << "10 / 2 = " << divide(10, 2) << endl;
    // divide(1, 0);   → Assertion failed ... program abort
    cout << "✔ assert sirf DEBUG mein; release mein -DNDEBUG\n";
    return 0;
}

/*
 *  Output:
 *        10 / 2 = 5
 *        ✔ assert sirf DEBUG mein; release mein -DNDEBUG
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.8 : Variadic macro + do-while(0) trick                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstdio>
using namespace std;

// __VA_ARGS__ → baaki saare arguments
#define PRINTF_LOG(fmt, ...) printf("[LOG] " fmt "\n", __VA_ARGS__)

// Multi-statement macro → do { } while(0) mein lapeto,
// taaki if-else ke andar bhi sahi chale
#define SWAP(a, b) do { auto t = (a); (a) = (b); (b) = t; } while (0)

int main() {

    PRINTF_LOG("x = %d, y = %d", 10, 20);

    int x = 1, y = 2;
    if (x < y) SWAP(x, y);            // bina do-while ke yahan bug
    else       cout << "no swap\n";
    cout << "x = " << x << ", y = " << y << endl;

    return 0;
}

/*
 *  Output:
 *        [LOG] x = 10, y = 20
 *        x = 2, y = 1
 */
