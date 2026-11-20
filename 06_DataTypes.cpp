/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             DATA TYPES IN C++                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Data Type kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Data type batata hai ki variable mein kis type ka
 *    data store hoga aur kitni memory lagegi
 *  ✔ Compiler ko pata chalta hai ki variable ke saath
 *    kya operations kar sakte hain
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                       CLASSIFICATION OF DATA TYPES                       │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *                        DATA TYPES
 *                            │
 *          ┌─────────────────┼──────────────────┐
 *          │                 │                  │
 *     a) Built-In       b) User-Defined      c) Derived
 *          │                 │                  │
 *    ┌─────┴──────┐    ┌─────┴──────┐     ┌────┴──────┐
 *    │ int        │    │ Structure  │     │ Array     │
 *    │ char       │    │ Union      │     │ Function  │
 *    │ float      │    │ Class      │     │ Pointer   │
 *    │ double     │    │ Enum       │     │ Reference │
 *    │ void       │    └────────────┘     └───────────┘
 *    └────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   A)  BUILT-IN (PRE-DEFINED) DATA TYPES                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Modern 64-bit compiler (g++ / MSVC) par sizes:
 *
 *  ┌────────────────┬─────────┬───────────────────────────────────────────────┐
 *  │  Data Type     │  Memory │  Range                                        │
 *  ├────────────────┼─────────┼───────────────────────────────────────────────┤
 *  │  short         │  2 byte │  -32,768  to  32,767                          │
 *  │  int           │  4 byte │  -2,147,483,648 to 2,147,483,647              │
 *  │  long          │  4 / 8  │  Windows 4 byte, Linux 8 byte                 │
 *  │  long long     │  8 byte │  -9.2 × 10^18  to  9.2 × 10^18                │
 *  │  unsigned int  │  4 byte │  0  to  4,294,967,295                         │
 *  ├────────────────┼─────────┼───────────────────────────────────────────────┤
 *  │  char          │  1 byte │  -128  to  127                                │
 *  │  unsigned char │  1 byte │  0  to  255                                   │
 *  │  wchar_t       │  2 / 4  │  wide character (Windows 2 byte)              │
 *  ├────────────────┼─────────┼───────────────────────────────────────────────┤
 *  │  float         │  4 byte │  ±3.4E+38   (6-7 digit precision)             │
 *  │  double        │  8 byte │  ±1.7E+308  (15-16 digit)                     │
 *  │  long double   │ 8/12/16 │  compiler par depend                          │
 *  ├────────────────┼─────────┼───────────────────────────────────────────────┤
 *  │  bool          │  1 byte │  true (1)  or  false (0)                      │
 *  │  void          │  -      │  koi value nahi (return type)                 │
 *  └────────────────┴─────────┴───────────────────────────────────────────────┘
 *
 *  ⚠ Purani books (Turbo C, 16-bit) mein int = 2 byte likha hota
 *    hai. Aaj ke compilers par int = 4 byte hai.
 *  ✔ C++ sirf MINIMUM guarantee deta hai:
 *        char = 1  ≤  short ≥ 2  ≤  int ≥ 2  ≤  long ≥ 4
 *        ≤  long long ≥ 8   (bytes)
 *  ✔ Apne system par check:  sizeof(type)  (PROGRAM 6)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  1) void                                                                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Koi value store nahi hoti → "empty type"
 *  ✔ 2 jagah use hota hai:
 *
 *     a) Function return type → jab function kuch return na kare
 *             void printHello() { cout << "Hello"; }
 *
 *     b) Empty argument list → function mein koi parameter na ho
 *             int getValue(void) { return 5; }
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  2) int  (Integer)                                                       │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Whole numbers store karta hai (bina decimal ke)
 *  ✔ Memory : 4 byte (32 bit)  ← modern compilers
 *  ✔ Range  : -2,147,483,648 to 2,147,483,647
 *
 *  Types of Integer (MODIFIERS: short, long, signed, unsigned):
 *  ────────────────────────────────────────────────────────────────────────────
 *   short int      → Chhoti range → 2 bytes
 *   int            → Normal       → 4 bytes
 *   long int       → 4 (Windows) / 8 (Linux) bytes
 *   long long int  → Sabse badi   → 8 bytes  (C++11)
 *   signed int     → +/- dono     → Default hota hai
 *   unsigned int   → Sirf +ve     → 0 to 4,294,967,295
 *
 *  ✔ "int" likhna optional:  short = short int,
 *                            unsigned = unsigned int
 *
 *  Fixed-width types (<cstdint>) → har system par SAME size:
 *  ────────────────────────────────────────────────────────────────────────────
 *   int8_t / uint8_t     → 1 byte
 *   int16_t / uint16_t   → 2 byte
 *   int32_t / uint32_t   → 4 byte
 *   int64_t / uint64_t   → 8 byte
 *  ✔ File formats, networking, embedded mein inhi ko use karo
 *
 *  Integer literals (number likhne ke tarike):
 *  ────────────────────────────────────────────────────────────────────────────
 *   42        → decimal          052   → octal (0 se shuru!)
 *   0x2A      → hexadecimal      0b101010 → binary (C++14)
 *   1'000'000 → digit separator (C++14)
 *   42u  → unsigned   42L → long   42LL → long long
 *   42ULL → unsigned long long
 *
 *  ⚠ Range ke bahar gaye → OVERFLOW
 *        unsigned → wrap around (defined)
 *        signed   → UNDEFINED BEHAVIOUR (52 file)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  3) char  (Character)                                                    │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Single character store karta hai
 *  ✔ Single quotes mein likha jaata hai → 'A', 'z', '5'
 *  ✔ Memory : 1 byte (8 bit)
 *  ✔ Range  : -128 to 127
 *  ✔ Andar se ASCII value store hoti hai
 *     → 'A' ka ASCII = 65, 'a' = 97, '0' = 48
 *
 *   signed char    → -128 to 127
 *   unsigned char  →  0   to 255
 *
 *  Character types (Unicode ke liye):
 *  ────────────────────────────────────────────────────────────────────────────
 *   char      'A'     → 1 byte  (ASCII / UTF-8 ka ek byte)
 *   wchar_t   L'A'    → 2 byte (Windows) / 4 byte (Linux)
 *   char8_t   u8'A'   → 1 byte  UTF-8   (C++20)
 *   char16_t  u'A'    → 2 byte  UTF-16  (C++11)
 *   char32_t  U'A'    → 4 byte  UTF-32  (C++11)
 *
 *  Escape sequences:
 *   '\n' newline   '\t' tab   '\\' backslash   '\'' quote
 *   '\0' null      '\x41' hex ('A')   '\101' octal ('A')
 *
 *  ✔ char + number → int ban jaata hai:  'A' + 1 = 66
 *    wapas char chahiye → char('A' + 1) = 'B'
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  4) float  &  double  (Floating Point)                                   │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Decimal numbers store karte hain
 *
 *   float       → 4 byte     → 6-7  digits precision
 *   double      → 8 byte     → 15-16 digits precision  ← default
 *   long double → 8-16 byte  → 18-19 digits (compiler par depend)
 *
 *  ✔ Jab accuracy chahiye → double use karo
 *  ✔ float ke end mein 'f' lagaate hain → 3.14f
 *    (bina f ke 3.14 → double hota hai)
 *  ✔ long double ke liye 'L' → 3.14L
 *  ✔ Scientific notation:  1.5e3 = 1500,   2e-4 = 0.0002
 *  ⚠ Floating point EXACT nahi hota:
 *        0.1 + 0.2  →  0.30000000000000004
 *    isliye == se compare mat karo (PROGRAM 9)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  5) bool  (Boolean)                                                      │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Sirf 2 values → true (1)  ya  false (0)
 *  ✔ Memory : 1 byte
 *  ✔ Conditions aur loops mein use hota hai
 *  ✔ Koi bhi number → bool:  0 = false, baaki sab = true
 *  ✔ cout << true  →  1 print hota hai
 *    cout << boolalpha << true  →  "true" print hota hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   B)  DERIVED DATA TYPES                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  1) Array                                                                │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Ek hi type ke multiple elements ka collection → Array
 *  ✔ Homogeneous elements (sab same data type ke)
 *  ✔ Index 0 se start hota hai
 *  ✔ Contiguous memory mein store hota hai
 *
 *  Syntax:
 *        data_type array_name[size];
 *
 *  Example:
 *        int marks[5] = {90, 85, 78, 92, 88};
 *                          ↑   ↑
 *                      index0  index1 ...
 *
 *  Memory:
 *   ┌────┬────┬────┬────┬────┐
 *   │ 90 │ 85 │ 78 │ 92 │ 88 │
 *   └────┴────┴────┴────┴────┘
 *    [0]  [1]  [2]  [3]  [4]
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  2) Function                                                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Ek reusable block of code hota hai
 *  ✔ Ek kaam karta hai aur baar baar call kar sakte hain
 *  ✔ Code duplication kam hoti hai
 *
 *  Syntax:
 *        return_type function_name(parameters) {
 *            // code
 *            return value;
 *        }
 *
 *  Example:
 *        int add(int a, int b) {
 *            return a + b;
 *        }
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  3) Pointer                                                              │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Pointer ek variable hai jo doosre variable ka
 *    memory address store karta hai
 *  ✔ * (asterisk) se declare hota hai
 *  ✔ & (address-of operator) se address milta hai
 *
 *  Syntax:
 *        data_type *pointer_name;
 *
 *  Example:
 *        int x   = 10;
 *        int *p  = &x;    // p mein x ka address store hai
 *        cout << *p;      // *p = 10  (value at address)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  4) Reference                                                            │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Ek existing variable ka alias (doosra naam) hota hai
 *  ✔ & se declare hota hai
 *  ✔ Pointer se safe aur easy hai
 *  ✔ Declare hote waqt initialize karna zaroori hai
 *
 *  Syntax:
 *        data_type &ref_name = variable;
 *
 *  Example:
 *        int x   = 10;
 *        int &r  = x;    // r, x ka alias hai
 *        r = 20;         // ab x bhi 20 ho jayega
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   C)  USER-DEFINED DATA TYPES                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  1) Structure  (struct)                                                  │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Different data types ke variables ko ek saath group karna
 *  ✔ Real-world entity represent karne ke liye use hota hai
 *  ✔ Har member ki apni alag memory hoti hai
 *
 *  Syntax:
 *        struct structure_name {
 *            data_type member1;
 *            data_type member2;
 *        };
 *
 *  Example:
 *        struct Student {
 *            int    rollNo;
 *            string name;
 *            float  marks;
 *        };
 *        Student s1;          // variable banana
 *        s1.rollNo = 101;     // . (dot) se access karo
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  2) Union                                                                │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Structure jaisa hi hota hai lekin...
 *  ✔ Sabhi members ek hi memory share karte hain ← main difference
 *  ✔ Memory = sabse bade member ke barabar
 *  ✔ Ek waqt mein sirf ek member ki value valid hoti hai
 *
 *  Syntax:
 *        union union_name {
 *            data_type member1;
 *            data_type member2;
 *        };
 *
 *  ┌─────────────────┬────────────────────────────────────────────────────────┐
 *  │  Structure      │  Union                                                 │
 *  ├─────────────────┼────────────────────────────────────────────────────────┤
 *  │ Alag memory     │ Shared memory                                          │
 *  │ Sab store hote  │ Sirf ek baar mein ek                                   │
 *  │ Zyada memory    │ Kam memory                                             │
 *  └─────────────────┴────────────────────────────────────────────────────────┘
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  3) Class                                                                │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ C++ ka sabse important feature → OOP ka base
 *  ✔ Data (variables) + Functions dono ek saath hote hain
 *  ✔ Data by default private hota hai ← structure se difference
 *  ✔ Object banake class ka use karte hain
 *
 *  Syntax:
 *        class class_name {
 *            private:
 *                data_type member;   // bahar access nahi
 *            public:
 *                void function();    // bahar access ho sakta
 *        };
 *
 *  Example:
 *        class Car {
 *            public:
 *                string brand;
 *                int    speed;
 *                void   showInfo() {
 *                    cout << brand << " : " << speed;
 *                }
 *        };
 *        Car myCar;            // object banana
 *        myCar.brand = "BMW";  // . (dot) se access
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  4) Enumeration  (enum)                                                  │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Numbers ko naam dene ka tarika → readability badhti hai
 *  ✔ enum keyword se declare hota hai
 *  ✔ By default 0 se start hota hai → 0, 1, 2, 3 ...
 *
 *  Syntax:
 *        enum enum_name { value1, value2, value3 };
 *
 *  Example:
 *        enum shape { circle, square, triangle };
 *        //            0        1        2       ← default values
 *
 *        enum color { red, black, blue };
 *        //            0     1      2
 *
 *  ✔ Nayi type ki tarah use kar sakte hain (C++ mein):
 *        shape ellipse;          // shape type ka variable
 *        color background;       // color type ka variable
 *
 *  C vs C++ mein enum ka difference:
 *  ┌─────────────────────────────┬────────────────────────────────────────────┐
 *  │  C                          │  C++                                       │
 *  ├─────────────────────────────┼────────────────────────────────────────────┤
 *  │ enum int type ka hota hai   │ Apna alag type hota hai                    │
 *  │ int value assign kar sakte  │ Direct int assign NAHI                     │
 *  └─────────────────────────────┴────────────────────────────────────────────┘
 *
 *  C++ mein int assign:
 *        color background = blue;      // ✔ Sahi
 *        color background = 7;         // ❌ Galat → error
 *        color background = (color)7;  // ✔ Casting se kar sakte
 *
 *  Custom values assign karna:
 *        enum day { Mon=1, Tue=2, Wed=3, Thu=4, Fri=5 };
 *        //         ↑ Default 0 ki jagah 1 se start karaya
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Built-In Data Types
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int    age    = 21;
    char   grade  = 'A';
    float  height = 5.9f;
    double pi     = 3.14159265;
    bool   pass   = true;

    cout << "Age    : " << age    << endl;
    cout << "Grade  : " << grade  << endl;
    cout << "Height : " << height << endl;
    cout << "PI     : " << pi     << endl;
    cout << "Pass   : " << pass   << endl;   // 1 print hoga

    // sizeof() → memory check karo
    cout << "\n── Memory Size ──"      << endl;
    cout << "int    : " << sizeof(int)    << " bytes" << endl;
    cout << "char   : " << sizeof(char)   << " bytes" << endl;
    cout << "float  : " << sizeof(float)  << " bytes" << endl;
    cout << "double : " << sizeof(double) << " bytes" << endl;
    cout << "bool   : " << sizeof(bool)   << " bytes" << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Array
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int marks[5] = {90, 85, 78, 92, 88};

    cout << "── Student Marks ──" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "Subject " << i+1 << " : " << marks[i] << endl;
    }

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Pointer & Reference
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int x = 10;

    // Pointer
    int *p = &x;
    cout << "Value    : " << x   << endl;   // 10
    cout << "Address  : " << &x  << endl;   // memory address
    cout << "Pointer  : " << *p  << endl;   // 10 (via pointer)

    // Reference
    int &r = x;
    r = 50;
    cout << "x after ref change : " << x << endl;  // 50

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Structure
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

struct Student {
    int    rollNo;
    string name;
    float  marks;
};

int main() {

    Student s1;
    s1.rollNo = 101;
    s1.name   = "Dev";
    s1.marks  = 92.5;

    cout << "── Student Details ──"            << endl;
    cout << "Roll No : " << s1.rollNo          << endl;
    cout << "Name    : " << s1.name            << endl;
    cout << "Marks   : " << s1.marks           << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Enumeration (enum)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

enum shape { circle, square, triangle };   // 0, 1, 2
enum day   { Mon=1, Tue, Wed, Thu, Fri };  // 1, 2, 3, 4, 5

int main() {

    shape s = circle;
    day   d = Wed;

    cout << "Shape value : " << s << endl;   // 0
    cout << "Day value   : " << d << endl;   // 3

    // color background = 7;         // ❌ Error
    shape s2 = (shape)1;             // ✔ Casting se possible
    cout << "Casted shape : " << s2  << endl;  // 1 = square

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : sizeof() + numeric_limits (apne system ki range)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <limits>
using namespace std;

int main() {

    cout << "TYPE           SIZE   MIN ... MAX\n";
    cout << "short        : " << sizeof(short) << "  "
         << numeric_limits<short>::min() << " ... "
         << numeric_limits<short>::max() << endl;
    cout << "int          : " << sizeof(int) << "  "
         << numeric_limits<int>::min() << " ... "
         << numeric_limits<int>::max() << endl;
    cout << "long         : " << sizeof(long) << "  "
         << numeric_limits<long>::min() << " ... "
         << numeric_limits<long>::max() << endl;
    cout << "long long    : " << sizeof(long long) << "  "
         << numeric_limits<long long>::min() << " ... "
         << numeric_limits<long long>::max() << endl;
    cout << "unsigned int : " << sizeof(unsigned) << "  0 ... "
         << numeric_limits<unsigned>::max() << endl;
    cout << "float        : " << sizeof(float) << "  max "
         << numeric_limits<float>::max() << ", digits "
         << numeric_limits<float>::digits10 << endl;
    cout << "double       : " << sizeof(double) << "  max "
         << numeric_limits<double>::max() << ", digits "
         << numeric_limits<double>::digits10 << endl;
    cout << "long double  : " << sizeof(long double) << endl;
    cout << "wchar_t      : " << sizeof(wchar_t) << endl;

    return 0;
}

/*
 *  Output (Windows + g++):
 *        TYPE           SIZE   MIN ... MAX
 *        short        : 2  -32768 ... 32767
 *        int          : 4  -2147483648 ... 2147483647
 *        long         : 4  -2147483648 ... 2147483647
 *        long long    : 8  -9223372036854775808 ... 9223372036854775807
 *        unsigned int : 4  0 ... 4294967295
 *        float        : 4  max 3.40282e+38, digits 6
 *        double       : 8  max 1.79769e+308, digits 15
 *        long double  : 16
 *        wchar_t      : 2
 *
 *  ✔ Linux par long = 8 byte aur wchar_t = 4 byte aayega
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Fixed-width types + integer literals
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <cstdint>
using namespace std;

int main() {

    int8_t   a = 100;          // hamesha 1 byte
    int32_t  b = 2'000'000;    // hamesha 4 byte
    uint64_t c = 18'000'000'000'000'000'000ULL;

    cout << "int8_t   size " << sizeof(a) << ", value " << +a << endl;
    cout << "int32_t  size " << sizeof(b) << ", value " << b  << endl;
    cout << "uint64_t size " << sizeof(c) << ", value " << c  << endl;

    // Same number, alag tarike se likha
    int dec = 42, oct = 052, hex = 0x2A, bin = 0b101010;
    cout << dec << " " << oct << " " << hex << " " << bin
         << "  (sab 42)\n";

    // Print in other bases
    cout << "hex: " << std::hex << 255 << "  oct: " << std::oct << 8
         << std::dec << endl;

    return 0;
}

/*
 *  Output:
 *        int8_t   size 1, value 100
 *        int32_t  size 4, value 2000000
 *        uint64_t size 8, value 18000000000000000000
 *        42 42 42 42  (sab 42)
 *        hex: ff  oct: 10
 *
 *  ⚠ int8_t asal mein signed char hai → cout direct karo toh
 *    character print hoga. +a likhne se number print hota hai.
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : char, ASCII aur escape sequences
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    char ch = 'A';
    cout << "char         : " << ch       << endl;
    cout << "ASCII        : " << int(ch)  << endl;
    cout << "ch + 1       : " << ch + 1   << "   (int ban gaya)\n";
    cout << "char(ch + 1) : " << char(ch + 1) << endl;

    // lowercase ↔ uppercase (ASCII difference 32)
    char small = 'g';
    cout << "upper of g   : " << char(small - 32) << endl;

    // digit char → number
    char d = '7';
    cout << "'7' - '0'    : " << d - '0' << endl;

    cout << "Tab\tSeparated\n";
    cout << "Quote: \'single\' \"double\"  Backslash: \\" << endl;
    cout << "Hex escape \\x41 = " << '\x41' << endl;

    return 0;
}

/*
 *  Output:
 *        char         : A
 *        ASCII        : 65
 *        ch + 1       : 66   (int ban gaya)
 *        char(ch + 1) : B
 *        upper of g   : G
 *        '7' - '0'    : 7
 *        Tab     Separated
 *        Quote: 'single' "double"  Backslash: \
 *        Hex escape \x41 = A
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : Overflow + floating point precision
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <iomanip>
#include <climits>
#include <cmath>
using namespace std;

int main() {

    // 1. unsigned overflow → wrap around
    unsigned int u = UINT_MAX;
    u = u + 1;
    cout << "UINT_MAX + 1   = " << u << endl;

    // 2. Bade calculation ke liye long long
    int a = 100000, b = 100000;
    long long right = 1LL * a * b;        // ✔ pehle long long bana
    cout << "100000*100000  = " << right << endl;

    // 3. float vs double precision
    float  f = 1.0f / 3;
    double d = 1.0 / 3;
    cout << setprecision(17);
    cout << "float  1/3     = " << f << endl;
    cout << "double 1/3     = " << d << endl;

    // 4. == se compare mat karo
    double x = 0.1 + 0.2;
    cout << boolalpha;
    cout << "0.1+0.2 == 0.3 ? " << (x == 0.3) << endl;
    cout << "fabs(...) < 1e-9 ? " << (fabs(x - 0.3) < 1e-9) << endl;

    // 5. Integer division
    cout << "7 / 2   = " << 7 / 2   << endl;
    cout << "7.0 / 2 = " << 7.0 / 2 << endl;

    return 0;
}

/*
 *  Output:
 *        UINT_MAX + 1   = 0
 *        100000*100000  = 10000000000
 *        float  1/3     = 0.3333333432674408
 *        double 1/3     = 0.33333333333333331
 *        0.1+0.2 == 0.3 ? false
 *        fabs(...) < 1e-9 ? true
 *        7 / 2   = 3
 *        7.0 / 2 = 3.5
 */
