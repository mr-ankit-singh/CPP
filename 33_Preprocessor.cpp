/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    PREPROCESSOR DIRECTIVES  &  MACROS                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is the preprocessor?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: the preprocessor is a TEXT tool that runs BEFORE the
 *    real compiler. It reads lines that start with # and changes the
 *    text of your file: pastes files, replaces words, deletes parts.
 *  ✔ Simple shabdon me: yeh ek "find & replace + copy-paste" machine
 *    hai. Isse C++ ka koi gyaan nahi — na types, na scope, na functions.
 *    Sirf TEXT dekhta hai aur badalta hai.
 *
 *   your.cpp                      PREPROCESSOR                 COMPILER
 *   ┌──────────────────────┐                     ┌──────────────────────┐
 *   │ #include <iostream>  │                     │ ...1000s of lines    │
 *   │ #define PI 3.14      │  ─── text only ───► │    of iostream...    │
 *   │ double a = PI * r;   │                     │ double a = 3.14 * r; │
 *   └──────────────────────┘                     └──────────────────────┘
 *                                                  (no # lines left)
 *
 *  ✔ See the result yourself:   g++ -E file.cpp
 *
 *   DIRECTIVE         EASY MEANING
 *   ────────────────  ─────────────────────────────────────────────────
 *   #include          paste another file's text here
 *   #define           make a macro (a name that is replaced by text)
 *   #undef            forget a macro
 *   #if / #elif       keep or remove code based on a condition
 *   #else / #endif
 *   #ifdef / #ifndef  "is this macro defined?" / "is it NOT defined?"
 *   #error            stop compiling with a message
 *   #pragma           a special instruction for the compiler
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  #include  —  copy-paste a file                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: #include replaces itself with the full text of the
 *    named file.
 *
 *  Syntax:
 *        #include <iostream>     // <...> → search library folders
 *        #include "myfile.h"     // "..." → search MY folder first
 *
 *  ✔ Rule: standard / library headers → < >, your own headers → " "
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  MACROS  —  #define                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a macro is a NAME that the preprocessor replaces with
 *    some TEXT everywhere it appears, before compiling.
 *
 *  Syntax:
 *        #define NAME  replacement             // object-like macro
 *        #define NAME(x)  replacement-using-x  // function-like macro
 *
 *        #define PI 3.14159
 *        #define SQUARE(x) ((x) * (x))
 *
 *  ⚠ It is ONLY text replacement — brackets bhool gaye to galat answer:
 *
 *        #define BAD(x)  x * x
 *
 *        BAD(2 + 3)
 *          ↓ text replace (x = "2 + 3")
 *        2 + 3 * 2 + 3            ← * pehle chalega
 *          = 2 + 6 + 3 = 11       ✘ (we wanted 25)
 *
 *        #define GOOD(x) ((x) * (x))
 *        GOOD(2 + 3)  →  ((2 + 3) * (2 + 3))  = 25  ✔
 *
 *  ⚠ More problems with macros:
 *        - SQUARE(i++) → ((i++) * (i++)) → i badhta hai DO baar (UB)
 *        - no type checking, no scope (a macro is visible everywhere)
 *        - error messages and the debugger show the replaced text
 *
 *  ✔ Modern C++ replacements (prefer these):
 *        #define PI 3.14        →  constexpr double PI = 3.14;
 *        #define SQ(x) ...      →  constexpr function / template
 *        #define MAX_SIZE 100   →  constexpr int MAX_SIZE = 100;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  #  and  ##  —  two special macro operators                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATOR   EASY MEANING                    EXAMPLE
 *   ─────────  ──────────────────────────────  ───────────────────────────
 *   #x         turn the argument into a        STR(hello)   → "hello"
 *              "string" (stringize)
 *   a##b       glue two words into one         JOIN(var, 1) → var1
 *              (token pasting)
 *
 *  Syntax:
 *        #define STR(x)     #x
 *        #define JOIN(a, b) a##b
 *
 *  ✔ Real use: SHOW(a + b) prints both the TEXT "a + b" and its value
 *    → handy debug printing (PROGRAM 33.3)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  CONDITIONAL COMPILATION  —  keep or remove code                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: #if / #ifdef decide, BEFORE compiling, which lines of
 *    code are kept. Removed lines are never compiled at all.
 *  ✔ Easy: preprocessor ek KAINCHI ✂ hai → jo lines nahi chahiye, unhe
 *    compiler tak pahunchne se PEHLE hi kaat deta hai.
 *
 *   your.cpp                      compiler ko milta hai
 *   ─────────────────────────     ─────────────────────────────────────
 *   #define PANEER                PANEER defined hai:
 *   #ifdef PANEER                     cout << "Paneer";
 *       cout << "Paneer";
 *   #else                         #define hata do:
 *       cout << "Aloo";               cout << "Aloo";
 *   #endif                        (doosri line file se hi GAYAB ✂)
 *
 *   LIKHTE HO     MATLAB
 *   ────────────  ──────────────────────────────────────────────────────
 *   #ifdef X      X bana hua hai?
 *   #ifndef X     X NAHI bana hai?  (n = not)
 *   #if cond      condition true hai?  (#if 0,  #if VERSION >= 2)
 *   #elif         warna agar ... (else if)
 *   #else         warna
 *   #endif        khatam ✋ → har #if ke saath ZAROORI
 *
 *   #if  vs  normal if:
 *   ─────────────────────────────────────────────────────────────────────
 *   if (x > 5)     → program CHALTE waqt check, dono parts compile hote
 *   #if VER > 5    → program BANNE se PEHLE check, jhootha part kat jaata
 *   ⚠ #if mein VARIABLE nahi chalta (tab tak program bana hi nahi)
 *
 *  Syntax:
 *        #ifdef DEBUG                  // is DEBUG defined?
 *            std::cout << "debug info";
 *        #endif
 *
 *        #if defined(_WIN32)           // Windows?
 *            ...windows code...
 *        #elif defined(__linux__)      // Linux?
 *            ...linux code...
 *        #else
 *            ...anything else...
 *        #endif
 *
 *        #if 0
 *            ...this whole block is switched off...
 *        #endif
 *
 *  ✔ Define a macro from the command line:   g++ -DDEBUG file.cpp
 *  ✔ Ek hi code se debug build aur release build — bas flag badlo
 *  ✔ Yaad rakho: #if / #ifdef = compile se PEHLE decide karna ki kaunsi
 *    lines rakhni hain aur kaunsi kaatni hain (try: PROGRAM 33.4)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  INCLUDE GUARDS  —  stop pasting a header twice                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Problem: a.h aur b.h dono "point.h" include karte hain, aur main.cpp
 *    a.h + b.h dono include karta hai → point.h ka text DO baar paste →
 *    "redefinition of struct Point" error.
 *
 *  Syntax (two ways, same job):
 *        // point.h                     // point.h
 *        #ifndef POINT_H                #pragma once
 *        #define POINT_H                struct Point { int x, y; };
 *        struct Point { int x, y; };
 *        #endif
 *
 *  ✔ First paste: POINT_H not defined → define it, keep the code
 *    Second paste: POINT_H already defined → skip everything
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  PREDEFINED MACROS  —  the compiler gives them for free              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MACRO          MEANING
 *   ─────────────  ─────────────────────────────────────────────────
 *   __FILE__       name of the current file
 *   __LINE__       current line number
 *   __DATE__       date of compiling
 *   __TIME__       time of compiling
 *   __func__       current function's name (a C++ variable, not a
 *                  macro, but used the same way)
 *   __cplusplus    C++ version number (201703 = C++17, 202002 = C++20)
 *   _WIN32         defined on Windows
 *   __linux__      defined on Linux
 *   NDEBUG         if defined → assert() is switched off
 *
 *  ✔ C++20: std::source_location → a type-safe way to get file, line
 *    and function name (PROGRAM 33.6)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  CHECKS:  assert  vs  static_assert  vs  #error                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TOOL            WHEN CHECKED        IF FALSE
 *   ──────────────  ──────────────────  ───────────────────────────────
 *   #error          preprocessing       compiling stops with a message
 *   static_assert   compiling           compile error with a message
 *   assert(cond)    RUN time            program prints and ABORTS
 *                   (only without
 *                    NDEBUG)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  WHEN TO USE MACROS TODAY?                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   STILL USEFUL ✔                     REPLACE ✘ → USE INSTEAD
 *   ─────────────────────────────────  ─────────────────────────────────
 *   include guards                     constants → constexpr
 *   platform / debug #if               "functions" → inline / template
 *   __FILE__ / __LINE__ logging        type aliases → using
 *   stringize (#x) for debug prints    #define-d enums → enum class
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.1 : #define constant vs constexpr                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define PI_MACRO 3.14159               // plain text, no type
constexpr double PI_CONST = 3.14159;   // real typed constant ✔

#define APP_NAME "LearnCpp"

int main() {
    double r = 2;
    cout << "macro area    : " << PI_MACRO * r * r << endl;   // 12.5664
    cout << "constexpr area: " << PI_CONST * r * r << endl;   // 12.5664
    cout << "app           : " << APP_NAME << endl;           // LearnCpp

#undef APP_NAME                        // from here APP_NAME is unknown
    // cout << APP_NAME;               ✘ error: 'APP_NAME' not declared
    return 0;
}
// ✔ Answer same hai, par constexpr ka TYPE hai, scope hai, aur debugger
//   me naam dikhta hai → constexpr hi use karo


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.2 : function-like macros -> the brackets trap                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define BAD_SQ(x)   x * x
#define GOOD_SQ(x)  ((x) * (x))
#define MAX(a, b)   ((a) > (b) ? (a) : (b))

template <typename T>
constexpr T square(T x) { return x * x; }      // the modern way ✔

int main() {
    cout << "BAD_SQ(2 + 3)  = " << BAD_SQ(2 + 3) << endl;    // 11  ✘
    cout << "GOOD_SQ(2 + 3) = " << GOOD_SQ(2 + 3) << endl;   // 25
    cout << "square(2 + 3)  = " << square(2 + 3) << endl;    // 25
    cout << "MAX(4, 9)      = " << MAX(4, 9) << endl;        // 9

    int i = 5;
    int m = MAX(i++, 3);     // → ((i++) > (3) ? (i++) : (3))
    cout << "m = " << m << ", i = " << i << endl;            // m = 6, i = 7
    // ⚠ i++ ran TWICE! a real function would add 1 only once
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.3 : # (stringize) and ## (token paste)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define STR(x)        #x
#define SHOW(expr)    cout << #expr << " = " << (expr) << endl
#define MAKE_VAR(n)   int var##n = n * 10

int main() {

    cout << STR(Hello World) << endl;     // Hello World

    int a = 5, b = 3;
    SHOW(a + b);                          // a + b = 8
    SHOW(a * b - 1);                      // a * b - 1 = 14

    MAKE_VAR(1);                          // becomes: int var1 = 1 * 10
    MAKE_VAR(2);                          // becomes: int var2 = 2 * 10
    cout << "var1 = " << var1 << ", var2 = " << var2 << endl;
    // var1 = 10, var2 = 20
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.4 : conditional compilation -> a DEBUG switch                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

#define DEBUG                  // delete this line → debug lines vanish
                               // (or build with: g++ -DDEBUG file.cpp)
#ifdef DEBUG
    #define LOG(msg) cout << "[DEBUG] " << msg << endl
#else
    #define LOG(msg)           // replaced by NOTHING
#endif

int main() {

    LOG("program started");
    int sum = 0;
    for (int i = 1; i <= 3; ++i) {
        sum += i;
        LOG("i = " << i << ", sum = " << sum);
    }
    cout << "Result = " << sum << endl;

#if 0
    cout << "this is never compiled (#if 0 = a big comment)";
#endif
    return 0;
}
// Output:
//   [DEBUG] program started
//   [DEBUG] i = 1, sum = 1
//   [DEBUG] i = 2, sum = 3
//   [DEBUG] i = 3, sum = 6
//   Result = 6


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.5 : platform + C++ version detection                          │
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
    cout << "Standard : C++20 or newer" << endl;
#else
    cout << "Standard : older than C++20" << endl;
#endif
    return 0;
}
// Output (on Windows with -std=c++20):
//   OS       : Windows
//   clear cmd: cls
//   Standard : C++20 or newer
// ✔ Compiler ko sirf USI OS wala code dikhta hai — baaki lines gayab


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.6 : predefined macros + source_location (C++20)               │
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
    cout << "__LINE__ : " << __LINE__ << endl;    // the line number here
    cout << "__func__ : " << __func__ << endl;    // main
    cout << "__DATE__ : " << __DATE__ << endl;    // e.g. Dec  3 2026
    cout << "__TIME__ : " << __TIME__ << endl;    // e.g. 10:42:07

    logHere("hello from main");
    // [int main() : line NN] hello from main   (NN = line of this call)
    return 0;
}
// ✔ source_location::current() as a DEFAULT argument records where
//   the function was CALLED from, not where it was written


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.7 : assert, static_assert, #error                             │
// └───────────────────────────────────────────────────────────────────────────┘

// #define NDEBUG          // uncomment → every assert() is switched off
#include <cassert>
#include <iostream>
using namespace std;

static_assert(sizeof(int) >= 4, "need int of at least 4 bytes");  // compile

#if __cplusplus < 201703L
    #error "This program needs C++17 or newer"    // preprocess time
#endif

int divide(int a, int b) {
    assert(b != 0 && "b must not be zero");       // run time check
    return a / b;
}

int main() {
    cout << "10 / 2 = " << divide(10, 2) << endl;       // 10 / 2 = 5
    // divide(1, 0);   → "Assertion failed: b != 0 ..." and abort
    cout << "assert works only in debug builds" << endl;
    return 0;
}
// ✔ Release build me -DNDEBUG do → assert ka koi run-time cost nahi


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 33.8 : variadic macro + the do-while(0) trick                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstdio>
#include <iostream>
using namespace std;

// ... and __VA_ARGS__ = "all the remaining arguments"
#define PRINTF_LOG(fmt, ...) printf("[LOG] " fmt "\n", __VA_ARGS__)

// A macro with several statements → wrap it in do { } while (0)
// so it behaves like ONE statement (safe inside if / else)
#define SWAP(a, b) do { auto t = (a); (a) = (b); (b) = t; } while (0)

int main() {

    PRINTF_LOG("x = %d, y = %d", 10, 20);       // [LOG] x = 10, y = 20
    fflush(stdout);                             // printf + cout mixing

    int x = 1, y = 2;
    if (x < y) SWAP(x, y);                      // works fine
    else       cout << "no swap" << endl;
    cout << "x = " << x << ", y = " << y << endl;   // x = 2, y = 1
    return 0;
}
/*  Why do-while(0)?  Agar SWAP sirf { ... } hota:
 *
 *        if (x < y) { auto t = x; x = y; y = t; };   ← this ; ends the if
 *        else ...                                    ✘ "else without if"
 *
 *  do { ... } while (0) NEEDS the ; after it → the if / else stays valid
 */
