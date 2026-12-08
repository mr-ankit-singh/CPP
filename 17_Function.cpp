/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             FUNCTIONS IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Function kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek reusable block of code jo ek specific kaam karta hai
 *  ✔ Baar baar same code likhne ki zaroorat nahi → reuse karo
 *  ✔ Program ko organized aur readable banata hai
 *  ✔ Ek baar define karo → baar baar call karo
 *
 *  Function ke 4 parts hote hain:
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *   return_type  function_name  ( parameters )  { body }
 *       ↑               ↑              ↑            ↑
 *   Kya return    Function ka      Input values   Kaam karne
 *   karega        naam            (optional)      wala code
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │              TYPES OF FUNCTIONS                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   1) No Argument, No Return Value
 *   2) No Argument, With Return Value
 *   3) With Argument, No Return Value
 *   4) With Argument, With Return Value
 *   5) Default Arguments
 *   6) Inline Function
 *   7) Recursive Function
 *   8) Function Overloading
 *   9) Lambda Function
 *  10) Friend Function
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   FUNCTION SYNTAX                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Declaration (Prototype):
 *  ────────────────────────────────────────────────────────────────────────────
 *        return_type function_name(parameters);
 *
 *  ✔ Compiler ko pehle se bata do ki function exist karta hai
 *  ✔ main() se pehle likhte hain
 *  ✔ Semicolon ( ; ) lagta hai
 *
 *
 *  Definition:
 *  ────────────────────────────────────────────────────────────────────────────
 *        return_type function_name(parameters) {
 *            // body → actual kaam yahan hota hai
 *            return value;   // agar return type void nahi
 *        }
 *
 *
 *  Call:
 *  ────────────────────────────────────────────────────────────────────────────
 *        function_name(arguments);              // void function
 *        variable = function_name(arguments);   // return wala
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 1  :  No Argument, No Return Value                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Function mein koi input nahi → koi output nahi
 *  ✔ return type → void
 *  ✔ Sirf kuch kaam karta hai (print karna, etc.)
 *
 *  Syntax:
 *        void function_name() {
 *            // kaam karo
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 2  :  No Argument, With Return Value                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Koi input nahi → lekin kuch return karta hai
 *  ✔ return type → int, float, etc. (void nahi)
 *  ✔ return statement zaroori hai
 *
 *  Syntax:
 *        int function_name() {
 *            // kaam karo
 *            return value;
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 3  :  With Argument, No Return Value                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Input leta hai → lekin kuch return nahi karta
 *  ✔ return type → void
 *  ✔ Parameter → variable jo input receive karta hai
 *  ✔ Argument → jo value pass karte hain call karte waqt
 *
 *  Syntax:
 *        void function_name(data_type param) {
 *            // param use karo
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 4  :  With Argument, With Return Value                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Input bhi leta hai → output bhi deta hai
 *  ✔ Sabse zyada use hone wala type
 *  ✔ return type → int, float, string, etc.
 *
 *  Syntax:
 *        int function_name(int a, int b) {
 *            // kaam karo
 *            return result;
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 5  :  DEFAULT ARGUMENTS                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Parameter ki default value pehle se set kar sakte hain
 *  ✔ Agar argument pass nahi kiya → default value use hogi
 *  ✔ Agar argument pass kiya → woh value use hogi
 *  ✔ Default arguments hamesha LAST mein likhte hain ← important
 *
 *  Syntax:
 *        return_type func(type param = default_value) { }
 *
 *  Example:
 *        void greet(string name = "Guest") {
 *            cout << "Hello " << name;
 *        }
 *        greet();           // Hello Guest  (default)
 *        greet("Dev");    // Hello Dev  (custom)
 *
 *  ⚠ Rule:
 *        void func(int a, int b = 5, int c = 10)  // ✔ Sahi
 *        void func(int a = 5, int b, int c)        // ❌ Galat
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 6  :  INLINE FUNCTION                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ inline keyword se declare hoti hai
 *  ✔ Function call ke waqt function ka code wahi paste ho jaata
 *    hai (compiler karta hai) → function call ka overhead nahi
 *  ✔ Chhote aur simple functions ke liye best
 *  ✔ Speed fast hoti hai → memory thodi zyada lagti hai
 *
 *  Syntax:
 *        inline return_type function_name(parameters) {
 *            // body
 *        }
 *
 *  ⚠ Inline kab avoid karein:
 *  ✔ Bade functions → compiler ignore kar deta hai
 *  ✔ Loops wale functions
 *  ✔ Recursive functions
 *
 *  ┌──────────────────────┬───────────────────────────────────────────────────┐
 *  │  Normal Function     │  Inline Function                                  │
 *  ├──────────────────────┼───────────────────────────────────────────────────┤
 *  │ Call pe jump hota    │ Code wahi paste ho jaata hai                      │
 *  │ Thoda slow           │ Fast execution                                    │
 *  │ Kam memory           │ Thodi zyada memory                                │
 *  │ Bade functions       │ Chhote functions ke liye                          │
 *  └──────────────────────┴───────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 7  :  RECURSIVE FUNCTION                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Woh function jo khud ko call karta hai → Recursive Function
 *  ✔ Har recursion ek chhota problem solve karta hai
 *  ✔ Base case zaroori hai → warna infinite loop!
 *
 *  Structure:
 *        return_type func(params) {
 *            if (base_case) return value;  // ruko yahan
 *            return func(smaller_problem); // khud ko call karo
 *        }
 *
 *  ✔ Base case  → recursion rukne ki condition ← MUST hai
 *  ✔ Recursive case → khud ko chhhote input ke saath call karo
 *
 *  ⚠ Base case bhool gaye → Stack Overflow error aayega!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 8  :  FUNCTION OVERLOADING                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Same naam ke multiple functions → alag parameters ke saath
 *  ✔ Compiler parameters dekh ke decide karta hai kaunsa call ho
 *  ✔ C++ ka important feature → Compile-time Polymorphism
 *
 *  Overloading kaise hoti hai:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Parameters ki COUNT alag ho   →  func(int) vs func(int,int)
 *  ✔ Parameters ka TYPE alag ho    →  func(int) vs func(double)
 *  ✔ Parameters ka ORDER alag ho   →  func(int,double) vs func(double,int)
 *
 *  ⚠ Sirf return type alag ho → overloading NAHI hoti
 *        int  func(int a) { }   // ❌ Error
 *        void func(int a) { }   // Same parameters → not allowed
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 9  :  LAMBDA FUNCTION                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Anonymous function → koi naam nahi hota
 *  ✔ C++11 se introduce hua
 *  ✔ Chhote kaam ke liye → wahi define karo jahan chahiye
 *  ✔ Variable mein store kar sakte hain
 *
 *  Syntax:
 *        [capture] (parameters) -> return_type { body }
 *
 *  Capture List [ ] :
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ [ ]    → kuch bhi capture nahi
 *  ✔ [=]    → saari local variables copy se capture
 *  ✔ [&]    → saari local variables reference se capture
 *  ✔ [x]    → sirf x copy se capture
 *  ✔ [&x]   → sirf x reference se capture
 *
 *  Example:
 *        auto add = [](int a, int b) { return a + b; };
 *        cout << add(3, 4);   // 7
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  TYPE 10 :  FRIEND FUNCTION                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Class ke private/protected members access kar sakti hai
 *  ✔ Class ka member nahi hoti → bahar define hoti hai
 *  ✔ friend keyword se declare hoti hai class ke andar
 *  ✔ Class ka object leke data access karti hai
 *
 *  Syntax:
 *        class MyClass {
 *            private:
 *                int data;
 *            public:
 *                friend void show(MyClass obj);  // declaration
 *        };
 *
 *        void show(MyClass obj) {
 *            cout << obj.data;   // private access allowed!
 *        }
 *
 *  ⚠ Friend function class ka member nahi hai:
 *  ✔ Scope resolution (::) use nahi hota
 *  ✔ this pointer available nahi hota
 *  ✔ Object pass karna padta hai
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         CALL BY VALUE  vs  CALL BY REFERENCE                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌───────────────────────┬──────────────────────────────────────────────────┐
 *  │   Call by Value       │   Call by Reference                              │
 *  ├───────────────────────┼──────────────────────────────────────────────────┤
 *  │ Copy pass hoti hai    │ Original pass hota hai (&)                       │
 *  │ Original safe rehta   │ Original change ho sakta hai                     │
 *  │ func(int a)           │ func(int &a)                                     │
 *  │ Slow (copy banata)    │ Fast (copy nahi banata)                          │
 *  │ Default tarika        │ Large data ke liye best                          │
 *  └───────────────────────┴──────────────────────────────────────────────────┘
 *
 *  Teesra tarika → CALL BY POINTER:
 *        void func(int* p) { *p = 10; }     func(&x);
 *  ✔ Original badal sakta hai (reference jaisa)
 *  ✔ nullptr bhej sakte ho → "optional" argument
 *  ✔ Detail → 26_Pointers.cpp
 *
 *   PARAMETER          COPY?   ORIGINAL BADLE?  KAB USE
 *   ─────────────────  ──────  ───────────────  ─────────────────────
 *   T x                HAAN    NAHI             int, char, double
 *   T& x               NAHI    HAAN             function ko badalna ho
 *   const T& x         NAHI    NAHI             string, vector (read)
 *   T* x               NAHI    HAAN             optional / C APIs
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PARAMETER vs ARGUMENT                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int add(int a, int b) { ... }   // a, b → PARAMETERS
 *        add(3, 4);                      // 3, 4 → ARGUMENTS
 *
 *  ✔ Parameter = function definition mein variable (formal)
 *  ✔ Argument  = call karte waqt di gayi value (actual)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   DECLARATION ORDER  (prototype kab zaroori)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Compiler file ko UPAR se NEECHE padhta hai
 *  ✔ Function call se pehle compiler ko uske baare mein pata hona
 *    chahiye → ya to definition upar likho, ya prototype
 *
 *        int square(int);            // prototype (param naam optional)
 *        int main() { square(5); }   // ✔ ab chalega
 *        int square(int x) { return x * x; }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   KAI VALUES RETURN KARNA                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Function sirf EK value return karta hai, lekin:
 *
 *   TARIKA                       EXAMPLE
 *   ───────────────────────────  ──────────────────────────────────
 *   struct return ✔              Result r = calc();  r.sum
 *   std::pair                    pair<int,int> minMax(...)
 *   std::tuple                   tuple<int,int,double> stats(...)
 *   structured binding (C++17)   auto [mn, mx] = minMax(v);
 *   reference parameters         void calc(int& sum, int& prod)
 *   std::optional (22.0)         "value mili ya nahi"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   RETURN KE RULES                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Non-void function → har raste par return zaroori
 *    (warna UNDEFINED BEHAVIOUR, -Wall warning deta hai)
 *  ✔ void function → return; se jaldi nikal sakte ho
 *  ⚠ Local variable ka reference / pointer return mat karo
 *        int& bad() { int x = 5; return x; }   // ✘ dangling
 *  ✔ Bade objects by value return karna theek hai → compiler
 *    copy hata deta hai (RVO, 41 file)
 *  ✔ [[nodiscard]] int f();  → return value ignore = warning
 *
 *  ✔ main() ko overload / call / recursion nahi kar sakte
 *  ✔ Function ke andar function define NAHI kar sakte
 *    (lambda bana sakte ho → 11.3)
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Type 1 & 2
//              No Arg No Return  +
//              No Arg With Return
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Type 1 → No Argument, No Return
void printWelcome() {
    cout << "══════════════════" << endl;
    cout << "  Welcome to C++  " << endl;
    cout << "══════════════════" << endl;
}

// Type 2 → No Argument, With Return
int getYear() {
    return 2025;
}

float getPI() {
    return 3.14159f;
}

int main() {

    // Type 1 → call karo → kuch pass nahi, kuch return nahi
    printWelcome();

    // Type 2 → return value leke use karo
    int   year = getYear();
    float pi   = getPI();

    cout << "\n── No Arg With Return ──"   << endl;
    cout << "Year : " << year             << endl;  // 2025
    cout << "PI   : " << pi              << endl;  // 3.14159

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Type 3 & 4
//              With Arg No Return  +
//              With Arg With Return
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

// Type 3 → With Argument, No Return
void greetStudent(string name, int age) {
    cout << "Hello " << name << "!"        << endl;
    cout << "Age : " << age               << endl;
}

void printSquare(int n) {
    cout << n << " ka square : " << n * n  << endl;
}

// Type 4 → With Argument, With Return
int add(int a, int b) {
    return a + b;
}

float average(float a, float b, float c) {
    return (a + b + c) / 3;
}

bool isEven(int n) {
    return (n % 2 == 0);
}

int main() {

    // Type 3 → argument pass karo → kuch return nahi
    cout << "── With Arg, No Return ──"        << endl;
    greetStudent("Dev", 20);
    printSquare(7);

    // Type 4 → argument pass karo → return bhi lo
    cout << "\n── With Arg, With Return ──"    << endl;
    cout << "add(5,3)        = " << add(5, 3)  << endl;  // 8
    cout << "avg(80,90,70)   = " << average(80, 90, 70) << endl;
    cout << "isEven(4)       = " << isEven(4)  << endl;  // 1 (true)
    cout << "isEven(7)       = " << isEven(7)  << endl;  // 0 (false)

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Default Arguments
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

// Default arguments → last mein likhte hain
void greet(string name = "Guest", string msg = "Welcome!") {
    cout << "Hello " << name << " → " << msg << endl;
}

float power(float base, int exp = 2) {    // default exp = 2
    float result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}

void orderFood(string item, int qty = 1, string size = "Medium") {
    cout << "Order → " << qty  << "x "
         << size << " " << item << endl;
}

int main() {

    cout << "── Default Arguments ──"              << endl;

    greet();                            // default dono
    greet("Dev");                     // name custom, msg default
    greet("Nandini", "Good Morning!");    // dono custom

    cout << "\n── Power Function ──"               << endl;
    cout << "power(3)    = " << power(3)           << endl;  // 9 (3^2)
    cout << "power(3,3)  = " << power(3, 3)        << endl;  // 27 (3^3)
    cout << "power(2,8)  = " << power(2, 8)        << endl;  // 256

    cout << "\n── Food Order ──"                   << endl;
    orderFood("Pizza");                  // 1x Medium Pizza
    orderFood("Burger", 2);              // 2x Medium Burger
    orderFood("Pasta", 3, "Large");      // 3x Large Pasta

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Inline Function
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// inline → chhote functions ke liye
inline int square(int x)       { return x * x;           }
inline int cube(int x)         { return x * x * x;       }
inline float celToFah(float c) { return (c * 9/5) + 32;  }
inline int maxVal(int a, int b){ return (a > b) ? a : b; }
inline bool isPositive(int n)  { return n > 0;           }

int main() {

    cout << "── Inline Functions ──"                    << endl;
    cout << "square(5)      = " << square(5)            << endl;  // 25
    cout << "cube(3)        = " << cube(3)              << endl;  // 27
    cout << "celToFah(100)  = " << celToFah(100)        << endl;  // 212
    cout << "maxVal(8,12)   = " << maxVal(8, 12)        << endl;  // 12
    cout << "isPositive(-3) = " << isPositive(-3)       << endl;  // 0

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Recursive Function
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Factorial → n! = n * (n-1) * (n-2) * ... * 1
int factorial(int n) {
    if (n <= 1) return 1;           // Base case → ruko
    return n * factorial(n - 1);    // Recursive case
}

// Fibonacci → 0 1 1 2 3 5 8 13 ...
int fibonacci(int n) {
    if (n <= 0) return 0;           // Base case 1
    if (n == 1) return 1;           // Base case 2
    return fibonacci(n-1) + fibonacci(n-2);  // Recursive
}

// Sum of digits → 123 → 1+2+3 = 6
int sumOfDigits(int n) {
    if (n == 0) return 0;           // Base case
    return (n % 10) + sumOfDigits(n / 10);
}

// Power → base^exp
int power(int base, int exp) {
    if (exp == 0) return 1;         // Base case → koi bhi ^0 = 1
    return base * power(base, exp - 1);
}

int main() {

    cout << "── Factorial ──"                          << endl;
    cout << "5! = "  << factorial(5)                   << endl;  // 120
    cout << "10! = " << factorial(10)                  << endl;  // 3628800

    cout << "\n── Fibonacci ──"                        << endl;
    cout << "First 8 terms : ";
    for (int i = 0; i < 8; i++)
        cout << fibonacci(i) << " ";                   // 0 1 1 2 3 5 8 13
    cout << endl;

    cout << "\n── Sum of Digits ──"                    << endl;
    cout << "sumOfDigits(123)  = " << sumOfDigits(123) << endl;  // 6
    cout << "sumOfDigits(9999) = " << sumOfDigits(9999)<< endl;  // 36

    cout << "\n── Power ──"                            << endl;
    cout << "2^10 = " << power(2, 10)                  << endl;  // 1024
    cout << "3^4  = " << power(3, 4)                   << endl;  // 81

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Function Overloading
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

// Same naam → alag parameters → overloading
int add(int a, int b) {
    cout << "int + int      : ";
    return a + b;
}

float add(float a, float b) {
    cout << "float + float  : ";
    return a + b;
}

double add(double a, double b, double c) {
    cout << "double x3      : ";
    return a + b + c;
}

string add(string a, string b) {
    cout << "string concat  : ";
    return a + b;
}

// Area overloading
float area(float r) {               // Circle
    return 3.14f * r * r;
}

float area(float l, float b) {      // Rectangle
    return l * b;
}

float area(float a, float b, float c) {  // Triangle (base, height ignored)
    float s = (a + b + c) / 2;
    return s;   // simplified
}

int main() {

    cout << "── Function Overloading ──"             << endl;
    cout << add(5, 3)                                << endl;  // 8
    cout << add(2.5f, 1.5f)                          << endl;  // 4.0
    cout << add(1.1, 2.2, 3.3)                       << endl;  // 6.6
    cout << add("Hello ", "World!")                  << endl;

    cout << "\n── Area Overloading ──"               << endl;
    cout << "Circle(r=5)       : " << area(5.0f)     << endl;
    cout << "Rectangle(4,6)    : " << area(4.0f,6.0f)<< endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Lambda Function
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    // Basic lambda → variable mein store
    auto add = [](int a, int b) { return a + b; };
    auto square = [](int x) { return x * x; };

    cout << "── Basic Lambda ──"                     << endl;
    cout << "add(3,4)   = " << add(3, 4)             << endl;  // 7
    cout << "square(5)  = " << square(5)             << endl;  // 25

    // Capture by value [=]
    int x = 10;
    auto addX = [x](int n) { return n + x; };   // x capture hua
    cout << "\n── Capture [=] ──"                    << endl;
    cout << "addX(5)    = " << addX(5)               << endl;  // 15

    // Capture by reference [&]
    int count = 0;
    auto increment = [&]() { count++; };         // count ka reference
    increment();
    increment();
    increment();
    cout << "\n── Capture [&] ──"                    << endl;
    cout << "count      = " << count                 << endl;  // 3

    // Lambda with vector sorting
    vector<int> nums = {5, 2, 8, 1, 9, 3};

    cout << "\n── Before sort ──" << endl;
    for (auto n : nums) cout << n << " ";
    cout << endl;

    // Ascending sort
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return a < b;
    });
    cout << "── Ascending ──" << endl;
    for (auto n : nums) cout << n << " ";
    cout << endl;

    // Descending sort
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return a > b;
    });
    cout << "── Descending ──" << endl;
    for (auto n : nums) cout << n << " ";
    cout << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Friend Function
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
        Student(string n, int m, int a) {
            name  = n;
            marks = m;
            age   = a;
        }

        // Friend function declare karo → private access milega
        friend void showDetails(Student s);
        friend bool isTopper(Student s1, Student s2);
};

// Definition bahar → class ka member nahi hai
void showDetails(Student s) {
    // Private members directly access ho rahe hain!
    cout << "Name  : " << s.name  << endl;
    cout << "Marks : " << s.marks << endl;
    cout << "Age   : " << s.age   << endl;
}

bool isTopper(Student s1, Student s2) {
    return s1.marks > s2.marks;
}

int main() {

    Student s1("Dev", 95, 20);
    Student s2("Nandini", 88, 19);

    cout << "── Student 1 ──"                        << endl;
    showDetails(s1);

    cout << "\n── Student 2 ──"                      << endl;
    showDetails(s2);

    cout << "\n── Topper ──"                         << endl;
    if (isTopper(s1, s2))
        cout << "Dev is Topper!"                   << endl;
    else
        cout << "Nandini is Topper!"                   << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : Call by Value vs Call by Reference
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Call by Value → copy pass hoti hai → original safe
void doubleByValue(int x) {
    x = x * 2;
    cout << "Inside func (value) : " << x << endl;
}

// Call by Reference → original pass hota hai → change hoga
void doubleByRef(int &x) {
    x = x * 2;
    cout << "Inside func (ref)   : " << x << endl;
}

// Swap → Call by Reference se karo
void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

int main() {

    int num = 10;

    cout << "── Call by Value ──"                    << endl;
    cout << "Before : " << num                       << endl;  // 10
    doubleByValue(num);
    cout << "After  : " << num                       << endl;  // 10 (same)

    cout << "\n── Call by Reference ──"              << endl;
    cout << "Before : " << num                       << endl;  // 10
    doubleByRef(num);
    cout << "After  : " << num                       << endl;  // 20 (changed)

    cout << "\n── Swap using Reference ──"           << endl;
    int a = 5, b = 9;
    cout << "Before → a=" << a << " b=" << b         << endl;
    swap(a, b);
    cout << "After  → a=" << a << " b=" << b         << endl;

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 10 : Value vs Reference vs Pointer vs const&
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

void byValue(int x)            { x = 100; }
void byReference(int& x)       { x = 200; }
void byPointer(int* x)         { if (x) *x = 300; }
void byConstRef(const string& s) {
    // s += "!";   ✘ error → const
    cout << "  const& se padha: " << s << endl;
}

int main() {

    int n = 1;
    byValue(n);      cout << "byValue     → n = " << n << endl;
    byReference(n);  cout << "byReference → n = " << n << endl;
    byPointer(&n);   cout << "byPointer   → n = " << n << endl;
    byPointer(nullptr);                      // ✔ safe (check hai)

    string big = "bahut bada string data";
    byConstRef(big);                         // copy nahi bani
    return 0;
}

/*
 *  Output:
 *        byValue     → n = 1
 *        byReference → n = 200
 *        byPointer   → n = 300
 *          const& se padha: bahut bada string data
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 11 : Prototype + kai values return karna
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <tuple>
#include <utility>
using namespace std;

// Prototypes → definition neeche hai
pair<int, int> minMax(const vector<int>& v);
tuple<int, int, double> stats(const vector<int>& v);

struct Report { int total; double average; };
Report makeReport(const vector<int>& v);

int main() {

    vector<int> marks = {72, 88, 95, 60, 81};

    auto [lo, hi] = minMax(marks);                 // pair
    cout << "min = " << lo << ", max = " << hi << endl;

    auto [sum, count, avg] = stats(marks);         // tuple
    cout << "sum = " << sum << ", count = " << count
         << ", avg = " << avg << endl;

    Report r = makeReport(marks);                  // struct ✔
    cout << "report: total " << r.total << ", avg " << r.average << endl;
    return 0;
}

pair<int, int> minMax(const vector<int>& v) {
    int mn = v[0], mx = v[0];
    for (int x : v) { if (x < mn) mn = x; if (x > mx) mx = x; }
    return {mn, mx};
}

tuple<int, int, double> stats(const vector<int>& v) {
    int s = 0;
    for (int x : v) s += x;
    return {s, (int)v.size(), (double)s / v.size()};
}

Report makeReport(const vector<int>& v) {
    auto [s, c, a] = stats(v);
    (void)c;
    return {s, a};
}

/*
 *  Output:
 *        min = 60, max = 95
 *        sum = 396, count = 5, avg = 79.2
 *        report: total 396, avg 79.2
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 12 : Return by reference + early return + nodiscard
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
using namespace std;

// Reference return → caller seedha element badal sakta hai
int& element(vector<int>& v, size_t i) { return v[i]; }

// Early return → galat input pehle hi bahar
[[nodiscard]] double safeDivide(double a, double b) {
    if (b == 0) return 0;
    return a / b;
}

void printPositive(int x) {
    if (x <= 0) return;              // void mein return;
    cout << "positive: " << x << endl;
}

int main() {

    vector<int> v = {1, 2, 3};
    element(v, 1) = 50;              // function call = left side
    cout << "v[1] = " << v[1] << endl;

    double r = safeDivide(10, 4);
    cout << "10 / 4 = " << r << endl;
    // safeDivide(1, 2);             → warning: ignoring return value

    printPositive(-3);
    printPositive(7);
    return 0;
}

/*
 *  Output:
 *        v[1] = 50
 *        10 / 4 = 2.5
 *        positive: 7
 */
