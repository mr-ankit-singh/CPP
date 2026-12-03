/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║          TYPE TRAITS,  SFINAE,  if constexpr,  CONCEPTS (C++20)           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A template accepts ANY type:
 *        template <typename T> T square(T x) { return x * x; }
 *        square("hello");      → a 50-line confusing error!
 *  ✔ Humein chahiye: (1) template sirf sahi types le (jaise numbers),
 *    (2) galat type par CHHOTA aur SAAF error, (3) kabhi kabhi type ke
 *    hisaab se alag code chalana.
 *
 *  How C++ solved it over time
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        C++11   type traits + SFINAE (enable_if)    ← works, ugly syntax
 *          │
 *        C++17   if constexpr                        ← branch inside one
 *          │                                           function
 *        C++20   CONCEPTS + requires                 ← clean ✔ use this
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TYPE TRAITS  —  questions you ask the compiler about a type         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a type trait is a small compile-time tool that either
 *    ANSWERS a yes/no question about a type, or GIVES a changed type.
 *  ✔ Simple words me: compiler se sawaal — "kya T integer hai?",
 *    "T se const hata ke kya bachega?" Jawab compile time par milta
 *    hai, program chalne se pehle.
 *
 *  Syntax:
 *        #include <type_traits>
 *        std::is_integral_v<T>          // a bool: question trait  (_v)
 *        std::remove_const_t<T>         // a type: changed type    (_t)
 *
 *   QUESTION TRAIT                 TRUE WHEN T IS
 *   ─────────────────────────────  ──────────────────────────────────
 *   is_integral_v<T>               int, char, bool, long …
 *   is_floating_point_v<T>         float, double, long double
 *   is_arithmetic_v<T>             integral OR floating point
 *   is_pointer_v<T>                T*
 *   is_reference_v<T>              T& or T&&
 *   is_const_v<T>                  const T
 *   is_same_v<T, U>                exactly the same type as U
 *   is_base_of_v<Base, Derived>    Derived inherits from Base
 *   is_class_v<T>                  a class / struct
 *
 *   CHANGING TRAIT                 RESULT
 *   ─────────────────────────────  ──────────────────────────────────
 *   remove_const_t<const int>      int
 *   remove_reference_t<int&>       int
 *   remove_pointer_t<int*>         int
 *   add_pointer_t<int>             int*
 *   decay_t<const int&>            int  (what a by-value param becomes)
 *   conditional_t<B, T, F>         T if B is true, otherwise F
 *   common_type_t<int, double>     double (the type both convert to)
 *
 *  ✔ _v is short for ::value (C++17), _t is short for ::type (C++14)
 *  ✔ static_assert(trait, "message") → stop compiling with YOUR message
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SFINAE  &  enable_if  (the old way — read it, don't write it)       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: SFINAE = "Substitution Failure Is Not An Error". When
 *    the compiler tries a template and putting T in makes the
 *    SIGNATURE invalid, that template is just REMOVED from the list of
 *    candidates — no error.
 *  ✔ enable_if uses this to switch an overload ON or OFF:
 *
 *  Syntax:
 *        template <typename T,
 *                  std::enable_if_t<std::is_integral_v<T>, int> = 0>
 *        void f(T x);        // exists ONLY when T is an integer
 *
 *        f(3.14) — compiler checks every candidate:
 *        ┌──────────────────────────────────┬────────────────────────┐
 *        │ f for integers   (enable_if fails)│ ✘ silently removed     │
 *        │ f for floating   (enable_if ok)   │ ✔ chosen               │
 *        └──────────────────────────────────┴────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  if constexpr  (C++17)  —  a compile-time if                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: if constexpr checks its condition at COMPILE time, and
 *    the branch that is false is thrown away (not even compiled for
 *    that type).
 *
 *  Syntax:
 *        if constexpr (std::is_integral_v<T>) { ... }
 *        else if constexpr (...)            { ... }
 *        else                               { ... }
 *
 *   NORMAL if                          if constexpr
 *   ─────────────────────────────────  ─────────────────────────────────
 *   checked while the program runs     checked while COMPILING
 *   BOTH branches must compile for T   the false branch is discarded
 *   to_string(x) with T = string → ✘   ✔ fine, that branch is skipped
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  CONCEPTS  (C++20)  —  named rules for template types                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a concept is a NAMED compile-time rule that a type
 *    must follow, for example "T must be a number" or "T must have
 *    .size()". A template that uses it ACCEPTS only types that pass.
 *  ✔ Simple words me: concept ek "gate" hai template ke darwaze par.
 *    Galat type aaya to compiler seedha bolta hai: "Number<const char*>
 *    is false" — 50 lines nahi.
 *
 *  Syntax (define):
 *        template <typename T>
 *        concept Number = std::is_arithmetic_v<T>;
 *
 *  Syntax (use) — 4 equivalent ways:
 *        template <Number T> T sq(T x);                    // 1 ⭐
 *        template <typename T> requires Number<T> T sq(T x);  // 2
 *        template <typename T> T sq(T x) requires Number<T>;  // 3
 *        Number auto sq(Number auto x);                    // 4 (short)
 *
 *  requires-expression → "this code must compile for T":
 *        template <typename T>
 *        concept Printable = requires(T x) {
 *            std::cout << x;                              // must work
 *            { x.size() } -> std::convertible_to<size_t>; // and return
 *        };                                               // a size
 *
 *  Standard concepts (<concepts>):
 *        integral, floating_point, signed_integral, same_as<T, U>,
 *        derived_from<D, B>, convertible_to<From, To>,
 *        equality_comparable, totally_ordered, invocable<F, Args...>,
 *        copyable, movable, default_initializable …
 *
 *   WAY             SINCE   READABLE?   ERROR MESSAGE
 *   ──────────────  ──────  ──────────  ─────────────────────────────────
 *   enable_if       C++11   ✘ hard      long, confusing
 *   if constexpr    C++17   ✔           picks a branch inside one fn
 *   concepts        C++20   ✔✔          "constraint not satisfied" ✔
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.1 : type traits -> asking questions about types               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>
using namespace std;

struct Animal {};
struct Dog : Animal {};

int main() {

    cout << boolalpha;
    cout << is_integral_v<int> << endl;             // true
    cout << is_integral_v<double> << endl;          // false
    cout << is_floating_point_v<float> << endl;     // true
    cout << is_pointer_v<int*> << endl;             // true
    cout << is_same_v<int, int32_t> << endl;        // true (on most PCs)
    cout << is_class_v<string> << endl;             // true
    cout << is_base_of_v<Animal, Dog> << endl;      // true
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.2 : type transformations (_t traits)                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

int main() {

    using A = remove_const_t<const int>;          // int
    using B = remove_reference_t<double&>;        // double
    using C = remove_pointer_t<char*>;            // char
    using D = decay_t<const int&>;                // int
    using E = conditional_t<(sizeof(int) == 4), long, short>;   // long
    using F = common_type_t<int, float, double>;  // double

    cout << boolalpha;
    cout << is_same_v<A, int> << is_same_v<B, double> << is_same_v<C, char>
         << endl;                                 // truetruetrue
    cout << is_same_v<D, int> << is_same_v<E, long> << is_same_v<F, double>
         << endl;                                 // truetruetrue
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.3 : static_assert + a trait -> your own error message         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

template <typename T>
T average(T a, T b) {
    static_assert(is_arithmetic_v<T>, "average() works only with numbers!");
    return (a + b) / 2;
}

int main() {
    cout << average(4, 8) << endl;          // 6
    cout << average(2.5, 3.5) << endl;      // 3
    // average(string("a"), string("b"));
    //   → error: static assertion failed: average() works only with ...
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.4 : SFINAE with enable_if (C++11 style)                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

template <typename T, enable_if_t<is_integral_v<T>, int> = 0>
void describe(T x) { cout << x << " -> integer version" << endl; }

template <typename T, enable_if_t<is_floating_point_v<T>, int> = 0>
void describe(T x) { cout << x << " -> floating version" << endl; }

int main() {
    describe(10);           // 10 -> integer version
    describe(3.14);         // 3.14 -> floating version
    describe('A');          // A -> integer version   (char is integral)
    // describe("hi");      ✘ no candidate survives → error
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.5 : if constexpr (C++17) -> different code per type           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
using namespace std;

template <typename T>
string toText(const T& x) {
    if constexpr (is_same_v<T, string>) {
        return "\"" + x + "\"";
    } else if constexpr (is_arithmetic_v<T>) {
        return to_string(x);          // never compiled for T = string ✔
    } else if constexpr (is_pointer_v<T>) {
        return x ? "ptr->" + toText(*x) : "nullptr";
    } else {
        return "[unknown type]";
    }
}

int main() {
    int n = 7;
    cout << toText(42) << endl;              // 42
    cout << toText(string("hi")) << endl;    // "hi"
    cout << toText(&n) << endl;              // ptr->7
    cout << toText(vector<int>{}) << endl;   // [unknown type]
    return 0;
}
// ✔ With a NORMAL if, to_string(string) would also be compiled → error


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.6 : concepts -> define one, use it 4 ways                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <concepts>
#include <iostream>
#include <type_traits>
using namespace std;

template <typename T>
concept Number = is_arithmetic_v<T>;              // the rule

template <Number T>                               // way 1
T square(T x) { return x * x; }

template <typename T> requires Number<T>          // way 2
T cube(T x) { return x * x * x; }

template <typename T>
T twice(T x) requires Number<T> { return 2 * x; } // way 3

Number auto half(Number auto x) { return x / 2; } // way 4

int main() {
    cout << square(5) << endl;              // 25
    cout << cube(1.5) << endl;              // 3.375
    cout << twice(21) << endl;              // 42
    cout << half(9.0) << endl;              // 4.5
    // square("hi");
    //   → error: ... 'Number<const char*>' evaluated to false
    //     (short and clear ✔)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.7 : requires-expression -> check what a type can DO           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <concepts>
#include <iostream>
#include <list>
#include <string>
#include <vector>
using namespace std;

template <typename T>                       // "has .size() and [ ]"
concept RandomAccessContainer = requires(T c, size_t i) {
    { c.size() } -> convertible_to<size_t>;
    c[i];
};

template <typename T>                       // "can be printed with <<"
concept Printable = requires(ostream& os, T x) { os << x; };

template <RandomAccessContainer C>
void printMiddle(const C& c) {
    cout << "middle = " << c[c.size() / 2] << endl;
}

void show(const Printable auto& x) { cout << "show: " << x << endl; }

int main() {
    printMiddle(vector<int>{1, 2, 3, 4, 5});    // middle = 3
    printMiddle(string("abcde"));               // middle = c
    // printMiddle(list<int>{1, 2, 3});         ✘ list has no [ ]

    show(42);                                   // show: 42
    show("text");                               // show: text
    cout << boolalpha << RandomAccessContainer<list<int>> << endl;  // false
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.8 : standard concepts + overloading on concepts               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <concepts>
#include <iostream>
#include <string>
using namespace std;

void info(integral auto x)       { cout << x << " : integral" << endl; }
void info(floating_point auto x) { cout << x << " : floating" << endl; }
void info(const string& s)       { cout << s << " : string" << endl; }

struct Shape { virtual ~Shape() = default; };
struct Circle : Shape {};
struct Car {};

template <typename T>
void draw(const T&) requires derived_from<T, Shape> {
    cout << "drawing a shape" << endl;
}

int main() {
    info(10);                       // 10 : integral
    info(2.5f);                     // 2.5 : floating
    info(string("hello"));          // hello : string

    draw(Circle{});                 // drawing a shape
    // draw(Car{});                 ✘ Car is not derived_from Shape
    return 0;
}
