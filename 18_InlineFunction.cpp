/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          INLINE FUNCTIONS IN C++                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Inline Function kya hoti hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ inline keyword se declare hoti hai
 *  ✔ Normal function call ke waqt program ek jagah se doosri
 *    jagah jump karta hai → time lagta hai
 *  ✔ Inline function mein compiler function ka code wahi
 *    paste kar deta hai jahan call kiya → jump nahi hota
 *  ✔ Speed fast hoti hai → function call ka overhead khatam
 *  ✔ Chhote aur simple functions ke liye best
 *
 *  Syntax:
 *        inline return_type function_name(parameters) {
 *            // body
 *        }
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         NORMAL FUNCTION  vs  INLINE FUNCTION                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Normal Function kaise kaam karta hai:
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   main()                    add()
 *   ┌──────────────┐          ┌──────────────┐
 *   │  ...         │  call    │  int add()   │
 *   │  add(3,4) ───┼─────────►│  {           │
 *   │  ...      ◄──┼──return──│   return a+b │
 *   │  ...         │          │  }           │
 *   └──────────────┘          └──────────────┘
 *      Jump karta hai → wapas aata hai → overhead hota hai
 *
 *
 *  Inline Function kaise kaam karta hai:
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   main()  (compiler ne yahan paste kar diya)
 *   ┌────────────────────────────┐
 *   │  ...                       │
 *   │  int result = (3 + 4);     │  ← add() ka code yahan aa gaya
 *   │  ...                       │
 *   └────────────────────────────┘
 *      Koi jump nahi → direct execute → fast!
 *
 *
 *  ┌──────────────────────┬───────────────────────────────────────────────────┐
 *  │  Normal Function     │  Inline Function                                  │
 *  ├──────────────────────┼───────────────────────────────────────────────────┤
 *  │ Call pe jump hota    │ Code wahi paste ho jaata hai                      │
 *  │ Return pe wapas aata │ Wapas aane ki zaroorat nahi                       │
 *  │ Stack use hota hai   │ Stack overhead nahi                               │
 *  │ Thoda slow           │ Fast execution                                    │
 *  │ Kam memory use       │ Thodi zyada memory (code repeat)                  │
 *  │ Bade functions best  │ Chhote functions best                             │
 *  └──────────────────────┴───────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   INLINE KA OVERHEAD CONCEPT                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Function call mein kya kya hota hai (overhead):
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Arguments stack pe push kiye jaate hain
 *  ✔ Program counter save hota hai (wapas kahan aana hai)
 *  ✔ Function ke address pe jump hota hai
 *  ✔ Local variables ke liye stack frame banta hai
 *  ✔ Return value save hoti hai
 *  ✔ Stack frame destroy hota hai
 *  ✔ Wapas original jagah jump hota hai
 *
 *  ✔ Inline mein yeh sab nahi hota → directly code run hota hai
 *  ✔ Agar function chhota hai → yeh overhead function se
 *    bada ho sakta hai → isliye inline better hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   INLINE KAB USE KAREIN  ✔                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Function chhota ho  →  1-5 lines
 *  ✔ Baar baar call ho raha ho  →  loops mein
 *  ✔ Simple calculation ho  →  square, max, min, etc.
 *  ✔ Performance critical code ho
 *  ✔ Getter/Setter functions  →  class mein
 *  ✔ Mathematical helper functions
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   INLINE KAB AVOID KAREIN  ⚠                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Function bada ho  →  compiler ignore kar deta hai
 *  ⚠ Loops wale functions  →  for, while, do-while
 *  ⚠ Recursive functions  →  khud ko call karte hain
 *  ⚠ Static variables wale functions
 *  ⚠ Virtual functions  →  runtime pe decide hote hain
 *  ⚠ Switch/complex branching wale functions
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  ⚠ IMPORTANT NOTE                                                        │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ inline sirf ek REQUEST hai compiler ko → guarantee nahi
 *  ✔ Compiler dekh ke decide karta hai → inline karna hai ya nahi
 *  ✔ Compiler kabhi bhi inline ignore kar sakta hai
 *  ✔ Compiler khud bhi bina inline ke chhote functions
 *    inline kar deta hai (automatic inlining)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   INLINE FUNCTION DECLARE KARNE KE TARIKE                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  WAY 1 → Normal inline (function ke bahar)
 *  ────────────────────────────────────────────────────────────────────────────
 *        inline int square(int x) { return x * x; }
 *
 *
 *  WAY 2 → Class ke andar define → automatically inline
 *  ────────────────────────────────────────────────────────────────────────────
 *        class Circle {
 *            float radius;
 *            public:
 *                // Class ke andar define → automatically inline!
 *                float getRadius() { return radius; }
 *        };
 *
 *
 *  WAY 3 → Class ke bahar inline define karna
 *  ────────────────────────────────────────────────────────────────────────────
 *        class Circle {
 *            float radius;
 *            public:
 *                float getArea();  // sirf declaration
 *        };
 *
 *        // inline keyword lagao bahar bhi
 *        inline float Circle::getArea() {
 *            return 3.14f * radius * radius;
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   INLINE vs MACRO  (#define)                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Macro bhi code paste karta hai → lekin bahut differences
 *
 *  ┌─────────────────────────┬────────────────────────────────────────────────┐
 *  │   Macro (#define)       │   Inline Function                              │
 *  ├─────────────────────────┼────────────────────────────────────────────────┤
 *  │ Pre-processor karta hai │ Compiler karta hai                             │
 *  │ Type check nahi hota    │ Type check hota hai ✔                          │
 *  │ Debugging mushkil       │ Debugging easy                                 │
 *  │ Side effects ho sakte   │ Side effects nahi                              │
 *  │ Scope follow nahi karta │ Scope follow karta hai ✔                       │
 *  │ Sirf text replace       │ Real function features milte                   │
 *  └─────────────────────────┴────────────────────────────────────────────────┘
 *
 *  Macro ka side effect example:
 *        #define SQUARE(x) x*x
 *        SQUARE(3+2)  →  3+2*3+2  =  11  ← GALAT! (25 chahiye tha)
 *
 *        inline int square(int x) { return x*x; }
 *        square(3+2)  →  square(5) = 25  ← SAHI! ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   MODERN MEANING OF inline  (ODR)                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Aaj ke compilers khud decide karte hain kya inline karna hai
 *    (-O2 par chhote functions apne aap inline ho jaate hain,
 *    inline keyword ho ya na ho)
 *  ✔ inline keyword ka ASLI kaam ab ye hai:
 *        "Is function ki definition kai .cpp files mein aa sakti
 *         hai, linker error mat do" → ODR (One Definition Rule)
 *        ki chhoot
 *  ✔ Isliye header file mein function body likhni ho → inline
 *    lagao, warna "multiple definition" linker error
 *
 *        // math.h
 *        inline int square(int x) { return x * x; }   // ✔ safe
 *
 *  ✔ Ye sab apne aap inline hote hain:
 *        class ke andar define kiye functions, constexpr functions,
 *        templates, = default functions
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   inline VARIABLES  (C++17)                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        // config.h
 *        inline int maxUsers = 100;      // header mein global ✔
 *        struct App { static inline int count = 0; };
 *
 *  ✔ Pehle extern + alag .cpp mein definition likhni padti thi
 *  ✔ static member ko class ke andar hi initialize kar sakte ho
 *
 *
 *  Force / rok (compiler-specific, rare):
 *        __attribute__((always_inline))  (GCC/Clang)
 *        __forceinline                   (MSVC)
 *        __attribute__((noinline))       → inline mat karo
 *
 *  ✔ Inline ho raha hai ya nahi dekhna → godbolt.org par -O2 ke
 *    saath assembly dekho
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Basic Inline Functions
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Basic mathematical inline functions
inline int    square   (int x)         { return x * x;            }
inline int    cube     (int x)         { return x * x * x;        }
inline int    maxVal   (int a, int b)  { return (a > b) ? a : b;  }
inline int    minVal   (int a, int b)  { return (a < b) ? a : b;  }
inline int    absVal   (int x)         { return (x < 0) ? -x : x; }
inline bool   isEven   (int x)         { return x % 2 == 0;       }
inline bool   isOdd    (int x)         { return x % 2 != 0;       }
inline double celToFah (double c)      { return (c * 9.0/5) + 32; }
inline double fahToCel (double f)      { return (f - 32) * 5.0/9; }

int main() {

    cout << "── Mathematical Inline ──"                 << endl;
    cout << "square(7)         = " << square(7)         << endl;  // 49
    cout << "cube(4)           = " << cube(4)           << endl;  // 64
    cout << "maxVal(15, 9)     = " << maxVal(15, 9)     << endl;  // 15
    cout << "minVal(15, 9)     = " << minVal(15, 9)     << endl;  // 9
    cout << "absVal(-42)       = " << absVal(-42)       << endl;  // 42
    cout << "isEven(8)         = " << isEven(8)         << endl;  // 1
    cout << "isOdd(7)          = " << isOdd(7)          << endl;  // 1

    cout << "\n── Temperature Conversion ──"            << endl;
    cout << "100°C → F         = " << celToFah(100)     << endl;  // 212
    cout << "32°F  → C         = " << fahToCel(32)      << endl;  // 0
    cout << "98.6°F → C        = " << fahToCel(98.6)    << endl;  // 37

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Inline vs Normal Function
//              Performance Difference
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <ctime>
using namespace std;

// Normal function → call overhead hoga
int normalSquare(int x) {
    return x * x;
}

// Inline function → no call overhead
inline int inlineSquare(int x) {
    return x * x;
}

int main() {

    long long sum1 = 0, sum2 = 0;
    int LIMIT = 100000000;   // 10 crore times

    // Normal function time
    clock_t start1 = clock();
    for (int i = 0; i < LIMIT; i++) {
        sum1 += normalSquare(i);
    }
    clock_t end1   = clock();
    double time1   = double(end1 - start1) / CLOCKS_PER_SEC;

    // Inline function time
    clock_t start2 = clock();
    for (int i = 0; i < LIMIT; i++) {
        sum2 += inlineSquare(i);
    }
    clock_t end2   = clock();
    double time2   = double(end2 - start2) / CLOCKS_PER_SEC;

    cout << "── Performance Comparison ──"               << endl;
    cout << "Normal Function  time : " << time1 << "s"  << endl;
    cout << "Inline Function  time : " << time2 << "s"  << endl;
    cout << "(Inline typically faster for simple ops)"   << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Inline in Class
//              (Auto inline + explicit inline)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

class Student {

    private:
        string name;
        int    marks;
        int    age;

    public:

        // Constructor
        Student(string n, int m, int a) {
            name  = n;
            marks = m;
            age   = a;
        }

        // Class ke andar define → automatically inline!
        string getName()  { return name;  }
        int    getMarks() { return marks; }
        int    getAge()   { return age;   }

        // Setter → auto inline
        void setMarks(int m) { marks = m; }

        // Computed → auto inline
        bool  isPassed()  { return marks >= 40;       }
        char  getGrade();  // bahar define karenge
        float getPercent();
};

// Class ke bahar → inline keyword zaroori
inline char Student::getGrade() {
    if      (marks >= 90) return 'A';
    else if (marks >= 75) return 'B';
    else if (marks >= 60) return 'C';
    else if (marks >= 40) return 'D';
    else                  return 'F';
}

inline float Student::getPercent() {
    return (marks / 100.0f) * 100;
}

int main() {

    Student s1("Dev", 92, 20);
    Student s2("Nandini", 55, 19);
    Student s3("Shivani",  35, 21);

    cout << "── Student 1 ──"                              << endl;
    cout << "Name    : " << s1.getName()                   << endl;
    cout << "Marks   : " << s1.getMarks()                  << endl;
    cout << "Grade   : " << s1.getGrade()                  << endl;
    cout << "Percent : " << s1.getPercent()    << "%"      << endl;
    cout << "Passed  : " << (s1.isPassed() ? "Yes" : "No") << endl;

    cout << "\n── Student 2 ──"                            << endl;
    cout << "Name    : " << s2.getName()                   << endl;
    cout << "Grade   : " << s2.getGrade()                  << endl;
    cout << "Passed  : " << (s2.isPassed() ? "Yes" : "No") << endl;

    cout << "\n── Student 3 ──"                            << endl;
    cout << "Name    : " << s3.getName()                   << endl;
    cout << "Grade   : " << s3.getGrade()                  << endl;
    cout << "Passed  : " << (s3.isPassed() ? "Yes" : "No") << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Inline vs Macro
//              Side Effect Difference
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Macro → text replacement → side effects possible
#define MACRO_SQUARE(x)  x * x
#define MACRO_MAX(a, b)  a > b ? a : b

// Inline → safe → type check → no side effects
inline int inlSquare(int x)         { return x * x;           }
inline int inlMax   (int a, int b)  { return a > b ? a : b;   }

int main() {

    cout << "── Macro vs Inline ──"                             << endl;

    // Side effect → MACRO
    int val = 3;

    // MACRO_SQUARE(3+2) → 3+2*3+2 = 3+6+2 = 11 (GALAT!)
    cout << "MACRO_SQUARE(3+2)    = " << MACRO_SQUARE(3+2)     << endl;

    // Inline → square(5) = 25 (SAHI!)
    cout << "inlSquare(3+2)       = " << inlSquare(3+2)        << endl;

    // Macro side effect with ++
    int a = 5;
    // MACRO_SQUARE(a++) → a++ * a++ → 5*6 = 30, a=7 (2 baar increment!)
    cout << "\nBefore a++ : a = "     << a                     << endl;
    cout << "MACRO_SQUARE(a++)    = " << MACRO_SQUARE(a++)     << endl;
    cout << "After  a++ : a = "       << a  << " (2 baar hua!)"<< endl;

    int b = 5;
    cout << "\nBefore b++ : b = "     << b                     << endl;
    cout << "inlSquare(b++)       = " << inlSquare(b++)        << endl;
    cout << "After  b++ : b = "       << b  << " (1 baar hua)" << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Inline with Templates
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Template + Inline → generic aur fast dono
template <typename T>
inline T square(T x)        { return x * x;            }

template <typename T>
inline T maxVal(T a, T b)   { return (a > b) ? a : b;  }

template <typename T>
inline T minVal(T a, T b)   { return (a < b) ? a : b;  }

template <typename T>
inline T clamp(T val, T lo, T hi) {
    return (val < lo) ? lo : (val > hi) ? hi : val;
}

template <typename T>
inline T lerp(T a, T b, float t) {
    return a + t * (b - a);    // linear interpolation
}

int main() {

    // int ke saath
    cout << "── Template Inline (int) ──"                    << endl;
    cout << "square(8)           = " << square(8)            << endl;  // 64
    cout << "maxVal(10, 25)      = " << maxVal(10, 25)       << endl;  // 25
    cout << "minVal(10, 25)      = " << minVal(10, 25)       << endl;  // 10

    // double ke saath
    cout << "\n── Template Inline (double) ──"               << endl;
    cout << "square(3.14)        = " << square(3.14)         << endl;
    cout << "maxVal(2.5, 7.8)    = " << maxVal(2.5, 7.8)     << endl;

    // clamp → value ko range mein rakho
    cout << "\n── Clamp Function ──"                         << endl;
    cout << "clamp(15, 0, 10)    = " << clamp(15, 0, 10)    << endl;  // 10
    cout << "clamp(-5, 0, 10)    = " << clamp(-5, 0, 10)    << endl;  // 0
    cout << "clamp(7,  0, 10)    = " << clamp(7,  0, 10)    << endl;  // 7

    // lerp → 2 values ke beech interpolate karo
    cout << "\n── Linear Interpolation ──"                   << endl;
    cout << "lerp(0,100, 0.0f)   = " << lerp(0,100,0.0f)    << endl;  // 0
    cout << "lerp(0,100, 0.5f)   = " << lerp(0,100,0.5f)    << endl;  // 50
    cout << "lerp(0,100, 1.0f)   = " << lerp(0,100,1.0f)    << endl;  // 100

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Inline → Real World Use Cases
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

// ── Validation Functions ──
inline bool isValidAge    (int age)  { return age >= 0 && age <= 150;   }
inline bool isValidMarks  (int m)    { return m >= 0 && m <= 100;       }
inline bool isValidPercent(float p)  { return p >= 0.0f && p <= 100.0f; }
inline bool isLeapYear    (int year)       {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// ── Conversion Functions ──
inline double kmToMiles  (double km)      { return km * 0.621371;              }
inline double milesToKm  (double miles)   { return miles * 1.60934;            }
inline double kgToPounds (double kg)      { return kg * 2.20462;               }
inline double poundsToKg (double pounds)  { return pounds / 2.20462;           }
inline long   rupeeToUSD (long rupees)    { return rupees / 84;                }

// ── Bit Manipulation ──
inline bool  getBit  (int num, int pos)   { return (num >> pos) & 1;           }
inline int   setBit  (int num, int pos)   { return num | (1 << pos);           }
inline int   clearBit(int num, int pos)   { return num & ~(1 << pos);          }
inline int   toggleBit(int num, int pos)  { return num ^ (1 << pos);           }

int main() {

    cout << "── Validation Functions ──"                       << endl;
    cout << "isValidAge(25)      = " << isValidAge(25)         << endl;  // 1
    cout << "isValidAge(-5)      = " << isValidAge(-5)         << endl;  // 0
    cout << "isValidMarks(101)   = " << isValidMarks(101)      << endl;  // 0
    cout << "isLeapYear(2024)    = " << isLeapYear(2024)       << endl;  // 1
    cout << "isLeapYear(2023)    = " << isLeapYear(2023)       << endl;  // 0

    cout << "\n── Conversion Functions ──"                     << endl;
    cout << "100 km → miles      = " << kmToMiles(100)         << endl;
    cout << "62 miles → km       = " << milesToKm(62)          << endl;
    cout << "70 kg → pounds      = " << kgToPounds(70)         << endl;
    cout << "10000 ₹ → USD       = " << rupeeToUSD(10000)      << endl;

    cout << "\n── Bit Manipulation ──"                         << endl;
    int num = 0b1010;    // 10 in binary
    cout << "num = 10 (1010 in binary)"                        << endl;
    cout << "getBit(10, 1)       = " << getBit(num, 1)         << endl;  // 1
    cout << "getBit(10, 0)       = " << getBit(num, 0)         << endl;  // 0
    cout << "setBit(10, 0)       = " << setBit(num, 0)         << endl;  // 11
    cout << "clearBit(10, 1)     = " << clearBit(num, 1)       << endl;  // 8
    cout << "toggleBit(10, 0)    = " << toggleBit(num, 0)      << endl;  // 11

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : constexpr vs inline
//              (Modern C++ Comparison)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// inline → runtime pe fast execution
inline int inlineFactorial(int n) {
    if (n <= 1) return 1;
    return n * inlineFactorial(n - 1);
}

// constexpr → compile time pe hi calculate ho jaata hai ← faster!
constexpr int constexprSquare(int x) {
    return x * x;
}

constexpr int constexprMax(int a, int b) {
    return a > b ? a : b;
}

// constexpr + inline dono → best of both
inline constexpr double circleArea(double r) {
    return 3.14159265358979 * r * r;
}

int main() {

    // constexpr → value compile time pe already ready hai
    constexpr int sq  = constexprSquare(10);  // compile time = 100
    constexpr int mx  = constexprMax(15, 8);  // compile time = 15

    cout << "── constexpr (compile time) ──"                   << endl;
    cout << "constexprSquare(10) = " << sq                     << endl;  // 100
    cout << "constexprMax(15,8)  = " << mx                     << endl;  // 15

    cout << "\n── inline (runtime) ──"                         << endl;
    cout << "inlineFactorial(6)  = " << inlineFactorial(6)     << endl;  // 720

    cout << "\n── inline constexpr ──"                         << endl;
    cout << "circleArea(5.0)     = " << circleArea(5.0)        << endl;
    cout << "circleArea(7.5)     = " << circleArea(7.5)        << endl;

    // ┌───────────────────────────────────────────────────────────────────────┐
    // │  inline     → Runtime pe paste hota hai                               │
    // │  constexpr  → Compile time pe calculate hota hai                      │
    // │  Dono saath → Compile + Runtime dono pe optimize                      │
    // └───────────────────────────────────────────────────────────────────────┘

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : inline variables (C++17) + static inline member
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

// Real project mein ye "config.h" header mein hota
inline int    maxUsers = 100;
inline string appName  = "LearnCpp";

class Counter {
public:
    static inline int created = 0;     // class ke andar hi init ✔
    Counter() { ++created; }
};

inline int square(int x) { return x * x; }   // header-safe function

int main() {

    cout << appName << " max users: " << maxUsers << endl;

    Counter a, b, c;
    cout << "Counter::created = " << Counter::created << endl;

    cout << "square(9) = " << square(9) << endl;
    return 0;
}

/*
 *  Output:
 *        LearnCpp max users: 100
 *        Counter::created = 3
 *        square(9) = 81
 *
 *  ✔ C++17 se pehle static member ke liye class ke bahar
 *    "int Counter::created = 0;" alag .cpp mein likhna padta tha
 */
