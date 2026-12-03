/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        FUNCTION OVERLOADING IN C++                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Function Overloading kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Same naam ke multiple functions → alag parameters ke saath
 *  ✔ Object-Oriented Programming ka feature → Polymorphism
 *  ✔ "Poly" = many, "morph" = forms → ek naam many forms
 *  ✔ Compiler parameters dekh ke decide karta hai kaunsa
 *    function call karna hai → Compile-time Polymorphism
 *  ✔ Code readable aur organized rehta hai
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         OVERLOADING KE 3 TARIKE                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  1) Number of Arguments alag ho
 *        int add(int a, int b)         { }   // 2 arguments
 *        int add(int a, int b, int c)  { }   // 3 arguments
 *
 *  2) Type of Arguments alag ho
 *        int    area(int r)    { }    // int
 *        float  area(float r)  { }   // float
 *        double area(double r) { }   // double
 *
 *  3) Order of Arguments alag ho
 *        void print(int a, double b)  { }   // int phele
 *        void print(double a, int b)  { }   // double pehle
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         OVERLOADING NAHI HOTI KAB  ⚠                                     │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ⚠ Sirf return type alag ho → overloading NAHI hoti → Error!
 *        int  func(int a) { }    // ❌ Same parameters
 *        void func(int a) { }    // ❌ Error → ambiguous!
 *
 *  ⚠ Default arguments se ambiguity ho sakti hai
 *        int  func(int a, int b = 5) { }
 *        int  func(int a)            { }
 *        func(10);    // ❌ Compiler confuse → kaunsa call kare?
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │             COMPILER KAISE DECIDE KARTA HAI  (Name Mangling)             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Compiler internally har function ka unique naam banata hai
 *    → "Name Mangling" kehte hain ise
 *  ✔ Parameters ke types se unique naam banta hai
 *
 *  Example:
 *        add(int, int)      → internally → _add_ii
 *        add(float, float)  → internally → _add_ff
 *        add(int, float)    → internally → _add_if
 *
 *  ✔ Isliye same naam hone pe bhi compiler confuse nahi hota
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │  ⚠ IMPORTANT : double vs float                                           │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ C++ mein decimal value by default → double hoti hai
 *  ✔ Float ke liye 'f' suffix lagana zaroori hai
 *
 *        func(5.5)    // double call hoga
 *        func(5.5f)   // float call hoga ← f suffix zaroori!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   FUNCTION OVERLOADING vs FUNCTION OVERRIDING                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌─────────────────────────┬────────────────────────────────────────────────┐
 *  │  Overloading            │  Overriding                                    │
 *  ├─────────────────────────┼────────────────────────────────────────────────┤
 *  │ Same class mein         │ Parent-Child class mein                        │
 *  │ Compile-time            │ Runtime Polymorphism                           │
 *  │ Parameters alag hote    │ Parameters same hote hain                      │
 *  │ Inheritance zaruri nahi │ Inheritance zaruri hai                         │
 *  │ static binding          │ dynamic binding                                │
 *  └─────────────────────────┴────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   OVERLOAD RESOLUTION  (compiler kaise chunta hai)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Call  f(arg)  ke liye compiler is ORDER mein dhundta hai:
 *
 *   #  MATCH TYPE              EXAMPLE (arg ka type → param)
 *   ─  ──────────────────────  ──────────────────────────────────
 *   1  Exact match             int → int,  T → const T&
 *   2  Promotion               char/short → int,  float → double
 *   3  Standard conversion     int → double,  double → int,
 *                              int → long
 *   4  User-defined convert.   const char* → std::string
 *                              (constructor / conversion operator)
 *   5  Variadic (...)          printf jaisa → sabse aakhri
 *
 *  ✔ Pehle level par ek hi match mila → wahi chalega
 *  ⚠ Ek hi level par DO match → AMBIGUOUS error
 *        void f(long);  void f(double);
 *        f(5);      // int → long ya double? dono level 3 → error
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   NAME MANGLING  (andar kya hota hai)                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Compiler har overload ko ALAG internal naam deta hai:
 *        int    add(int, int)        →  _Z3addii
 *        double add(double, double)  →  _Z3adddd
 *  ✔ Isliye linker confuse nahi hota
 *  ✔ C mein mangling nahi hoti → C function C++ se call karne ke
 *    liye:  extern "C" void cFunction();
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   const  OVERLOADING                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Member function ka const version alag overload hota hai
 *        int&       at(int i);         // non-const object ke liye
 *        const int& at(int i) const;   // const object ke liye
 *  ✔ Reference parameter par const se bhi overload:
 *        void f(int& x);   void f(const int& x);
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   OVERLOADING KE GOTCHAS                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ Default argument + overload → ambiguity
 *        void show(int a);
 *        void show(int a, int b = 0);
 *        show(5);       // ✘ dono match → error
 *
 *  ⚠ NULL vs nullptr
 *        void f(int);  void f(char*);
 *        f(NULL);       // int wala chal jaata (ya ambiguous)
 *        f(nullptr);    // ✔ pointer wala
 *
 *  ⚠ Top-level const se overload NAHI hota
 *        void f(int x);  void f(const int x);   // ✘ same hain
 *
 *  ✔ Overloading vs template: logic same ho → template (19.0)
 *    logic alag ho → overloading
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Number of Arguments Alag
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Same naam → alag number of arguments
int add(int a, int b) {
    cout << "2 arguments called : ";
    return a + b;
}

int add(int a, int b, int c) {
    cout << "3 arguments called : ";
    return a + b + c;
}

int add(int a, int b, int c, int d) {
    cout << "4 arguments called : ";
    return a + b + c + d;
}

int main() {

    cout << "── Number of Arguments ──"           << endl;
    cout << add(5, 3)           << endl;           // 8
    cout << add(5, 3, 2)        << endl;           // 10
    cout << add(5, 3, 2, 1)     << endl;           // 11

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Type of Arguments Alag
//              Absolute Value Example
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// int type
int absolute(int var) {
    cout << "int version called  : ";
    return (var < 0) ? -var : var;
}

// float type
float absolute(float var) {
    cout << "float version called: ";
    return (var < 0.0f) ? -var : var;
}

// double type
double absolute(double var) {
    cout << "double version called: ";
    return (var < 0.0) ? -var : var;
}

// long long type
long long absolute(long long var) {
    cout << "long long version   : ";
    return (var < 0) ? -var : var;
}

int main() {

    cout << "── Absolute Value Overloading ──"        << endl;
    cout << absolute(-5)              << endl;         // int → 5
    cout << absolute(-5.5f)           << endl;         // float → 5.5
    cout << absolute(-5.555)          << endl;         // double → 5.555
    cout << absolute(-9999999999LL)   << endl;         // long long

    // ⚠ Default → double
    // absolute(5.5)    → double version call hoga
    // absolute(5.5f)   → float version call hoga (f zaroori)

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Order of Arguments Alag
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// int pehle, double baad mein
void display(int a, double b) {
    cout << "int=" << a << " double=" << b << endl;
}

// double pehle, int baad mein
void display(double a, int b) {
    cout << "double=" << a << " int=" << b << endl;
}

// string aur int
void display(string name, int age) {
    cout << "Name=" << name << " Age=" << age << endl;
}

// int aur string
void display(int age, string name) {
    cout << "Age=" << age << " Name=" << name << endl;
}

int main() {

    cout << "── Order of Arguments ──"              << endl;
    display(10, 3.14);        // int, double
    display(3.14, 10);        // double, int
    display("Dev", 20);     // string, int
    display(20, "Dev");     // int, string

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Area Calculator
//              Real World Overloading
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

const double PI = 3.14159265358979;

// Circle → sirf radius
double area(double radius) {
    cout << "Circle area         : ";
    return PI * radius * radius;
}

// Rectangle → length aur breadth
double area(double length, double breadth) {
    cout << "Rectangle area      : ";
    return length * breadth;
}

// Triangle → base aur height
double area(double base, double height, bool isTriangle) {
    cout << "Triangle area       : ";
    return 0.5 * base * height;
}

// Square → sirf side (int)
int area(int side) {
    cout << "Square area (int)   : ";
    return side * side;
}

// Trapezoid → a, b, height
double area(double a, double b, double height) {
    cout << "Trapezoid area      : ";
    return 0.5 * (a + b) * height;
}

int main() {

    cout << "── Area Calculator ──"                 << endl;
    cout << area(7.0)                << endl;        // Circle r=7
    cout << area(4.0, 6.0)           << endl;        // Rectangle
    cout << area(5.0, 8.0, true)     << endl;        // Triangle
    cout << area(5)                  << endl;        // Square int
    cout << area(3.0, 7.0, 4.0)      << endl;        // Trapezoid

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Print Function Overloading
//              Different Data Types
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

// Overloaded print → har type ke liye
void print(int val) {
    cout << "[int]    : " << val      << endl;
}

void print(float val) {
    cout << "[float]  : " << val      << endl;
}

void print(double val) {
    cout << "[double] : " << val      << endl;
}

void print(string val) {
    cout << "[string] : " << val      << endl;
}

void print(char val) {
    cout << "[char]   : " << val      << endl;
}

void print(bool val) {
    cout << "[bool]   : " << (val ? "true" : "false") << endl;
}

// Array print
void print(int arr[], int size) {
    cout << "[array]  : ";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size-1) cout << ", ";
    }
    cout << endl;
}

int main() {

    cout << "── Print Overloading ──"               << endl;
    print(42);
    print(3.14f);
    print(3.14159265);
    print("Hello C++");
    print('Z');
    print(true);
    print(false);

    int arr[] = {1, 2, 3, 4, 5};
    print(arr, 5);

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Constructor Overloading
//              Class ke saath
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

class Student {

    private:
        string name;
        int    age;
        float  marks;

    public:

        // Constructor 1 → koi argument nahi
        Student() {
            name  = "Unknown";
            age   = 0;
            marks = 0.0f;
            cout << "Default Constructor called"    << endl;
        }

        // Constructor 2 → sirf naam
        Student(string n) {
            name  = n;
            age   = 0;
            marks = 0.0f;
            cout << "Name Constructor called"       << endl;
        }

        // Constructor 3 → naam aur age
        Student(string n, int a) {
            name  = n;
            age   = a;
            marks = 0.0f;
            cout << "Name+Age Constructor called"   << endl;
        }

        // Constructor 4 → naam, age, marks
        Student(string n, int a, float m) {
            name  = n;
            age   = a;
            marks = m;
            cout << "Full Constructor called"       << endl;
        }

        void showInfo() {
            cout << "  Name  : " << name            << endl;
            cout << "  Age   : " << age             << endl;
            cout << "  Marks : " << marks           << endl;
        }
};

int main() {

    cout << "── Constructor Overloading ──"         << endl;

    Student s1;                          // Default
    s1.showInfo();

    cout << endl;
    Student s2("Dev");                 // Name only
    s2.showInfo();

    cout << endl;
    Student s3("Nandini", 20);             // Name + Age
    s3.showInfo();

    cout << endl;
    Student s4("Shivani", 21, 95.5f);       // Full
    s4.showInfo();

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Operator Overloading
//              (+) operator ko overload karna
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

class Vector2D {

    public:
        float x, y;

        Vector2D(float x = 0, float y = 0) {
            this->x = x;
            this->y = y;
        }

        // + operator overload → dono vectors add karo
        Vector2D operator+(const Vector2D& v) {
            return Vector2D(x + v.x, y + v.y);
        }

        // - operator overload
        Vector2D operator-(const Vector2D& v) {
            return Vector2D(x - v.x, y - v.y);
        }

        // * operator overload → scalar multiply
        Vector2D operator*(float scalar) {
            return Vector2D(x * scalar, y * scalar);
        }

        // == operator overload
        bool operator==(const Vector2D& v) const {
            return (x == v.x && y == v.y);
        }

        void show(string label = "") {
            if (!label.empty()) cout << label << " : ";
            cout << "(" << x << ", " << y << ")" << endl;
        }
};

int main() {

    Vector2D v1(3.0f, 4.0f);
    Vector2D v2(1.0f, 2.0f);

    cout << "── Operator Overloading ──"            << endl;
    v1.show("v1");
    v2.show("v2");

    Vector2D sum  = v1 + v2;
    Vector2D diff = v1 - v2;
    Vector2D scaled = v1 * 2.0f;

    sum.show   ("v1 + v2      ");
    diff.show  ("v1 - v2      ");
    scaled.show("v1 * 2       ");

    cout << "v1 == v2 : " << (v1 == v2 ? "Yes" : "No") << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Ambiguity in Overloading
//              Common Mistakes
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// ✔ Sahi overloading
void showw(int a)   { cout << "int   : " << a << endl; }
void showw(float a) { cout << "float : " << a << endl; }

int main() {

    cout << "── Overloading Calls ──"               << endl;

    showw(5);        // ✔ int version
    showw(5.5f);     // ✔ float version (f zaroori)
    // showw(5.5);      // ✔ double → implicit conversion to float

    // ── Type ko force karna ──
    cout << "\n── Explicit Type Call ──"             << endl;
    showw((int)   3.9);     // ✔ force int   → 3
    showw((float) 3);       // ✔ force float → 3.0

    // ── double by default ──
    cout << "\n── Default double ──"                << endl;
    cout << "5.5  → by default double type"         << endl;
    cout << "5.5f → float (f suffix lagao)"         << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : Overload resolution → exact, promotion, conversion
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

void f(int)            { cout << "  f(int)\n"; }
void f(double)         { cout << "  f(double)\n"; }
void f(const string&)  { cout << "  f(const string&)\n"; }

void g(long)           { cout << "  g(long)\n"; }
void g(double)         { cout << "  g(double)\n"; }

int main() {

    cout << "f(10)      →"; f(10);        // exact match
    cout << "f(3.14)    →"; f(3.14);      // exact match
    cout << "f('A')     →"; f('A');       // char → int (promotion)
    cout << "f(2.5f)    →"; f(2.5f);      // float → double (promotion)
    cout << "f(\"hi\")    →"; f("hi");      // user-defined → string

    cout << "g(5L)      →"; g(5L);        // exact
    // g(5);   ✘ ambiguous: int → long ya int → double?
    cout << "g(static_cast<long>(5)) →"; g(static_cast<long>(5));
    return 0;
}

/*
 *  Output:
 *        f(10)      →  f(int)
 *        f(3.14)    →  f(double)
 *        f('A')     →  f(int)
 *        f(2.5f)    →  f(double)
 *        f("hi")    →  f(const string&)
 *        g(5L)      →  g(long)
 *        g(static_cast<long>(5)) →  g(long)
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 10 : const overloading + nullptr vs NULL
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
using namespace std;

class Box {
    vector<int> data = {1, 2, 3};
public:
    int& at(size_t i) {                       // non-const version
        cout << "  (non-const at)\n";
        return data[i];
    }
    const int& at(size_t i) const {           // const version
        cout << "  (const at)\n";
        return data[i];
    }
};

void ptr(int)   { cout << "  ptr(int)\n"; }
void ptr(int*)  { cout << "  ptr(int*)\n"; }

int main() {

    Box b;
    b.at(0) = 10;                             // non-const chala
    const Box cb;
    int v = cb.at(1);                         // const chala
    cout << "  value = " << v << endl;

    cout << "ptr(0):\n";        ptr(0);
    cout << "ptr(nullptr):\n";  ptr(nullptr); // ✔ hamesha pointer
    return 0;
}

/*
 *  Output:
 *          (non-const at)
 *          (const at)
 *          value = 2
 *        ptr(0):
 *          ptr(int)
 *        ptr(nullptr):
 *          ptr(int*)
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 11 : extern "C" + name mangling ki jhalak
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <typeinfo>
using namespace std;

extern "C" int cStyleAdd(int a, int b) {   // C linkage → mangling nahi
    return a + b;
}

int    add(int a, int b)       { return a + b; }
double add(double a, double b) { return a + b; }

int main() {
    cout << "cStyleAdd(2, 3) = " << cStyleAdd(2, 3) << endl;
    cout << "add(2, 3)       = " << add(2, 3)       << endl;
    cout << "add(2.5, 1.5)   = " << add(2.5, 1.5)   << endl;

    // Function TYPE ka mangled naam (GCC)
    cout << "type of add(int,int) : "
         << typeid(static_cast<int(*)(int, int)>(add)).name() << endl;
    return 0;
}

/*
 *  Output:
 *        cStyleAdd(2, 3) = 5
 *        add(2, 3)       = 5
 *        add(2.5, 1.5)   = 4
 *        type of add(int,int) : PFiiiE
 *
 *  ✔ Terminal mein dekhna ho:  nm prog.exe | findstr add
 *    → _Z3addii, _Z3adddd, cStyleAdd (bina mangling)
 */
