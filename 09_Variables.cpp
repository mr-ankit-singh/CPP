/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             VARIABLES IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Variable kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Variables data values store karne ke containers hote hain
 *  ✔ Program execution ke dauran value change hoti rehti hai
 *  ✔ Use karne se pehle declare karna zaroori hai
 *  ✔ Scope ke andar kahin bhi declare kar sakte hain
 *  ✔ Program ko easy aur readable banata hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARING A VARIABLE                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        data_type variable_name ;
 *
 *  ✔ Sirf variable ka naam aur type batate hain
 *  ✔ Value abhi assign nahi hoti → garbage value hoti hai
 *  ✔ Garbage value → pehle se memory mein jo bhi tha woh
 *
 *  Example:
 *        int    age;         // garbage value hai abhi
 *        float  salary;
 *        char   grade;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  INITIALIZING A VARIABLE                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        data_type variable_name = value;
 *
 *  ✔ Declaration ke saath value assign karna → Initialization
 *  ✔ Garbage value se bachne ke liye hamesha initialize karo
 *
 *  Example:
 *        int    age    = 21;
 *        float  salary = 50000.5f;
 *        char   grade  = 'A';
 *        bool   pass   = true;
 *
 *  Multiple variables ek saath:
 *        int a = 5, b = 10, c = 15;   // ek hi line mein
 *        float x = 1.5f, y = 2.5f;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  RULES FOR NAMING VARIABLES                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Letter ya underscore ( _ ) se start karo
 *  ✔ Letters, digits, underscore use kar sakte hain
 *  ✔ Special characters allowed NAHI  ( @, #, $, ! etc. )
 *  ✔ Keyword use NAHI kar sakte  ( int, float, etc. )
 *  ✔ Case-sensitive hai  →  age ≠ Age ≠ AGE
 *  ✔ White space allowed NAHI
 *
 *  ┌──────────────────┬───────────────────────────────────────────────────────┐
 *  │  Valid Names     │  Invalid Names                                        │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  age             │  1age      (digit se start)                           │
 *  │  _count          │  my age    (space hai)                                │
 *  │  totalMarks      │  my@marks  (special char)                             │
 *  │  first_name      │  int       (keyword hai)                              │
 *  │  salary2         │  float     (keyword hai)                              │
 *  └──────────────────┴───────────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  TYPES OF VARIABLES  (Scope ke basis pe)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  a) Local Variable                                                       │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Function ya block ke andar declare hoti hai
 *  ✔ Sirf usi function/block mein accessible hoti hai
 *  ✔ Function khatam hone pe destroy ho jaati hai
 *
 *        int main() {
 *            int x = 10;    // local variable → sirf main() mein
 *        }
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  b) Global Variable                                                      │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Kisi bhi function ke bahar declare hoti hai
 *  ✔ Poore program mein kahi bhi access kar sakte hain
 *  ✔ Program khatam hone tak memory mein rehti hai
 *  ✔ Default value → 0 hoti hai
 *
 *        int globalVar = 100;   // global variable
 *        int main() {
 *            cout << globalVar; // accessible hai
 *        }
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  c) Static Variable                                                      │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ static keyword se declare hoti hai
 *  ✔ Function baar baar call ho → value reset NAHI hoti
 *  ✔ Sirf ek baar initialize hoti hai
 *
 *        void counter() {
 *            static int count = 0;  // reset nahi hoga
 *            count++;
 *            cout << count;
 *        }
 *        // Har call pe → 1, 2, 3, 4 ... print hoga
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  REFERENCE VARIABLE                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        data_type & reference_name = variable_name;
 *
 *  ✔ Pehle se defined variable ka alias (doosra naam) deta hai
 *  ✔ & (ampersand) se declare hota hai
 *  ✔ Declare karte waqt initialize karna ZAROORI hai
 *  ✔ Reference change karo → original bhi change hoga
 *  ✔ Original change karo → reference bhi change hoga
 *  ✔ Dono same memory location share karte hain
 *
 *  ┌─────────────────┬────────────────────────────────────────────────────────┐
 *  │  Pointer        │  Reference                                             │
 *  ├─────────────────┼────────────────────────────────────────────────────────┤
 *  │ * se declare    │ & se declare                                           │
 *  │ NULL ho sakta   │ NULL nahi ho sakta                                     │
 *  │ Baad mein init  │ Declare ke saath init zaroori                          │
 *  │ Reassign ho     │ Reassign nahi ho sakta                                 │
 *  │ sakta hai       │ (hamesha same variable ka alias)                       │
 *  └─────────────────┴────────────────────────────────────────────────────────┘
 *
 *  ✔ Poori detail → 27_References.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  INITIALIZATION KE TARIKE                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA                 NAAM                   NOTE
 *   ─────────────────────  ─────────────────────  ─────────────────
 *   int a = 5;             copy initialization    C se aaya
 *   int b(5);              direct initialization  constructor style
 *   int c{5};              uniform / brace init   C++11 ✔ BEST
 *   int d{};               value init             → 0
 *   int e = {5};           copy-list init         {} jaisa
 *   auto f = 5;            type deduction         int (07 file)
 *
 *  ✔ { } wala tarika NARROWING rokta hai:
 *        int x = 3.9;     // chupchaap 3
 *        int y{3.9};      // ✘ compile error → galti pakdi gayi
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  CONSTANT VARIABLES                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        const double PI = 3.14159;   // badal nahi sakte
 *        constexpr int SIZE = 100;    // compile time constant
 *
 *  ✔ const variable declare karte waqt hi init zaroori
 *  ✔ Jo value badalni nahi → const lagao (bugs kam, code saaf)
 *  ✔ Naming convention:  UPPER_CASE  ya  kPascalCase
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  SCOPE vs LIFETIME  +  SHADOWING                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE           SCOPE (kahan dikhe)   LIFETIME (kab tak zinda)
 *   ─────────────  ────────────────────  ─────────────────────────
 *   local          block { } ke andar    block khatam tak
 *   static local   block ke andar        poora program
 *   global         poori file            poora program
 *   dynamic (new)  pointer jahan tak     delete tak
 *
 *  ✔ SHADOWING: andar wala same naam bahar wale ko chhupa deta
 *        int x = 1;
 *        { int x = 2;  cout << x; }   // 2  (andar wala)
 *        cout << ::x;                 // global x (12 file)
 *  ⚠ Confusing hai → alag naam rakho (g++ -Wshadow warning)
 *
 *  ✔ Storage classes (static, extern, mutable, thread_local)
 *    ki poori detail → 31_StorageClasses.cpp
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Declaration & Initialization
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // Declaration only → garbage value hogi
    int a;

    // Declaration + Initialization ek saath
    float b = 50.0f, sum = 0.0f;

    cout << "Enter the value of a: ";
    cin >> a;

    sum = a + b;

    cout << "Value of a   : " << a   << endl;
    cout << "Value of b   : " << b   << endl;
    cout << "Sum (a + b)  : " << sum << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Local vs Global Variable
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int globalVar = 100;    // Global variable → poore program mein accessible

int main() {

    int localVar = 50;  // Local variable → sirf main() mein

    cout << "Global Variable : " << globalVar << endl;
    cout << "Local Variable  : " << localVar  << endl;

    globalVar = 200;    // Global modify kar sakte hain
    cout << "Global (after change) : " << globalVar << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Static Variable
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

void counter() {
    static int count = 0;   // Sirf ek baar initialize → reset nahi hoga
    count++;
    cout << "Count : " << count << endl;
}

int main() {

    counter();   // Count : 1
    counter();   // Count : 2
    counter();   // Count : 3  ← reset nahi hua

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Reference Variable
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int x = 10;

    int &ref = x;       // ref → x ka alias hai

    cout << "── Before Change ──"      << endl;
    cout << "x   = " << x             << endl;   // 10
    cout << "ref = " << ref           << endl;   // 10

    // Reference se change karo
    ref = 20;
    cout << "\n── After ref = 20 ──"   << endl;
    cout << "x   = " << x             << endl;   // 20 (x bhi badla)
    cout << "ref = " << ref           << endl;   // 20

    // Original se change karo
    x = 30;
    cout << "\n── After x = 30 ──"     << endl;
    cout << "x   = " << x             << endl;   // 30
    cout << "ref = " << ref           << endl;   // 30 (ref bhi badla)

    // Dono ka address same hoga
    cout << "\n── Memory Address ──"   << endl;
    cout << "Address of x   : " << &x   << endl;
    cout << "Address of ref : " << &ref << endl;  // same address!

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Multiple Variables  +  sizeof()
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // Multiple variables ek saath
    int a = 5, b = 10, c = 15;
    float x = 1.5f, y = 2.5f;

    cout << "a = " << a << ", b = " << b << ", c = " << c << endl;
    cout << "x = " << x << ", y = " << y                  << endl;

    // sizeof() → variable ki memory check karo
    cout << "\n── Memory Size ──"              << endl;
    cout << "int   'a' size : " << sizeof(a)  << " bytes" << endl;
    cout << "float 'x' size : " << sizeof(x)  << " bytes" << endl;

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Initialization ke saare tarike
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

int main() {

    int a = 5;            // copy init
    int b(10);            // direct init
    int c{15};            // brace init ✔
    int d{};              // 0
    auto e = 20;          // int
    string s{"hello"};

    cout << a << " " << b << " " << c << " " << d << " " << e
         << " " << s << endl;

    double price = 99.75;
    int rupees = price;                       // ⚠ silent → 99
    // int bad{price};                        ✘ error: narrowing
    int ok{static_cast<int>(price)};          // ✔ explicit
    cout << "rupees = " << rupees << ", ok = " << ok << endl;

    return 0;
}

/*
 *  Output:
 *        5 10 15 0 20 hello
 *        rupees = 99, ok = 99
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : const + constexpr variables
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    const double PI = 3.14159;
    constexpr int MAX_STUDENTS = 60;

    double r = 2.0;
    cout << "Area      : " << PI * r * r << endl;
    cout << "Max seats : " << MAX_STUDENTS << endl;

    int marks[MAX_STUDENTS] = {};       // constexpr → array size ok
    cout << "Array size: " << sizeof(marks) / sizeof(marks[0]) << endl;

    // PI = 3.0;            ✘ error: assignment of read-only variable
    // const int X;         ✘ error: uninitialized const
    return 0;
}

/*
 *  Output:
 *        Area      : 12.5664
 *        Max seats : 60
 *        Array size: 60
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Scope, lifetime aur shadowing
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int x = 100;                              // global

void visit() {
    static int visits = 0;                // lifetime = poora program
    int temp = 0;                         // har call par naya
    ++visits; ++temp;
    cout << "  visits = " << visits << ", temp = " << temp << endl;
}

int main() {

    int x = 10;                           // global ko shadow kiya
    {
        int x = 1;                        // phir shadow
        cout << "inner x  = " << x << endl;
    }
    cout << "main x   = " << x << endl;
    cout << "global x = " << ::x << endl;

    for (int i = 0; i < 3; ++i) visit();
    // cout << temp;     ✘ error: temp sirf visit() ke andar
    return 0;
}

/*
 *  Output:
 *        inner x  = 1
 *        main x   = 10
 *        global x = 100
 *          visits = 1, temp = 1
 *          visits = 2, temp = 1
 *          visits = 3, temp = 1
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : Swap do variables (3 tarike)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <utility>
using namespace std;

int main() {

    int a = 5, b = 9;

    int t = a; a = b; b = t;                       // 1. temp variable
    cout << "temp swap   : a=" << a << " b=" << b << endl;

    a = a + b; b = a - b; a = a - b;               // 2. bina temp
    cout << "math swap   : a=" << a << " b=" << b << endl;

    swap(a, b);                                    // 3. std::swap ✔
    cout << "std::swap   : a=" << a << " b=" << b << endl;
    return 0;
}

/*
 *  Output:
 *        temp swap   : a=9 b=5
 *        math swap   : a=5 b=9
 *        std::swap   : a=9 b=5
 *
 *  ⚠ Math wala tarika bade numbers par overflow kar sakta hai →
 *    real code mein std::swap use karo
 */
