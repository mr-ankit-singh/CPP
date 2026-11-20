/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  VARIADIC TEMPLATES  &  FOLD EXPRESSIONS                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Variadic template kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Aisa template jo KITNE BHI arguments le sake (0, 1, 10 ...)
 *  ✔ Har argument ka type alag ho sakta hai
 *  ✔ C++11 se. printf jaisa, lekin TYPE-SAFE
 *  ✔ std::make_unique, std::tuple, emplace_back isi par bane hain
 *
 *  Syntax:
 *        template <typename... Args>      // Args = "parameter pack"
 *        void f(Args... args) { ... }     // args = "function pack"
 *
 *        sizeof...(Args)                  // kitne arguments
 *        args...                          // pack ko "khol" do
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RECURSION SE PACK KHOLNA  (C++11 style)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        void print() {}                          // base case
 *
 *        template <typename T, typename... Rest>
 *        void print(T first, Rest... rest) {
 *            std::cout << first << " ";
 *            print(rest...);                      // baaki bhejo
 *        }
 *
 *        print(1, "two", 3.0)
 *          → print(1, "two", 3.0)   first = 1
 *          → print("two", 3.0)      first = "two"
 *          → print(3.0)             first = 3.0
 *          → print()                base case
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  FOLD EXPRESSIONS  (C++17)                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Recursion ki zaroorat nahi → ek line mein
 *
 *   FORM                 EXPAND HOTA HAI
 *   ───────────────────  ───────────────────────────────────────
 *   (args + ...)         a1 + (a2 + (a3 + a4))     unary right
 *   (... + args)         ((a1 + a2) + a3) + a4     unary left
 *   (args + ... + 0)     a1 + (a2 + (a3 + 0))      binary right
 *   (0 + ... + args)     ((0 + a1) + a2) + a3      binary left
 *
 *  ✔ Koi bhi binary operator: + - * / && || , << ...
 *        (std::cout << ... << args);              // sab print
 *        ((std::cout << args << " "), ...);       // comma fold
 *
 *  ⚠ Khaali pack ke saath unary fold:
 *        && → true,  || → false,  , → void,  baaki → ERROR
 *        → binary fold (initial value) use karo
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  PERFECT FORWARDING  (preview)                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        template <typename... Args>
 *        T* make(Args&&... args) {
 *            return new T(std::forward<Args>(args)...);
 *        }
 *
 *  ✔ Arguments ko BINA copy ke aage bhejna → 41 file
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  std::tuple  (variadic class)                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::tuple<int, std::string, double> t{1, "a", 2.5};
 *        std::get<1>(t);               // "a"
 *        auto [id, name, score] = t;   // structured binding
 *        std::apply(f, t);             // tuple ko args bana do
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.1 : Recursive variadic print                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

void print() { cout << endl; }                 // base case

template <typename T, typename... Rest>
void print(const T& first, const Rest&... rest) {
    cout << first;
    if (sizeof...(rest) > 0) cout << ", ";
    print(rest...);                            // baaki ke saath
}

int main() {
    print(1, "two", 3.0, 'c', string("five"));
    print("sirf ek");
    print();                                   // khaali line
    return 0;
}

/*
 *  Output:
 *        1, two, 3, c, five
 *        sirf ek
 *
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.2 : sizeof... + fold expression (sum, avg)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename... Args>
auto sum(Args... args) {
    return (0 + ... + args);              // binary left fold
}

template <typename... Args>
double average(Args... args) {
    static_assert(sizeof...(args) > 0, "kam se kam ek number do");
    return static_cast<double>(sum(args...)) / sizeof...(args);
}

template <typename... Args>
auto product(Args... args) { return (args * ...); }

int main() {
    cout << "sum(1,2,3,4)     = " << sum(1, 2, 3, 4)       << endl;
    cout << "sum()            = " << sum()                 << endl;
    cout << "sum(1.5, 2, 3)   = " << sum(1.5, 2, 3)        << endl;
    cout << "average(2,4,9)   = " << average(2, 4, 9)      << endl;
    cout << "product(2,3,4)   = " << product(2, 3, 4)      << endl;
    return 0;
}

/*
 *  Output:
 *        sum(1,2,3,4)     = 10
 *        sum()            = 0
 *        sum(1.5, 2, 3)   = 6.5
 *        average(2,4,9)   = 5
 *        product(2,3,4)   = 24
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.3 : Fold with << , comma, && , ||                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

template <typename... Args>
void printAll(const Args&... args) {
    (cout << ... << args) << endl;          // sab chipak ke
}

template <typename... Args>
void printSpaced(const Args&... args) {
    ((cout << "[" << args << "] "), ...);   // comma fold
    cout << endl;
}

template <typename... Args>
bool allPositive(Args... args) { return ((args > 0) && ...); }

template <typename... Args>
bool anyZero(Args... args) { return ((args == 0) || ...); }

int main() {
    printAll("x=", 5, ", y=", 2.5);
    printSpaced(1, "two", 3.0);

    cout << boolalpha;
    cout << "allPositive(1,2,3)  : " << allPositive(1, 2, 3)  << endl;
    cout << "allPositive(1,-2,3) : " << allPositive(1, -2, 3) << endl;
    cout << "anyZero(4,0,7)      : " << anyZero(4, 0, 7)      << endl;
    cout << "allPositive()       : " << allPositive()         << endl;
    return 0;
}

/*
 *  Output:
 *        x=5, y=2.5
 *        [1] [two] [3]
 *        allPositive(1,2,3)  : true
 *        allPositive(1,-2,3) : false
 *        anyZero(4,0,7)      : true
 *        allPositive()       : true    ← khaali && = true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.4 : Pack ko container mein + har arg par kaam                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
using namespace std;

template <typename... Args>
vector<string> toStrings(const Args&... args) {
    return { to_string(args)... };            // pack expansion
}

template <typename F, typename... Args>
void forEachArg(F fn, Args&&... args) {
    (fn(args), ...);                          // har arg par fn
}

int main() {
    auto v = toStrings(1, 22, 333);
    for (auto& s : v) cout << s << " (len " << s.size() << ")\n";

    forEachArg([](const auto& x) { cout << "→ " << x << endl; },
               42, "hello", 3.14);
    return 0;
}

/*
 *  Output:
 *        1 (len 1)
 *        22 (len 2)
 *        333 (len 3)
 *        → 42
 *        → hello
 *        → 3.14
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.5 : Type-safe logger (real use)                               │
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
    (os << ... << args);
    cout << "[" << names[static_cast<int>(lvl)] << "] " << os.str()
         << endl;
}

int main() {
    int users = 42;
    double load = 0.87;
    log(Level::INFO,  "Server started on port ", 8080);
    log(Level::WARN,  "Users online: ", users, ", load: ", load);
    log(Level::ERROR, "Disk ", 'C', " full!");
    return 0;
}

/*
 *  Output:
 *        [INFO ] Server started on port 8080
 *        [WARN ] Users online: 42, load: 0.87
 *        [ERROR] Disk C full!
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.6 : std::tuple, get, apply, tie                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <tuple>
#include <string>
using namespace std;

// Function se kai values return
tuple<int, int, double> stats(int a, int b) {
    return {a + b, a * b, (a + b) / 2.0};
}

int add3(int a, int b, int c) { return a + b + c; }

int main() {

    tuple<int, string, double> t{1, "Ankit", 88.5};
    cout << get<0>(t) << " " << get<1>(t) << " " << get<2>(t) << endl;
    cout << "size = " << tuple_size_v<decltype(t)> << endl;

    auto [s, p, avg] = stats(4, 6);          // structured binding
    cout << "sum=" << s << " prod=" << p << " avg=" << avg << endl;

    int x, y;
    tie(x, y, ignore) = stats(2, 3);         // purana tarika
    cout << "tie → " << x << " " << y << endl;

    auto args = make_tuple(1, 2, 3);
    cout << "apply(add3) = " << apply(add3, args) << endl;

    return 0;
}

/*
 *  Output:
 *        1 Ankit 88.5
 *        size = 3
 *        sum=10 prod=24 avg=5
 *        tie → 5 6
 *        apply(add3) = 6
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 38.7 : Variadic factory (make_unique jaisa)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
#include <utility>
using namespace std;

struct Player {
    string name; int level; double hp;
    Player(string n, int l, double h) : name(move(n)), level(l), hp(h) {
        cout << "Player bana: " << name << endl;
    }
};

// Kisi bhi class ka object, kitne bhi constructor args
template <typename T, typename... Args>
unique_ptr<T> create(Args&&... args) {
    return unique_ptr<T>(new T(forward<Args>(args)...));
}

int main() {
    auto p = create<Player>("Hero", 5, 99.5);
    cout << p->name << " L" << p->level << " HP " << p->hp << endl;

    auto s = create<string>(5, '*');          // string(5, '*')
    cout << *s << endl;
    return 0;
}

/*
 *  Output:
 *        Player bana: Hero
 *        Hero L5 HP 99.5
 *        *****
 */
