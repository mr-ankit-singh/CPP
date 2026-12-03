/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║    COMPILE-TIME PROGRAMMING  (const, constexpr, consteval, constinit)     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Two different "times" in C++
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        COMPILE TIME                         RUN TIME
 *        (g++ is building your program)       (the user runs the .exe)
 *        ─────────────────────────────►       ─────────────────────────►
 *        constexpr / consteval work           normal code runs here,
 *        happens HERE → the answer is         cin input, files, network
 *        baked into the .exe                  are known only HERE
 *
 *  What is compile-time programming?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: making the COMPILER do some calculations while it
 *    builds the program, so the result is already inside the .exe.
 *  ✔ Fayde:
 *        - zero run-time cost (answer pehle se ready)
 *        - galtiyan compile time par hi pakdi jaati hain (static_assert)
 *        - kuch jagah compile-time value ZAROORI hai: array size,
 *          template argument, case label
 *
 *   KEYWORD      SINCE   EASY MEANING
 *   ───────────  ──────  ──────────────────────────────────────────────
 *   const        C++98   "can't be changed" — value may come at RUN time
 *   constexpr    C++11   "CAN be computed at compile time" (if the inputs
 *                        are constants too); also usable at run time
 *   consteval    C++20   "MUST be computed at compile time" — never runs
 *                        at run time ("immediate function")
 *   constinit    C++20   a global / static variable that MUST be set up
 *                        at compile time, but can be changed later
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  const  vs  constexpr  —  the most asked difference                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ const = "read-only". The value can be decided at RUN time.
 *  ✔ constexpr = "known while COMPILING". The value must be computable
 *    by the compiler.
 *
 *  Syntax:
 *        int n = readNumberFromUser();   // known only at run time
 *        const     int a = n;            // ✔ read-only copy of a
 *                                        //   run-time value
 *        constexpr int b = n;            // ✘ error: compiler can't know n
 *        constexpr int c = 10 * 5;       // ✔ compiler computes 50
 *
 *  ✔ Where a COMPILE-TIME constant is required:
 *        std::array<int, c> arr;       template argument
 *        int raw[c];                   C array size
 *        case c:                       switch case label
 *        static_assert(c == 50);       compile-time check
 *
 *  ✔ Rule of thumb: constant chahiye aur value code me hi likhi hai →
 *    constexpr. Value bahar se aati hai (input, file) → const.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  constexpr FUNCTION  —  works at both times                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a constexpr function CAN be run by the compiler when
 *    its arguments are constants; with normal (run-time) arguments it
 *    simply runs like a normal function.
 *
 *  Syntax:
 *        constexpr int square(int x) { return x * x; }
 *
 *        constexpr int a = square(5);      // compiler computes 25
 *        int b = square(userInput);        // runs at run time — also OK
 *
 *  ✔ What's allowed inside grew with each version:
 *        C++11: only a single return statement
 *        C++14: loops, if, local variables
 *        C++20: virtual calls, try/catch, new/delete (freed inside),
 *               std::vector and std::string (used inside)
 *  ✔ Bonus: undefined behaviour (like overflow or divide by zero) inside
 *    a constant evaluation is a COMPILE ERROR → bugs caught early
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  consteval  (C++20)  —  compile time ONLY                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a consteval function must ALWAYS be evaluated at
 *    compile time. Calling it with a run-time value is an error.
 *
 *  Syntax:
 *        consteval int id(int x) { return x; }
 *        id(5);              // ✔
 *        id(userInput);      // ✘ compile error
 *
 *  ✔ Use when you need a GUARANTEE that nothing happens at run time
 *    (compile-time IDs, checked format strings like std::format)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  constinit  (C++20)  —  global set up at compile time                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: constinit makes sure a global / static variable gets
 *    its starting value at compile time. Unlike constexpr, it is NOT
 *    const — you can change it later.
 *
 *  Syntax:
 *        constinit int counter = compute(3);   // compute must be constexpr
 *
 *  ✔ Solves the "static initialization order fiasco" (one global used
 *    another global before that one was initialized)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  MORE USES OF constexpr                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ constexpr constructors → objects created at compile time
 *  ✔ if constexpr → compile-time branch (file 39)
 *  ✔ lambdas are constexpr automatically when possible (C++17)
 *  ✔ lookup tables built by the compiler (PROGRAM 45.3)
 *  ✔ std::is_constant_evaluated() / if consteval (C++23): "am I running
 *    at compile time right now?"
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.1 : const vs constexpr                                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <array>
#include <iostream>
using namespace std;

int readNumber() { return 7; }           // pretend this reads user input

int main() {

    int n = readNumber();                // known only at RUN time

    const int runtimeConst = n;          // ✔ read-only, run-time value
    // constexpr int bad = n;            ✘ error: not known while compiling
    constexpr int SIZE = 4 * 2;          // ✔ the compiler computes 8

    array<int, SIZE> arr{};              // template argument: needs constexpr
    // array<int, runtimeConst> x;       ✘ error
    static_assert(SIZE == 8, "SIZE must be 8");     // checked at compile time

    cout << runtimeConst << " " << arr.size() << endl;  // 7 8
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.2 : a constexpr function runs at BOTH times                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

constexpr long long factorial(int n) {
    long long r = 1;                         // C++14: loops are allowed
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

constexpr bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0) return false;
    return true;
}

int main() {

    constexpr long long f10 = factorial(10);      // compiler computes it
    static_assert(f10 == 3628800);
    static_assert(isPrime(97) && !isPrime(91));   // a test at compile time

    int x = 5;
    long long fx = factorial(x);                  // same function, run time

    cout << f10 << " (compile time)" << endl;     // 3628800 (compile time)
    cout << fx << " (run time)" << endl;          // 120 (run time)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.3 : a lookup table built by the compiler                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <array>
#include <cstddef>
#include <iostream>
using namespace std;

constexpr auto makeFibTable() {
    array<long long, 50> t{};
    t[0] = 0; t[1] = 1;
    for (size_t i = 2; i < t.size(); ++i) t[i] = t[i - 1] + t[i - 2];
    return t;
}

constexpr auto FIB = makeFibTable();     // computed while compiling

constexpr auto SQUARES = [] {            // a constexpr lambda, called now
    array<int, 10> s{};
    for (int i = 0; i < 10; ++i) s[i] = i * i;
    return s;
}();

int main() {
    static_assert(FIB[10] == 55);
    cout << FIB[49] << endl;             // 7778742049   (just a lookup)
    cout << SQUARES[9] << endl;          // 81
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.4 : constexpr class -> objects created at compile time        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

class Point {
    double x_, y_;
public:
    constexpr Point(double x, double y) : x_(x), y_(y) {}
    constexpr double x() const { return x_; }
    constexpr double y() const { return y_; }
    constexpr Point operator+(const Point& o) const {
        return {x_ + o.x_, y_ + o.y_};
    }
};

constexpr Point ORIGIN{0, 0};
constexpr Point SHIFT = ORIGIN + Point{3, 4};    // done by the compiler

int main() {
    static_assert(SHIFT.x() == 3 && SHIFT.y() == 4);
    cout << "(" << SHIFT.x() << ", " << SHIFT.y() << ")" << endl;   // (3, 4)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.5 : consteval + constinit (C++20)                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

consteval int compileTimeOnly(int x) { return x * 100; }   // never at run time
constexpr int both(int x) { return x + 1; }                // either time

constinit int counter = compileTimeOnly(3);   // set up at compile time,
                                              // but NOT const
int main() {

    constexpr int a = compileTimeOnly(5);     // ✔
    cout << "a = " << a << endl;              // a = 500

    int user = 7;
    cout << "both = " << both(user) << endl;  // both = 8   (run time OK)
    // compileTimeOnly(user);                 ✘ error: not a constant

    counter += 1;                             // ✔ allowed to change
    cout << "counter = " << counter << endl;  // counter = 301
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.6 : "am I at compile time?" + old-style template recursion    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

constexpr const char* where() {
    if (is_constant_evaluated()) return "compile time";
    return "run time";
}

template <int N>                          // pre-C++11 style: the compiler
struct Fact {                             // "recurses" through templates
    static constexpr long long value = N * Fact<N - 1>::value;
};
template <>
struct Fact<0> { static constexpr long long value = 1; };

int main() {
    constexpr const char* a = where();
    const char* b = where();
    cout << "constexpr variable: " << a << endl;     // compile time
    cout << "normal variable:    " << b << endl;     // run time
    cout << "Fact<12> = " << Fact<12>::value << endl;   // 479001600
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.7 : constexpr catches bugs while compiling                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

constexpr int safeDivide(int a, int b) {
    return a / b;                         // b == 0 is undefined behaviour
}

constexpr int percent(int part, int total) { return part * 100 / total; }

int main() {
    constexpr int ok = safeDivide(10, 2);
    cout << ok << endl;                   // 5
    // constexpr int bad = safeDivide(10, 0);
    //   ✘ compile error: "division by zero is not a constant expression"
    //   → the bug is found BEFORE the program ever runs

    static_assert(percent(45, 50) == 90, "percent() is wrong");
    cout << percent(45, 50) << "%" << endl;          // 90%
    return 0;
}
