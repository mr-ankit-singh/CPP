/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 MATH LIBRARY IN C++  (<cmath> & friends)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Math library kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ready-made functions → sqrt, pow, sin, log, round ...
 *  ✔ Header:  #include <cmath>       (C ka math.h ka C++ version)
 *  ✔ Saath mein kaam ke headers:
 *        <cstdlib>   → abs (int), rand (purana)
 *        <numeric>   → gcd, lcm  (C++17)
 *        <algorithm> → min, max, clamp (C++17)
 *        <limits>    → numeric_limits (type ki range)
 *        <numbers>   → std::numbers::pi  (C++20)
 *  ✔ Zyada tar functions DOUBLE leti / lauta-ti hain
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  BASIC FUNCTIONS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION        KAAM                    EXAMPLE → RESULT
 *   ──────────────  ──────────────────────  ──────────────────
 *   abs(x)          absolute value          abs(-7)     → 7
 *   fabs(x)         double ka abs           fabs(-2.5)  → 2.5
 *   sqrt(x)         square root             sqrt(49)    → 7
 *   cbrt(x)         cube root               cbrt(27)    → 3
 *   pow(a, b)       a ki power b            pow(2, 10)  → 1024
 *   hypot(a, b)     √(a² + b²)              hypot(3, 4) → 5
 *   fmod(a, b)      double ka remainder     fmod(7.5,2) → 1.5
 *
 *  ⚠ sqrt(-1) → NaN (not a number), crash nahi
 *  ⚠ pow() double lautata hai → int chahiye toh round karke
 *    cast karo:  (long long)llround(pow(10, 9))
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ROUNDING                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   x       ceil   floor   round   trunc
 *   ──────  ─────  ──────  ──────  ──────
 *    2.3      3      2       2       2
 *    2.5      3      2       3       2
 *    2.7      3      2       3       2
 *   -2.3     -2     -3      -2      -2
 *   -2.5     -2     -3      -3      -2
 *
 *  ✔ ceil  → upar wala integer
 *  ✔ floor → neeche wala integer
 *  ✔ round → nearest (0.5 → zero se door)
 *  ✔ trunc → decimal kaat do (zero ki taraf)
 *  ✔ lround / llround → seedha long / long long deta hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  EXPONENT, LOG, TRIGONOMETRY                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   exp(x)    e^x               log(x)    ln x  (base e)
 *   exp2(x)   2^x               log10(x)  base 10
 *   log2(x)   base 2            log1p(x)  ln(1 + x) accurate
 *
 *   sin cos tan       → angle RADIAN mein chahiye
 *   asin acos atan    → result radian mein
 *   atan2(y, x)       → sahi quadrant ke saath angle
 *
 *  ⚠ Degree → Radian:   rad = deg * π / 180
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  min / max / clamp / gcd / lcm                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        min(a, b), max(a, b)        <algorithm>
 *        min({a, b, c})              initializer list ✔
 *        clamp(x, lo, hi)            x ko range mein rakho (C++17)
 *        gcd(a, b), lcm(a, b)        <numeric> (C++17)
 *
 *  ⚠ min(3, 2.5) → ERROR (dono ka type same chahiye)
 *        min<double>(3, 2.5) ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  numeric_limits  &  FLOAT COMPARE                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        numeric_limits<int>::max()        2147483647
 *        numeric_limits<int>::min()        -2147483648
 *        numeric_limits<double>::epsilon() ~2.2e-16
 *        numeric_limits<double>::infinity()
 *
 *  ⚠ 0.1 + 0.2 == 0.3  → FALSE  (binary rounding error)
 *  ✔ Sahi tarika:  fabs(a - b) < 1e-9
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  kaunsa header?                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CHAHIYE                      HEADER        VERSION
 *   ───────────────────────────  ────────────  ────────
 *   sqrt, pow, sin, round        <cmath>       C++98
 *   abs (int)                    <cstdlib>     C++98
 *   min, max                     <algorithm>   C++98
 *   clamp                        <algorithm>   C++17
 *   gcd, lcm                     <numeric>     C++17
 *   numeric_limits               <limits>      C++98
 *   numbers::pi, numbers::e      <numbers>     C++20
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.1 : abs, sqrt, cbrt, pow, hypot, fmod                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    cout << "abs(-7)       = " << abs(-7)       << endl;
    cout << "fabs(-2.5)    = " << fabs(-2.5)    << endl;
    cout << "sqrt(49)      = " << sqrt(49)      << endl;
    cout << "cbrt(27)      = " << cbrt(27)      << endl;
    cout << "pow(2, 10)    = " << pow(2, 10)    << endl;
    cout << "pow(2, 0.5)   = " << pow(2, 0.5)   << endl;
    cout << "hypot(3, 4)   = " << hypot(3, 4)   << endl;
    cout << "fmod(7.5, 2)  = " << fmod(7.5, 2)  << endl;
    cout << "sqrt(-1)      = " << sqrt(-1)      << endl;   // NaN

    // pow ka result int mein → round karke lo
    long long big = llround(pow(10, 9));
    cout << "10^9 (llround)= " << big << endl;

    return 0;
}

/*
 *  Output:
 *        abs(-7)       = 7
 *        fabs(-2.5)    = 2.5
 *        sqrt(49)      = 7
 *        cbrt(27)      = 3
 *        pow(2, 10)    = 1024
 *        pow(2, 0.5)   = 1.41421
 *        hypot(3, 4)   = 5
 *        fmod(7.5, 2)  = 1.5
 *        sqrt(-1)      = nan      (kuch system par "-nan")
 *        10^9 (llround)= 1000000000
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.2 : Rounding → ceil, floor, round, trunc                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {

    double v[] = {2.3, 2.5, 2.7, -2.3, -2.5};

    cout << setw(6) << "x"     << setw(7) << "ceil"
         << setw(7) << "floor" << setw(7) << "round"
         << setw(7) << "trunc" << endl;

    for (double x : v) {
        cout << setw(6) << x
             << setw(7) << ceil(x)  << setw(7) << floor(x)
             << setw(7) << round(x) << setw(7) << trunc(x) << endl;
    }

    // Decimal places tak round (2 digit)
    double price = 49.8765;
    cout << "\n2 decimal tak : " << round(price * 100) / 100 << endl;

    // lround → seedha integer type
    long r = lround(7.6);
    cout << "lround(7.6)   : " << r << endl;

    return 0;
}

/*
 *  Output:
 *             x   ceil  floor  round  trunc
 *           2.3      3      2      2      2
 *           2.5      3      2      3      2
 *           2.7      3      2      3      2
 *          -2.3     -2     -3     -2     -2
 *          -2.5     -2     -3     -3     -2
 *
 *        2 decimal tak : 49.88
 *        lround(7.6)   : 8
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.3 : exp aur log                                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    cout << "exp(1)      = " << exp(1)      << endl;   // e
    cout << "exp2(8)     = " << exp2(8)     << endl;
    cout << "log(e)      = " << log(exp(1)) << endl;
    cout << "log10(1000) = " << log10(1000) << endl;
    cout << "log2(1024)  = " << log2(1024)  << endl;

    // Kisi bhi base ka log:  log_b(x) = log(x) / log(b)
    double x = 81, b = 3;
    cout << "log_3(81)   = " << log(x) / log(b) << endl;

    // Kitne digits?  floor(log10(n)) + 1
    int n = 987654;
    cout << "digits(" << n << ") = " << (int)floor(log10(n)) + 1
         << endl;

    return 0;
}

/*
 *  Output:
 *        exp(1)      = 2.71828
 *        exp2(8)     = 256
 *        log(e)      = 1
 *        log10(1000) = 3
 *        log2(1024)  = 10
 *        log_3(81)   = 4
 *        digits(987654) = 6
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.4 : Trigonometry (degree → radian)                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const double PI = acos(-1.0);      // C++20 se pehle ka pakka tarika

double toRad(double deg) { return deg * PI / 180.0; }
double toDeg(double rad) { return rad * 180.0 / PI; }

int main() {

    cout << fixed << setprecision(4);
    cout << "PI          = " << PI << endl;

    int angles[] = {0, 30, 45, 60, 90};
    for (int a : angles) {
        cout << "deg "    << setw(2) << a
             << " → sin " << sin(toRad(a))
             << "  cos "  << cos(toRad(a)) << endl;
    }

    // Inverse + atan2 (point (−1, 1) ka angle)
    cout << "asin(0.5)   = " << toDeg(asin(0.5)) << " deg" << endl;
    cout << "atan2(1,-1) = " << toDeg(atan2(1, -1)) << " deg" << endl;

    return 0;
}

/*
 *  Output:
 *        PI          = 3.1416
 *        deg  0 → sin 0.0000  cos 1.0000
 *        deg 30 → sin 0.5000  cos 0.8660
 *        deg 45 → sin 0.7071  cos 0.7071
 *        deg 60 → sin 0.8660  cos 0.5000
 *        deg 90 → sin 1.0000  cos 0.0000
 *        asin(0.5)   = 30.0000 deg
 *        atan2(1,-1) = 135.0000 deg
 *
 *  ✔ atan(1/-1) = -45 deg (galat quadrant), atan2 = 135 ✔
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.5 : min, max, clamp, gcd, lcm                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <algorithm>
#include <numeric>
using namespace std;

int main() {

    cout << "min(4, 9)          = " << min(4, 9)            << endl;
    cout << "max(4, 9)          = " << max(4, 9)            << endl;
    cout << "min({7, 2, 5, 1})  = " << min({7, 2, 5, 1})    << endl;
    cout << "max({7, 2, 5, 1})  = " << max({7, 2, 5, 1})    << endl;
    cout << "min<double>(3,2.5) = " << min<double>(3, 2.5)  << endl;

    // clamp → value ko range [0, 100] mein rakho
    int marks[] = {-5, 45, 130};
    for (int m : marks)
        cout << "clamp(" << m << ", 0, 100) = " << clamp(m, 0, 100)
             << endl;

    cout << "gcd(36, 60) = " << gcd(36, 60) << endl;
    cout << "lcm(4, 6)   = " << lcm(4, 6)   << endl;

    return 0;
}

/*
 *  Output:
 *        min(4, 9)          = 4
 *        max(4, 9)          = 9
 *        min({7, 2, 5, 1})  = 1
 *        max({7, 2, 5, 1})  = 7
 *        min<double>(3,2.5) = 2.5
 *        clamp(-5, 0, 100) = 0
 *        clamp(45, 0, 100) = 45
 *        clamp(130, 0, 100) = 100
 *        gcd(36, 60) = 12
 *        lcm(4, 6)   = 12
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.6 : numeric_limits + overflow se bachna                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <limits>
using namespace std;

bool safeAdd(int a, int b, int& out) {
    if (b > 0 && a > numeric_limits<int>::max() - b) return false;
    if (b < 0 && a < numeric_limits<int>::min() - b) return false;
    out = a + b;
    return true;
}

int main() {

    cout << "int max       = " << numeric_limits<int>::max()  << endl;
    cout << "int min       = " << numeric_limits<int>::min()  << endl;
    cout << "ll max        = " << numeric_limits<long long>::max()
         << endl;
    cout << "double eps    = " << numeric_limits<double>::epsilon()
         << endl;
    cout << "double inf    = " << numeric_limits<double>::infinity()
         << endl;

    int r;
    if (safeAdd(2000000000, 2000000000, r)) cout << "sum = " << r;
    else cout << "overflow ho jaata → add nahi kiya";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        int max       = 2147483647
 *        int min       = -2147483648
 *        ll max        = 9223372036854775807
 *        double eps    = 2.22045e-16
 *        double inf    = inf
 *        overflow ho jaata → add nahi kiya
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.7 : std::numbers (C++20) + float compare                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iomanip>
#include <cmath>
#include <numbers>                 // g++ -std=c++20
using namespace std;

bool almostEqual(double a, double b, double eps = 1e-9) {
    return fabs(a - b) < eps;
}

int main() {

    cout << setprecision(10);
    cout << "pi    = " << numbers::pi    << endl;
    cout << "e     = " << numbers::e     << endl;
    cout << "sqrt2 = " << numbers::sqrt2 << endl;

    double a = 0.1 + 0.2;
    cout << boolalpha;
    cout << "\n0.1 + 0.2        = " << setprecision(17) << a << endl;
    cout << "a == 0.3         → " << (a == 0.3)             << endl;
    cout << "almostEqual(a,.3)→ " << almostEqual(a, 0.3)    << endl;

    return 0;
}

/*
 *  Output:
 *        pi    = 3.141592654
 *        e     = 2.718281828
 *        sqrt2 = 1.414213562
 *
 *        0.1 + 0.2        = 0.30000000000000004
 *        a == 0.3         → false
 *        almostEqual(a,.3)→ true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 23.8 : Real-world → quadratic, distance, interest                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

void quadratic(double a, double b, double c) {
    double d = b * b - 4 * a * c;            // discriminant
    cout << a << "x² + " << b << "x + " << c << " → ";
    if (d > 0)
        cout << "roots " << (-b + sqrt(d)) / (2 * a) << ", "
             << (-b - sqrt(d)) / (2 * a) << endl;
    else if (d == 0)
        cout << "ek root " << -b / (2 * a) << endl;
    else
        cout << "complex roots (real nahi)" << endl;
}

int main() {

    quadratic(1, -5, 6);
    quadratic(1, 2, 1);
    quadratic(1, 1, 5);

    // Do points ki doori
    double x1 = 1, y1 = 2, x2 = 4, y2 = 6;
    cout << "distance = " << hypot(x2 - x1, y2 - y1) << endl;

    // Compound interest:  A = P (1 + r/100)^t
    double P = 10000, rate = 8, t = 5;
    cout << fixed << setprecision(2);
    cout << "amount   = " << P * pow(1 + rate / 100, t) << endl;

    return 0;
}

/*
 *  Output:
 *        1x² + -5x + 6 → roots 3, 2
 *        1x² + 2x + 1 → ek root -1
 *        1x² + 1x + 5 → complex roots (real nahi)
 *        distance = 5
 *        amount   = 14693.28
 */
