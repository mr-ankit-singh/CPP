/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  VARIADIC TEMPLATES  &  FOLD EXPRESSIONS                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek print() chahiye jo 1 argument bhi le, 5 bhi, aur sab alag types
 *    ke (int, string, double …). Normal function me parameters FIXED
 *    hote hain. C ka printf("%d %s") chalta hai par type-safe nahi —
 *    galat %d diya to garbage / crash.
 *
 *  What is a variadic template?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a variadic template is a template that accepts ANY
 *    NUMBER of arguments (0, 1, 10 …), each of ANY type — and it is
 *    fully type-checked at compile time.
 *  ✔ STL me har jagah: make_unique(args...), emplace_back(args...),
 *    std::tuple<int, string, double>, std::thread(f, args...)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE THREE NEW WORDS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   WORD              EASY MEANING                       LOOKS LIKE
 *   ────────────────  ─────────────────────────────────  ──────────────────
 *   parameter pack    a "bag" holding any number of      typename... Args
 *                     TYPES or VALUES                    Args... args
 *   pack expansion    open the bag: repeat a pattern     args...
 *                     once for every item                f(args)...
 *   sizeof...(pack)   how many items are in the bag      sizeof...(args)
 *
 *  Syntax:
 *        template <typename... Args>        // Args = pack of TYPES
 *        void f(Args... args) {             // args = pack of VALUES
 *            sizeof...(args);               // number of arguments
 *            g(args...);                    // expand: g(a1, a2, a3)
 *        }
 *
 *        f(1, "two", 3.0);
 *          Args = { int, const char*, double }
 *          args = { 1,   "two",       3.0    }
 *
 *  ✔ The "..." position matters:
 *        typename... Args    → DECLARES a pack (dots BEFORE the name)
 *        args...             → EXPANDS a pack  (dots AFTER the name)
 *
 *  Pack expansion = "repeat this pattern for every item"
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        pattern...                   becomes
 *        ────────────────────────     ──────────────────────────────────
 *        args...                      a1, a2, a3
 *        f(args)...                   f(a1), f(a2), f(a3)
 *        to_string(args)...           to_string(a1), to_string(a2), ...
 *        std::forward<Args>(args)...  forward<A1>(a1), forward<A2>(a2)...
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WAY 1 — RECURSION  (C++11 style): peel one argument at a time       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        void print() {}                          // BASE case: empty bag
 *
 *        template <typename T, typename... Rest>
 *        void print(T first, Rest... rest) {
 *            std::cout << first << " ";           // handle ONE
 *            print(rest...);                      // pass the REST on
 *        }
 *
 *        print(1, "two", 3.0)
 *          ├─ first = 1       rest = ("two", 3.0)
 *          └─► print("two", 3.0)
 *                ├─ first = "two"   rest = (3.0)
 *                └─► print(3.0)
 *                      ├─ first = 3.0   rest = ()
 *                      └─► print()        ← base case, stop
 *
 *  ✔ Each call is a DIFFERENT function made by the compiler — all at
 *    compile time, nothing recursive happens at run time really
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  WAY 2 — FOLD EXPRESSIONS  (C++17): one line, no recursion           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a fold expression applies a binary operator between
 *    ALL items of a pack:  (args + ...)  means  a1 + a2 + a3 + ...
 *
 *   FORM                 EXPANDS TO                      NAME
 *   ───────────────────  ──────────────────────────────  ────────────────
 *   (args + ...)         a1 + (a2 + (a3 + a4))           unary right fold
 *   (... + args)         ((a1 + a2) + a3) + a4           unary left fold
 *   (args + ... + 0)     a1 + (a2 + (a3 + 0))            binary right fold
 *   (0 + ... + args)     ((0 + a1) + a2) + a3            binary left fold
 *
 *  ✔ The brackets ( ) around a fold are COMPULSORY
 *  ✔ Works with any binary operator: + - * / && || , << ...
 *        (std::cout << ... << args);              // print all, glued
 *        ((std::cout << args << " "), ...);       // comma fold: a
 *                                                 // statement per item
 *
 *  ⚠ Empty pack + unary fold:
 *        &&  → true      ||  → false      ,  → void()
 *        any other operator → COMPILE ERROR
 *        → give a starting value (binary fold):  (0 + ... + args)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  FORWARDING A PACK  (how make_unique works)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        template <typename T, typename... Args>
 *        std::unique_ptr<T> create(Args&&... args) {
 *            return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
 *        }
 *
 *  ✔ Args&&... = a pack of forwarding references; forward keeps each
 *    argument's lvalue / rvalue-ness → no extra copies (file 41)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  std::tuple  —  a variadic CLASS                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        std::tuple<int, std::string, double> t{1, "a", 2.5};
 *        std::get<1>(t);               // "a"   (index known at compile time)
 *        auto [id, name, score] = t;   // structured binding (C++17)
 *        std::apply(f, t);             // call f(1, "a", 2.5)
 *        std::tie(x, y, std::ignore) = t;   // unpack into variables
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.1 : recursive variadic print                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

void print() { cout << endl; }                 // base case: nothing left

template <typename T, typename... Rest>
void print(const T& first, const Rest&... rest) {
    cout << first;
    if (sizeof...(rest) > 0) cout << ", ";     // more items coming?
    print(rest...);                            // pass on the rest
}

int main() {
    print(1, "two", 3.0, 'c', string("five")); // 1, two, 3, c, five
    print("only one");                         // only one
    print();                                   // (an empty line)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.2 : sizeof... + fold expressions (sum, average, product)      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename... Args>
auto sum(Args... args) {
    return (0 + ... + args);              // binary left fold: safe if empty
}

template <typename... Args>
double average(Args... args) {
    static_assert(sizeof...(args) > 0, "give at least one number");
    return static_cast<double>(sum(args...)) / sizeof...(args);
}

template <typename... Args>
auto product(Args... args) { return (args * ...); }    // unary right fold

int main() {
    cout << sum(1, 2, 3, 4) << endl;      // 10
    cout << sum() << endl;                // 0     (empty pack → just 0)
    cout << sum(1.5, 2, 3) << endl;       // 6.5
    cout << average(2, 4, 9) << endl;     // 5
    cout << product(2, 3, 4) << endl;     // 24
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.3 : folds with << , comma, && , ||                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename... Args>
void printAll(const Args&... args) {
    (cout << ... << args) << endl;          // cout << a1 << a2 << a3
}

template <typename... Args>
void printSpaced(const Args&... args) {
    ((cout << "[" << args << "] "), ...);   // one statement per item
    cout << endl;
}

template <typename... Args>
bool allPositive(Args... args) { return ((args > 0) && ...); }

template <typename... Args>
bool anyZero(Args... args) { return ((args == 0) || ...); }

int main() {
    printAll("x=", 5, ", y=", 2.5);         // x=5, y=2.5
    printSpaced(1, "two", 3.0);             // [1] [two] [3]

    cout << boolalpha;
    cout << allPositive(1, 2, 3) << endl;   // true
    cout << allPositive(1, -2, 3) << endl;  // false
    cout << anyZero(4, 0, 7) << endl;       // true
    cout << allPositive() << endl;          // true   (empty && is true)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.4 : pack expansion with a pattern                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
using namespace std;

template <typename... Args>
vector<string> toStrings(const Args&... args) {
    return { to_string(args)... };          // to_string(a1), to_string(a2)…
}

template <typename... Args>
vector<int> doubled(Args... args) {
    return { (args * 2)... };               // pattern: (x * 2) for each
}

template <typename F, typename... Args>
void forEachArg(F fn, Args&&... args) {
    (fn(args), ...);                        // call fn on every argument
}

int main() {
    for (auto& s : toStrings(1, 22, 333)) cout << s << "(" << s.size() << ") ";
    cout << endl;                           // 1(1) 22(2) 333(3)

    for (int x : doubled(1, 2, 3)) cout << x << " ";
    cout << endl;                           // 2 4 6

    forEachArg([](const auto& x) { cout << "-> " << x << endl; },
               42, "hello", 3.14);
    // -> 42
    // -> hello
    // -> 3.14
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.5 : a type-safe logger (real use)                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <sstream>
#include <string>
using namespace std;

enum class Level { INFO, WARN, ERROR };

template <typename... Args>
void log(Level lvl, const Args&... args) {
    static const char* names[] = {"INFO ", "WARN ", "ERROR"};
    ostringstream os;
    (os << ... << args);                    // any number, any types
    cout << "[" << names[static_cast<int>(lvl)] << "] " << os.str() << endl;
}

int main() {
    int users = 42;
    double load = 0.87;
    log(Level::INFO,  "Server started on port ", 8080);
    log(Level::WARN,  "Users online: ", users, ", load: ", load);
    log(Level::ERROR, "Disk ", 'C', " full!");
    // [INFO ] Server started on port 8080
    // [WARN ] Users online: 42, load: 0.87
    // [ERROR] Disk C full!
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.6 : std::tuple, get, apply, tie                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <tuple>
using namespace std;

tuple<int, int, double> stats(int a, int b) {       // return 3 values
    return {a + b, a * b, (a + b) / 2.0};
}

int add3(int a, int b, int c) { return a + b + c; }

int main() {

    tuple<int, string, double> t{1, "Ankit", 88.5};
    cout << get<0>(t) << " " << get<1>(t) << " " << get<2>(t) << endl;
    // 1 Ankit 88.5
    cout << tuple_size_v<decltype(t)> << endl;      // 3

    auto [s, p, avg] = stats(4, 6);                 // structured binding
    cout << s << " " << p << " " << avg << endl;    // 10 24 5

    int x, y;
    tie(x, y, ignore) = stats(2, 3);                // older way
    cout << x << " " << y << endl;                  // 5 6

    cout << apply(add3, make_tuple(1, 2, 3)) << endl;   // 6
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.7 : a variadic factory (how make_unique works)                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
#include <utility>
using namespace std;

struct Player {
    string name; int level; double hp;
    Player(string n, int l, double h) : name(move(n)), level(l), hp(h) {
        cout << "Player created: " << name << endl;
    }
};

template <typename T, typename... Args>
unique_ptr<T> create(Args&&... args) {      // ANY class, ANY constructor
    return unique_ptr<T>(new T(forward<Args>(args)...));
}

int main() {
    auto p = create<Player>("Hero", 5, 99.5);   // Player created: Hero
    cout << p->name << " L" << p->level << " HP " << p->hp << endl;
    // Hero L5 HP 99.5
    auto s = create<string>(5, '*');            // string(5, '*')
    cout << *s << endl;                         // *****
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.8 : compile-time checks on a whole pack                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <type_traits>
using namespace std;

template <typename T, typename... Rest>
constexpr bool allSame = (is_same_v<T, Rest> && ...);   // fold over TYPES

template <typename... Args>
int sumInts(Args... args) {
    static_assert((is_integral_v<Args> && ...), "only integers allowed");
    return (0 + ... + args);
}

int main() {
    cout << boolalpha;
    cout << allSame<int, int, int> << endl;         // true
    cout << allSame<int, double> << endl;           // false
    cout << sumInts(1, 2, 3) << endl;               // 6
    // sumInts(1, 2.5);   ✘ compile error: only integers allowed
    return 0;
}
