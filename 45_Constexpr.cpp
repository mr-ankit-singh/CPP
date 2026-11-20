/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   COMPILE-TIME PROGRAMMING  (const, constexpr, consteval)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Compile-time programming kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Kuch calculations COMPILE karte waqt hi ho jaayein
 *  ✔ Runtime par answer pehle se ready → zero cost
 *  ✔ Galtiyan compile time par hi pakdi jaayein
 *
 *   KEYWORD      VERSION  MATLAB
 *   ───────────  ───────  ─────────────────────────────────────
 *   const        C++98    badal nahi sakte (value runtime par
 *                         bhi aa sakti hai)
 *   constexpr    C++11    compile time par calculate HO SAKTA
 *                         hai (agar input bhi constant ho)
 *   consteval    C++20    compile time par HI hona chahiye
 *                         ("immediate function")
 *   constinit    C++20    static variable compile time par
 *                         initialize ho (badal sakte ho baad mein)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  const  vs  constexpr                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int n; std::cin >> n;
 *        const     int a = n;       // ✔ runtime value, read-only
 *        constexpr int b = n;       // ✘ error: n compile time
 *                                   //   par pata nahi
 *        constexpr int c = 10 * 5;  // ✔ compile time
 *
 *  ✔ Array size, template argument, case label, static_assert
 *    → sirf compile-time constant chahiye
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  constexpr FUNCTION                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        constexpr int square(int x) { return x * x; }
 *
 *        constexpr int a = square(5);   // compile time
 *        int b = square(userInput);     // runtime (bhi chalega)
 *
 *  ✔ C++11: sirf ek return statement
 *  ✔ C++14: loops, if, local variables allowed
 *  ✔ C++20: virtual, try-catch, new/delete (andar hi), vector,
 *           string bhi constexpr mein
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  consteval  (C++20)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        consteval int id(int x) { return x; }
 *        id(5);           // ✔
 *        id(userInput);   // ✘ error → runtime par nahi chalega
 *
 *  ✔ Guarantee chahiye ki kuch bhi runtime par na ho
 *  ✔ if consteval { } (C++23) → abhi compile time par hain?
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  constinit  (C++20)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Global / static variable ko compile time par init karo
 *  ✔ "Static initialization order fiasco" se bachata hai
 *  ✔ constexpr ki tarah const NAHI → baad mein badal sakte ho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  constexpr KE AUR USE                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ constexpr constructor → compile-time objects
 *  ✔ if constexpr (39 file)
 *  ✔ constexpr lambda (C++17 se lambdas default constexpr)
 *  ✔ Lookup tables compile time par banao
 *  ✔ std::is_constant_evaluated() (C++20)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.1 : const vs constexpr                                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <array>
using namespace std;

int main() {

    int n;
    cout << "Number: ";
    cin >> n;

    const int runtimeConst = n;          // ✔ runtime value
    // constexpr int bad = n;            ✘ error
    constexpr int SIZE = 4 * 2;          // ✔ compile time

    array<int, SIZE> arr{};              // template arg → constexpr
    // array<int, runtimeConst> x;       ✘ error
    static_assert(SIZE == 8, "SIZE 8 hona chahiye");

    cout << "\nruntimeConst = " << runtimeConst << endl;
    cout << "arr.size()   = " << arr.size()   << endl;
    return 0;
}

/*
 *  Output:
 *        Number: 7
 *        runtimeConst = 7
 *        arr.size()   = 8
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.2 : constexpr function (dono jagah chalta)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

constexpr long long factorial(int n) {
    long long r = 1;                         // C++14: loop allowed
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

    constexpr long long f10 = factorial(10);      // compile time
    static_assert(f10 == 3628800);
    static_assert(isPrime(97) && !isPrime(91));   // compile time test

    int x = 5;
    long long fx = factorial(x);                  // runtime

    cout << "factorial(10) = " << f10 << "  (compile time)\n";
    cout << "factorial(5)  = " << fx  << "  (runtime)\n";
    return 0;
}

/*
 *  Output:
 *        factorial(10) = 3628800  (compile time)
 *        factorial(5)  = 120  (runtime)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.3 : Compile-time lookup table                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <array>
using namespace std;

// Fibonacci table compile time par → runtime par sirf padhna
constexpr auto makeFibTable() {
    array<long long, 50> t{};
    t[0] = 0; t[1] = 1;
    for (size_t i = 2; i < t.size(); ++i) t[i] = t[i - 1] + t[i - 2];
    return t;
}

constexpr auto FIB = makeFibTable();

// Squares table
constexpr auto SQUARES = [] {
    array<int, 10> s{};
    for (int i = 0; i < 10; ++i) s[i] = i * i;
    return s;
}();

int main() {
    static_assert(FIB[10] == 55);
    cout << "FIB[49]     = " << FIB[49] << endl;
    cout << "SQUARES[9]  = " << SQUARES[9] << endl;
    return 0;
}

/*
 *  Output:
 *        FIB[49]     = 7778742049
 *        SQUARES[9]  = 81
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.4 : constexpr class (compile-time objects)                    │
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
constexpr Point SHIFT = ORIGIN + Point{3, 4};

int main() {
    static_assert(SHIFT.x() == 3 && SHIFT.y() == 4);
    cout << "SHIFT = (" << SHIFT.x() << ", " << SHIFT.y() << ")\n";
    return 0;
}

/*
 *  Output:
 *        SHIFT = (3, 4)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.5 : consteval + constinit (C++20)                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

consteval int compileTimeOnly(int x) { return x * 100; }

constexpr int both(int x) { return x + 1; }

constinit int counter = compileTimeOnly(3);   // compile time init,
                                              // par const nahi
int main() {

    constexpr int a = compileTimeOnly(5);     // ✔
    cout << "a       = " << a << endl;

    int user = 7;
    cout << "both()  = " << both(user) << endl;   // ✔ runtime ok
    // compileTimeOnly(user);                 ✘ error: not constant

    counter += 1;                             // ✔ badal sakte
    cout << "counter = " << counter << endl;
    return 0;
}

/*
 *  Output:
 *        a       = 500
 *        both()  = 8
 *        counter = 301
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 45.6 : is_constant_evaluated + template metaprog.                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

constexpr const char* where() {
    if (is_constant_evaluated()) return "compile time";
    return "runtime";
}

// Purana tarika: template recursion se compile-time factorial
template <int N>
struct Fact { static constexpr long long value = N * Fact<N - 1>::value; };
template <>
struct Fact<0> { static constexpr long long value = 1; };

int main() {
    constexpr const char* a = where();
    const char* b = where();
    cout << "constexpr var → " << a << endl;
    cout << "normal var    → " << b << endl;

    cout << "Fact<12>      = " << Fact<12>::value << " (TMP)\n";
    return 0;
}

/*
 *  Output:
 *        constexpr var → compile time
 *        normal var    → runtime
 *        Fact<12>      = 479001600 (TMP)
 */
