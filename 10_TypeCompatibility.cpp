/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         TYPE COMPATIBILITY IN C++                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Type Compatibility kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ C++ ek statically typed language hai → har variable ka
 *    type compile time pe hi pata hota hai
 *  ✔ Type Compatibility → rules jo batate hain ki alag alag
 *    types ko ek saath expressions mein kaise use karein
 *  ✔ C++ type compatibility mein C se zyada strict hai
 *  ✔ Agar types compatible nahi → type conversion ya casting karo
 *  ✔ Yeh concept function overloading ko support karta hai
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │              TYPE COMPATIBILITY KE RULES                                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Same type → directly compatible  →  koi conversion nahi
 *  ✔ Compatible types → compiler khud convert kar leta hai
 *  ✔ Incompatible types → manually cast karna padta hai
 *
 *  ┌──────────────────┬───────────────────────────────────────────────────────┐
 *  │  Situation       │  Kya hota hai                                         │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  int + int       │  Direct → koi conversion nahi                         │
 *  │  int + float     │  int → float (implicit conversion)                    │
 *  │  double → int    │  Explicit cast zaroori → data loss                    │
 *  │  int + char      │  char → int (ASCII value use hota hai)                │
 *  └──────────────────┴───────────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              TYPE CONVERSION                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Ek type se doosre type mein convert karna → Type Conversion
 *  ✔ 2 tarah ki hoti hai:
 *
 *       a) Implicit  →  Compiler khud karta hai
 *       b) Explicit  →  User khud karta hai (Type Casting)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   A)  IMPLICIT TYPE CONVERSION                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Automatic type conversion bhi kehte hain
 *  ✔ Compiler khud karta hai → user ko kuch nahi karna
 *  ✔ Lower data type → Higher data type mein convert hota hai
 *  ✔ Data loss nahi hota → isliye safe hota hai
 *
 *  Conversion Order (Lower → Higher):
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   bool → char → short int → int → unsigned int →
 *   long → unsigned long → long long →
 *   float → double → long double
 *
 *   (Jitna dahine → utna bada type)
 *
 *  ┌─────────────────┬──────────────────────────┬─────────────────────────────┐
 *  │  Expression     │  Conversion              │  Result Type                │
 *  ├─────────────────┼──────────────────────────┼─────────────────────────────┤
 *  │  int + char     │  char → int (ASCII)      │  int                        │
 *  │  int + float    │  int  → float            │  float                      │
 *  │  float + double │  float → double          │  double                     │
 *  │  bool + int     │  bool → int (0 ya 1)     │  int                        │
 *  └─────────────────┴──────────────────────────┴─────────────────────────────┘
 *
 *  ⚠ Important Points:
 *  ✔ char ka ASCII value use hota hai  →  'a' = 97, 'A' = 65
 *  ✔ bool → int  →  true = 1, false = 0
 *  ✔ Expression mein largest type tak upgrade → data loss nahi
 *
 *  INTEGER PROMOTION:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ char, short, bool → arithmetic se PEHLE hi int ban jaate hain
 *        char a = 100, b = 100;
 *        auto c = a + b;      // c ka type int, value 200
 *                             // (char mein 200 nahi aata)
 *
 *  ⚠ ASSIGNMENT mein implicit conversion se DATA LOSS ho sakta hai
 *        int x = 3.99;        // x = 3 (sirf warning, error nahi)
 *        char c = 300;        // overflow
 *    Isliye { } use karo → compiler ERROR dega (narrowing):
 *        int x{3.99};         // ✘ error
 *
 *  ⚠ SIGNED + UNSIGNED → signed ko UNSIGNED bana deta hai!
 *        int a = -1;  unsigned b = 1;
 *        a < b   →  FALSE   ( -1 → 4294967295 ban gaya )
 *    size() ke saath int compare karte waqt dhyan (PROGRAM 7)
 *
 *  C++ C se zyada STRICT hai:
 *  ────────────────────────────────────────────────────────────────────────────
 *   CODE                     C            C++
 *   ───────────────────────  ───────────  ────────────────────────
 *   int* p = malloc(4);      ✔ chalta     ✘ cast chahiye (void*)
 *   enum Color c = 2;        ✔ chalta     ✘ error
 *   char* s = "hi";          ✔ chalta     ✘ const char* chahiye
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   B)  EXPLICIT TYPE CONVERSION  (Type Casting)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ User khud manually type convert karta hai → Type Casting
 *  ✔ Zyada tar Higher → Lower ke liye (par kisi bhi direction mein
 *    kar sakte ho, jaise int → double for division)
 *  ✔ Data loss ho sakta hai  ← careful rehna
 *  ✔ Cast TRUNCATE karta hai, round nahi:  (int)3.9 = 3
 *    Rounding chahiye → std::round / ceil / floor (<cmath>)
 *  ✔ 2 tarike hain C++ mein:
 *
 *
 *  WAY 1 → C-Style Cast   (old style)
 *  ────────────────────────────────────────────────────────────────────────────
 *  Syntax:
 *        (data_type) expression ;
 *
 *  Example:
 *        double x = 3.99;
 *        int y = (int) x;    // y = 3  (decimal cut ho gaya)
 *
 *
 *  WAY 2 → C++ Style Cast  (modern, recommended)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ static_cast  →  safe compile-time cast
 *  ✔ C++ mein recommended tarika hai
 *
 *  Syntax:
 *        static_cast<data_type>(expression) ;
 *
 *  Example:
 *        double x = 3.99;
 *        int y = static_cast<int>(x);   // y = 3
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  C++ ke 4 Casting Operators                                              │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌─────────────────────┬────────────────────────────────────────────────────┐
 *  │  Cast Operator      │  Kab Use Karein                                    │
 *  ├─────────────────────┼────────────────────────────────────────────────────┤
 *  │  static_cast<>      │  Normal type conversion (most common)              │
 *  │  dynamic_cast<>     │  Polymorphism / inheritance mein                   │
 *  │  const_cast<>       │  const variable ki const hatana                    │
 *  │  reinterpret_cast<> │  Low-level bit conversion                          │
 *  └─────────────────────┴────────────────────────────────────────────────────┘
 *
 *  ✔ Charon casts ki detail + examples → 40_TypeCasting.cpp
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         IMPLICIT  vs  EXPLICIT  COMPARISON                               │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌───────────────────────┬──────────────────────────────────────────────────┐
 *  │   Implicit            │   Explicit (Type Casting)                        │
 *  ├───────────────────────┼──────────────────────────────────────────────────┤
 *  │ Compiler karta hai    │ User khud karta hai                              │
 *  │ Lower → Higher        │ Higher → Lower                                   │
 *  │ Data loss nahi        │ Data loss ho sakta hai                           │
 *  │ Automatic             │ Manual → (type) ya static_cast<>                 │
 *  │ Safe hota hai         │ Careful rehna zaroori                            │
 *  └───────────────────────┴──────────────────────────────────────────────────┘
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Implicit Type Conversion
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int  x = 10;
    char y = 'a';    // ASCII value = 97

    // char → int  (implicit)  →  10 + 97 = 107
    x = x + y;
    cout << "── Implicit : char → int ──"    << endl;
    cout << "x (int + char) = " << x         << endl;  // 107
    cout << "y (char)       = " << y         << endl;  // a

    // int → float  (implicit)
    float z = x + 1.0;
    cout << "\n── Implicit : int → float ──"  << endl;
    cout << "z (float)      = " << z          << endl;  // 108.0

    // bool → int  (implicit)
    bool flag = true;
    int  val  = flag + 10;
    cout << "\n── Implicit : bool → int ──"   << endl;
    cout << "true + 10      = " << val        << endl;  // 11

    // int → double  (implicit)
    double d = x + 0.5;
    cout << "\n── Implicit : int → double ──" << endl;
    cout << "x + 0.5        = " << d          << endl;  // 107.5

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Explicit Type Conversion
//              (C-Style Cast)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    double a = 9.99;

    // C-Style → (int) a  →  decimal cut ho jaata hai
    int b = (int) a;
    cout << "── C-Style Cast ──"              << endl;
    cout << "double a     = " << a            << endl;  // 9.99
    cout << "int (int)a   = " << b            << endl;  // 9 (data loss)

    // float → int
    float f   = 3.75f;
    int   fi  = (int) f;
    cout << "\nfloat f      = " << f           << endl;  // 3.75
    cout << "int (int)f   = " << fi            << endl;  // 3

    // int → char
    int  num  = 65;
    char ch   = (char) num;
    cout << "\nint 65 → char : " << ch         << endl;  // A (ASCII 65)

    // double division without cast
    int p = 7, q = 2;
    cout << "\n── Division ──"                 << endl;
    cout << "int/int        = " << p/q         << endl;  // 3 (decimal cut)
    cout << "cast to float  = " << (float)p/q  << endl;  // 3.5

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Explicit Type Conversion
//              (C++ Style → static_cast)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    double x = 7.89;

    // static_cast → C++ recommended tarika
    int y = static_cast<int>(x);
    cout << "── static_cast ──"                    << endl;
    cout << "double x            = " << x          << endl;  // 7.89
    cout << "static_cast<int>(x) = " << y          << endl;  // 7

    // int → double  (static_cast)
    int   a = 5, b = 2;
    double result = static_cast<double>(a) / b;
    cout << "\n── int → double division ──"        << endl;
    cout << "5 / 2 (int)         = " << a/b        << endl;  // 2
    cout << "5 / 2 (double cast) = " << result     << endl;  // 2.5

    // char → int  (static_cast)
    char ch  = 'Z';
    int  val = static_cast<int>(ch);
    cout << "\n── char → int ──"                   << endl;
    cout << "char 'Z'            = " << ch         << endl;  // Z
    cout << "ASCII of 'Z'        = " << val        << endl;  // 90

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Data Loss in Type Casting
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // double → int  (data loss)
    double d  = 99.99;
    int    i  = static_cast<int>(d);
    cout << "── Data Loss : double → int ──"       << endl;
    cout << "Original  : " << d                    << endl;  // 99.99
    cout << "After cast: " << i                    << endl;  // 99

    // long long → int  (overflow)
    long long big  = 9999999999;
    int       small = static_cast<int>(big);
    cout << "\n── Overflow : long long → int ──"   << endl;
    cout << "Original  : " << big                  << endl;  // 9999999999
    cout << "After cast: " << small                << endl;  // garbage!

    // float → int  (rounding nahi hota, truncate hota hai)
    float f1 = 3.9f;
    float f2 = 3.1f;
    cout << "\n── Truncation (not rounding) ──"    << endl;
    cout << "3.9 → int : " << static_cast<int>(f1) << endl;  // 3 (4 nahi!)
    cout << "3.1 → int : " << static_cast<int>(f2) << endl;  // 3

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Type Compatibility Example
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int    a = 10;
    float  b = 3.5f;
    double c = 2.2;
    char   d = 'A';   // ASCII = 65
    bool   e = true;  // = 1

    // Sabko ek expression mein → largest type tak upgrade
    double result = a + b + c + d + e;

    cout << "── All Types Combined ──"              << endl;
    cout << "int    a = " << a                      << endl;
    cout << "float  b = " << b                      << endl;
    cout << "double c = " << c                      << endl;
    cout << "char   d = " << d << " (ASCII = 65)"   << endl;
    cout << "bool   e = " << e << " (true = 1)"     << endl;
    cout << "\nResult (double) = "  << result       << endl;
    // 10 + 3.5 + 2.2 + 65 + 1 = 81.7

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Rounding vs truncation (<cmath>)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    double vals[] = {3.2, 3.5, 3.9, -3.5};

    cout << "value   (int)  round  floor  ceil  trunc\n";
    for (double v : vals) {
        cout << v << "\t" << static_cast<int>(v)
             << "\t" << round(v) << "\t" << floor(v)
             << "\t" << ceil(v)  << "\t" << trunc(v) << endl;
    }

    // Round to 2 decimal places
    double price = 49.8765;
    cout << "2 decimal: " << round(price * 100) / 100 << endl;

    return 0;
}

/*
 *  Output:
 *        value   (int)  round  floor  ceil  trunc
 *        3.2     3       3       3       4       3
 *        3.5     3       4       3       4       3
 *        3.9     3       4       3       4       3
 *        -3.5    -3      -4      -4      -3      -3
 *        2 decimal: 49.88
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Integer promotion + signed/unsigned trap
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <type_traits>
using namespace std;

int main() {

    // 1. char + char → int
    char a = 100, b = 100;
    auto c = a + b;
    cout << boolalpha;
    cout << "char + char type int? " << is_same_v<decltype(c), int>
         << ", value = " << c << endl;

    // 2. Signed vs unsigned comparison
    int      neg = -1;
    unsigned one = 1;
    cout << "-1 < 1u ?  " << (neg < static_cast<int>(one))
         << "  (cast ke saath sahi)\n";
    // (neg < one) → false! compiler warning: comparison of
    // integer expressions of different signedness

    // 3. vector.size() unsigned hai
    vector<int> v;                       // khaali
    // ✘ for (int i = 0; i < v.size() - 1; i++)  → size()-1 = huge!
    cout << "v.size() - 1 = " << v.size() - 1 << "  ← wrap hua\n";
    // ✔ Sahi:
    for (size_t i = 0; i + 1 < v.size(); ++i) {}
    cout << "✔ i + 1 < size() likho\n";

    return 0;
}

/*
 *  Output:
 *        char + char type int? true, value = 200
 *        -1 < 1u ?  true  (cast ke saath sahi)
 *        v.size() - 1 = 18446744073709551615  ← wrap hua
 *        ✔ i + 1 < size() likho
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Narrowing → {} se pakdo
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    double d = 9.75;

    int a = d;                   // ⚠ chupchaap 9 (data loss)
    // int b{d};                 ✘ compile ERROR: narrowing
    int c{static_cast<int>(d)};  // ✔ explicit → allowed

    cout << "a = " << a << "  (= se silent loss)\n";
    cout << "c = " << c << "  ({} + cast → saaf intention)\n";

    char ch = 65;                // ✔ constant fit hota hai → ok
    // char bad{300};            ✘ error: 300 char mein nahi aata
    cout << "ch = " << ch << endl;

    return 0;
}

/*
 *  Output:
 *        a = 9  (= se silent loss)
 *        c = 9  ({} + cast → saaf intention)
 *        ch = A
 */
