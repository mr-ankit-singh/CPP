/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               UNDEFINED BEHAVIOUR (UB)  &  COMMON C++ BUGS                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is undefined behaviour?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: UNDEFINED BEHAVIOUR is code that breaks a C++ rule
 *    for which the standard gives NO meaning at all. The program may
 *    do ANYTHING: work fine, print garbage, crash, or break only on
 *    another computer or in a Release build.
 *  ✔ Simple shabdon me: tumne C++ se ek "vaada" toda (jaise array ke
 *    bahar mat jaana). Ab C++ koi zimmedari nahi leta — kuch bhi ho
 *    sakta hai, aur aksar galti TURANT dikhti bhi nahi.
 *
 *  ⚠ The scary part: the compiler ASSUMES UB never happens, and
 *    optimizes based on that. So UB can delete your checks or change
 *    code far away from the bug.
 *
 *        you write                         the optimizer thinks
 *        ──────────────────────────────    ────────────────────────────
 *        int x = INT_MAX;                  "signed overflow is UB, so
 *        if (x + 1 > x) { ... }             x + 1 > x is ALWAYS true"
 *                                          → the check is removed!
 *
 *   KIND                     EASY MEANING                    EXAMPLE
 *   ───────────────────────  ──────────────────────────────  ────────────
 *   undefined behaviour      anything can happen             a[10] in an
 *                            (most dangerous)                int a[5]
 *   unspecified behaviour    one of a few valid results,     order of
 *                            but you don't know which        f(a(), b())
 *   implementation-defined   the compiler chooses AND        sizeof(int)
 *                            writes it in its documents
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   COMMON UB  —  the list to remember                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   #   UB                                     HOW TO AVOID
 *   ──  ─────────────────────────────────────  ──────────────────────────
 *   1   reading an uninitialized variable      always init:  int x{};
 *   2   array index out of range               .at(), check size, span
 *   3   dereferencing nullptr                  check first / use a ref
 *   4   dangling pointer / reference           watch lifetimes, smart ptr
 *   5   use after delete / double delete       unique_ptr
 *   6   signed integer overflow                bigger type, check first
 *   7   integer divide by zero                 check first
 *   8   shift by >= bit width or negative      check the shift amount
 *   9   i = i++ + ++i  (unsequenced change)    one change per statement
 *   10  data race (threads)                    mutex / atomic (file 46)
 *   11  no return in a non-void function       read -Wall warnings
 *   12  changing a real const object           don't const_cast it
 *   13  using an iterator after erase          use erase's return value
 *   14  breaking strict aliasing               memcpy / std::bit_cast
 *   15  dangling string_view / span            keep the owner alive
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOOLS THAT CATCH UB                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TOOL                           CATCHES
 *   ─────────────────────────────  ─────────────────────────────────────
 *   -Wall -Wextra -Wpedantic       many mistakes while compiling
 *   -fsanitize=address  (ASan)     out of bounds, use-after-free, leaks
 *   -fsanitize=undefined (UBSan)   overflow, null, bad shifts
 *   -fsanitize=thread  (TSan)      data races
 *   Valgrind (Linux)               memory errors, leaks
 *   clang-tidy / cppcheck          static analysis (reads the code)
 *   -D_GLIBCXX_DEBUG               bounds checks inside STL containers
 *
 *  ⚠ On MinGW (Windows) sanitizers are limited → try them on WSL /
 *    Linux.
 *  ✔ Habit: debug build me hamesha -Wall -Wextra -g -fsanitize=...
 *
 *  ✔ The programs below show each bug SAFELY: the wrong line is in a
 *    comment (✘), the correct way is in the code (✔).
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.1 : uninitialized variables                                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    // ✘ int sum;  for (...) sum += i;   → starts from a GARBAGE value
    int sum{};                                   // ✔ starts at 0
    for (int i = 1; i <= 5; ++i) sum += i;
    cout << "sum = " << sum << endl;             // sum = 15

    int arr[5]{};                                // ✔ all zeros
    cout << "arr[3] = " << arr[3] << endl;       // arr[3] = 0

    struct Point { int x, y; };
    Point p{};                                   // ✔ x = 0, y = 0
    cout << "p = (" << p.x << ", " << p.y << ")" << endl;   // p = (0, 0)
    return 0;
}
// ✔ A local int is NOT zero automatically — memory me jo purana kachra
//   pada tha wahi milega. -Wall warns: "'sum' is used uninitialized"


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.2 : signed overflow + a safe check                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <climits>
#include <iostream>
using namespace std;

bool safeAdd(int a, int b, int& out) {
    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b))
        return false;                            // it WOULD overflow
    out = a + b;
    return true;
}

int main() {

    // ✘ int x = INT_MAX; x + 1;   → UNDEFINED (signed)
    unsigned u = UINT_MAX;
    cout << "UINT_MAX + 1 = " << u + 1
         << "  (unsigned wraps -> defined)" << endl;

    int r;
    cout << "safeAdd(INT_MAX, 1) ok? "
         << (safeAdd(INT_MAX, 1, r) ? "yes" : "no, overflow") << endl;

    long long big = static_cast<long long>(INT_MAX) + 1;    // ✔ bigger
    cout << "long long    = " << big << endl;

    // ✘ int area = 50000 * 50000;          → overflow (int * int)
    long long area = 50000LL * 50000;       // ✔ LL → long long math
    cout << "50000^2      = " << area << endl;
    return 0;
}
// Output:
//   UINT_MAX + 1 = 0  (unsigned wraps -> defined)
//   safeAdd(INT_MAX, 1) ok? no, overflow
//   long long    = 2147483648
//   50000^2      = 2500000000
/*
 *        unsigned:  ... 4294967294, 4294967295 ──► 0, 1 ...  (defined wrap)
 *        signed  :  ... 2147483646, 2147483647 ──► ???       (UB!)
 *
 *  ✔ Check BEFORE adding (a > INT_MAX - b), never after — overflow ke
 *    baad check karna bekaar, UB to ho chuka
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.3 : iterator invalidation                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6};

    // ✘ WRONG:
    //   for (auto it = v.begin(); it != v.end(); ++it)
    //       if (*it % 2 == 0) v.erase(it);   → 'it' is dead → UB

    // ✔ RIGHT 1: erase returns the NEXT valid iterator
    for (auto it = v.begin(); it != v.end(); ) {
        if (*it % 2 == 0) it = v.erase(it);
        else              ++it;
    }
    for (int x : v) cout << x << " ";
    cout << endl;                                // 1 3 5

    // ✔ RIGHT 2: C++20 erase_if (does it all for you)
    vector<int> w = {1, 2, 3, 4, 5, 6};
    erase_if(w, [](int x) { return x % 2 == 0; });
    for (int x : w) cout << x << " ";
    cout << endl;                                // 1 3 5
    return 0;
}
/*
 *        before erase:  [1][2][3][4]       it ──► [2]
 *        after  erase:  [1][3][4]          elements moved left;
 *                                          old 'it' is INVALID now
 *
 *  ⚠ push_back can also move the whole vector to new memory
 *    (reallocation) → ALL old iterators / pointers / references die
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.4 : unsequenced changes + evaluation order                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int counter = 0;
int nextId() { return ++counter; }

int main() {

    // ✘ int i = 1;  i = i++ + ++i;   → UB: i changed twice with no
    //                                  order between the changes
    int i = 1;
    int a = i++;                                 // ✔ one change per line
    int b = ++i;
    cout << "a = " << a << ", b = " << b << ", i = " << i << endl;
    // a = 1, b = 3, i = 3

    // Function argument order is UNSPECIFIED:
    //   print(nextId(), nextId());   → (1, 2) or (2, 1) — no guarantee
    int x = nextId();                            // ✔ separate lines
    int y = nextId();
    cout << "x = " << x << ", y = " << y << "  (order is fixed)" << endl;
    // x = 1, y = 2  (order is fixed)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.5 : dangling reference / string_view                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
using namespace std;

// ✘ const string& bad() { string s = "temp"; return s; }  → dangling
string good() { return "safe value"; }          // ✔ return by value

int main() {

    cout << good() << endl;                      // safe value

    // ✘ string_view sv = string("temporary");  → the temp dies at ;
    string owner = "owner is alive";
    string_view sv = owner;                      // ✔ owner lives on
    cout << sv << endl;                          // owner is alive

    // ✘ int& first = v[0]; v.push_back(...);   → realloc → dangling
    vector<int> v = {10};
    v.reserve(10);                               // ✔ no realloc later
    int& first = v[0];
    v.push_back(20);
    cout << "first = " << first << endl;         // first = 10
    return 0;
}
/*
 *        DANGLING = pointing to a house that was already demolished
 *
 *        string_view sv ──────► [ "temporary" ]   ← destroyed at ';'
 *                              (memory may now hold anything)
 *
 *  ✔ string_view / span / reference ka MALIK (owner) unse zyada der
 *    zinda rehna chahiye
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.6 : missing return + bad shift                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstdint>
#include <iostream>
using namespace std;

// ✘ int grade(int m) { if (m >= 40) return 1; }   → m < 40 → UB
int grade(int m) {
    if (m >= 40) return 1;
    return 0;                                   // ✔ every path returns
}

uint32_t safeShift(uint32_t v, unsigned n) {
    // ✘ v << 32  → UB (shifting by >= the bit width)
    return n < 32 ? v << n : 0;
}

int main() {
    cout << "grade(30) = " << grade(30) << endl;              // 0
    cout << "safeShift(1, 31) = " << safeShift(1, 31) << endl; // 2147483648
    cout << "safeShift(1, 40) = " << safeShift(1, 40) << endl; // 0
    return 0;
}
// ✔ -Wall warns: "control reaches end of non-void function"


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.7 : floating point surprises (not UB, but bugs)               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {

    double a = 0.1 + 0.2;
    cout << setprecision(17) << "0.1 + 0.2 = " << a << endl;
    cout << boolalpha << "== 0.3 ?   " << (a == 0.3) << endl;
    cout << "almost eq? " << (fabs(a - 0.3) < 1e-9) << endl;

    double z = 0.0;                    // float divide by 0 is NOT UB
    cout << setprecision(6);           // (IEEE rules) → inf / nan
    cout << "1.0 / 0.0 = " << 1.0 / z << endl;
    cout << "0.0 / 0.0 is nan? " << isnan(z / z) << endl;

    float f = 16777216.0f;             // 2^24: float can't store +1 here
    cout << "16777216f + 1 = " << fixed << setprecision(0) << f + 1.0f
         << "  (the +1 was lost)" << endl;
    return 0;
}
// Output:
//   0.1 + 0.2 = 0.30000000000000004
//   == 0.3 ?   false
//   almost eq? true
//   1.0 / 0.0 = inf
//   0.0 / 0.0 is nan? true
//   16777216f + 1 = 16777216  (the +1 was lost)
// ✔ 0.1 binary me exactly store nahi hota (jaise 1/3 = 0.333...) →
//   doubles ko == se mat compare karo, chhota "epsilon" use karo
