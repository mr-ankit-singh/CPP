/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               UNDEFINED BEHAVIOUR (UB)  &  COMMON C++ BUGS                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Undefined Behaviour kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Aisa code jiska result C++ standard DEFINE nahi karta
 *  ✔ Kuch bhi ho sakta hai:
 *        sahi chal jaaye, galat answer, crash, ya sirf
 *        Release build mein toote, ya dusre computer par
 *  ⚠ Compiler maan ke chalta hai ki UB kabhi nahi hoga →
 *    optimization ke waqt tumhara code "gayab" bhi kar sakta hai
 *
 *   TYPE                    MATLAB
 *   ──────────────────────  ──────────────────────────────────
 *   Undefined behaviour     kuch bhi (sabse khatarnak)
 *   Unspecified behaviour   kai valid options, koi bhi chuna
 *                           jaaye (jaise argument evaluation
 *                           order)
 *   Implementation-defined  compiler document karta hai
 *                           (jaise sizeof(int))
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   COMMON UB LIST                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   #   UB                                   BACHAV
 *   ──  ───────────────────────────────────  ──────────────────────
 *   1   Uninitialized variable padhna        hamesha init: int x{};
 *   2   Array out-of-bounds                  .at(), size check, span
 *   3   nullptr dereference                  check / reference use
 *   4   Dangling pointer / reference         smart ptr, lifetime
 *   5   delete ke baad use / double delete   unique_ptr
 *   6   Signed integer overflow              bada type, check pehle
 *   7   Divide by zero                       check pehle
 *   8   Shift ≥ bit width, negative shift    unsigned + range check
 *   9   i = i++ + ++i (unsequenced)          ek line ek kaam
 *   10  Data race (threads)                  mutex / atomic
 *   11  Function se value return na karna    -Wall warning padho
 *   12  const object badalna (const_cast)    mat karo
 *   13  Invalid iterator use (erase ke baad) erase ka return lo
 *   14  Strict aliasing todna                memcpy / bit_cast
 *   15  string_view / span dangling          owner zinda rakho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   UB PAKADNE KE TOOLS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TOOL                          PAKADTA HAI
 *   ────────────────────────────  ──────────────────────────────
 *   -Wall -Wextra -Wpedantic      bahut saari galtiyan compile par
 *   -fsanitize=address (ASan)     out-of-bounds, use-after-free,
 *                                 leaks
 *   -fsanitize=undefined (UBSan)  overflow, null, shift, alignment
 *   -fsanitize=thread (TSan)      data races
 *   Valgrind (Linux)              memory errors, leaks
 *   clang-tidy / cppcheck         static analysis
 *   -D_GLIBCXX_DEBUG              STL containers bounds check
 *
 *  ⚠ MinGW (Windows) par sanitizers limited hain → WSL / Linux
 *    par try karo
 *
 *  Is file ke programs UB ko SAFE tarike se dikhate hain
 *  (galat line comment mein, sahi tarika code mein).
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.1 : Uninitialized variable                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    // ✘ int sum;  for (...) sum += i;   → garbage se shuru
    int sum{};                                   // ✔ 0
    for (int i = 1; i <= 5; ++i) sum += i;
    cout << "sum = " << sum << endl;

    int arr[5]{};                                // ✔ sab 0
    cout << "arr[3] = " << arr[3] << endl;

    struct Point { int x, y; };
    Point p{};                                   // ✔ x=0, y=0
    cout << "p = (" << p.x << ", " << p.y << ")\n";
    return 0;
}

/*
 *  Output:
 *        sum = 15
 *        arr[3] = 0
 *        p = (0, 0)
 *
 *  ✔ -Wall: "'sum' is used uninitialized" warning deta hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.2 : Signed overflow + safe check                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <climits>
#include <cstdint>
using namespace std;

bool safeAdd(int a, int b, int& out) {
    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b))
        return false;                            // overflow hota
    out = a + b;
    return true;
}

int main() {

    // ✘ int x = INT_MAX; x + 1;   → UNDEFINED (signed)
    unsigned u = UINT_MAX;
    cout << "UINT_MAX + 1 = " << u + 1 << "  (unsigned wrap → defined)\n";

    int r;
    cout << "safeAdd(INT_MAX, 1) ok? "
         << (safeAdd(INT_MAX, 1, r) ? "haan" : "nahi, overflow") << endl;

    // ✔ Bada type use karo
    long long big = static_cast<long long>(INT_MAX) + 1;
    cout << "long long    = " << big << endl;

    // ✘ int area = 50000 * 50000;  → overflow
    long long area = 50000LL * 50000;
    cout << "50000²       = " << area << endl;
    return 0;
}

/*
 *  Output:
 *        UINT_MAX + 1 = 0  (unsigned wrap → defined)
 *        safeAdd(INT_MAX, 1) ok? nahi, overflow
 *        long long    = 2147483648
 *        50000²       = 2500000000
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.3 : Iterator invalidation                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4, 5, 6};

    // ✘ GALAT:
    //   for (auto it = v.begin(); it != v.end(); ++it)
    //       if (*it % 2 == 0) v.erase(it);   → it invalid → UB

    // ✔ SAHI 1: erase ka return value lo
    for (auto it = v.begin(); it != v.end(); ) {
        if (*it % 2 == 0) it = v.erase(it);
        else              ++it;
    }
    for (int x : v) cout << x << " ";
    cout << endl;

    // ✔ SAHI 2: erase-remove idiom / C++20 erase_if
    vector<int> w = {1, 2, 3, 4, 5, 6};
    erase_if(w, [](int x) { return x % 2 == 0; });
    for (int x : w) cout << x << " ";
    cout << endl;

    // ⚠ push_back ke baad purane pointers/references bhi invalid
    //   ho sakte hain (reallocation)
    return 0;
}

/*
 *  Output:
 *        1 3 5
 *        1 3 5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.4 : Unsequenced + evaluation order                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int counter = 0;
int next() { return ++counter; }

int main() {

    // ✘ int i = 1;  i = i++ + ++i;   → UB (ek hi variable do baar
    //   bina sequence ke badla)
    int i = 1;
    int a = i++;                                 // ✔ alag lines
    int b = ++i;
    cout << "a = " << a << ", b = " << b << ", i = " << i << endl;

    // Function arguments ka order UNSPECIFIED hai:
    //   print(next(), next());  → (1,2) ya (2,1) — koi guarantee nahi
    int x = next();
    int y = next();
    cout << "x = " << x << ", y = " << y << "  (order pakka)\n";
    return 0;
}

/*
 *  Output:
 *        a = 1, b = 3, i = 3
 *        x = 1, y = 2  (order pakka)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.5 : Dangling reference / string_view                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
using namespace std;

// ✘ const string& bad() { string s = "temp"; return s; }  → dangling
string good() { return "safe value"; }          // ✔ by value

int main() {

    cout << good() << endl;

    // ✘ string_view sv = string("temporary");  → temp turant mara
    string owner = "owner zinda hai";
    string_view sv = owner;                      // ✔ owner zinda
    cout << sv << endl;

    // ✘ int& first = v[0]; v.push_back(...);  → realloc → dangling
    vector<int> v = {10};
    v.reserve(10);                               // ✔ realloc nahi hoga
    int& first = v[0];
    v.push_back(20);
    cout << "first = " << first << endl;
    return 0;
}

/*
 *  Output:
 *        safe value
 *        owner zinda hai
 *        first = 10
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.6 : Missing return + shift UB                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstdint>
using namespace std;

// ✘ int grade(int m) { if (m >= 40) return 1; }   → m < 40 par UB
int grade(int m) {
    if (m >= 40) return 1;
    return 0;                                   // ✔ har path return
}

uint32_t safeShift(uint32_t v, unsigned n) {
    // ✘ v << 32  → UB (shift ≥ width)
    return n < 32 ? v << n : 0;
}

int main() {
    cout << "grade(30) = " << grade(30) << endl;
    cout << "safeShift(1, 31) = " << safeShift(1, 31) << endl;
    cout << "safeShift(1, 40) = " << safeShift(1, 40) << endl;
    return 0;
}

/*
 *  Output:
 *        grade(30) = 0
 *        safeShift(1, 31) = 2147483648
 *        safeShift(1, 40) = 0
 *
 *  ✔ -Wall: "control reaches end of non-void function"
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 52.7 : Floating point surprises (UB nahi, par bug)               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>
using namespace std;

int main() {

    double a = 0.1 + 0.2;
    cout << setprecision(17) << "0.1 + 0.2 = " << a << endl;
    cout << boolalpha << "== 0.3 ?   " << (a == 0.3) << endl;
    cout << "almost eq? " << (fabs(a - 0.3) < 1e-9) << endl;

    // Float mein divide by zero UB nahi (IEEE): inf / nan
    double z = 0.0;
    cout << setprecision(6);
    cout << "1.0 / 0.0 = " << 1.0 / z << endl;
    cout << "0.0 / 0.0 = " << z / z << "  (isnan: " << isnan(z / z)
         << ")\n";

    // Bade + chhote number → precision loss
    float f = 16777216.0f;
    cout << "16777216f + 1 = " << fixed << setprecision(0) << f + 1.0f
         << "  (float mein 1 kho gaya)\n";
    return 0;
}

/*
 *  Output:
 *        0.1 + 0.2 = 0.30000000000000004
 *        == 0.3 ?   false
 *        almost eq? true
 *        1.0 / 0.0 = inf
 *        0.0 / 0.0 = nan  (isnan: true)    (-nan bhi dikh sakta)
 *        16777216f + 1 = 16777216  (float mein 1 kho gaya)
 */
