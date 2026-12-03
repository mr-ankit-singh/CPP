/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║         C++ CASTS  (static, dynamic, const, reinterpret)  +  RTTI         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a cast?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a cast is an instruction to treat a value as a
 *    DIFFERENT type (convert 3.7 to int, a Base* to a Derived* …).
 *  ✔ 10_TypeCompatibility.cpp me C-style cast dekha:  (int)3.7
 *    ⚠ Problem: C-style cast KUCH BHI kar deta hai, chupchaap — safe
 *    conversion bhi, aur khatarnak "bits ko zabardasti doosra type
 *    maano" bhi. Galti pakadna mushkil, code me dhoondhna bhi mushkil.
 *  ✔ C++ ne 4 NAMED casts diye — har ek ka ek hi kaam, naam se pata
 *    chal jaata hai kya ho raha hai, aur galat use par compiler rokta hai.
 *
 *  Syntax (same shape for all four):
 *        xxx_cast<NewType>(expression)
 *        static_cast<int>(3.7)          // → 3
 *
 *   CAST                 EASY MEANING                          CHECKED
 *   ───────────────────  ────────────────────────────────────  ──────────
 *   static_cast<T>       normal, sensible conversions          compile
 *   dynamic_cast<T>      safe "is this Base really a Derived?" RUN time
 *   const_cast<T>        add / remove const                    compile
 *   reinterpret_cast<T>  read the same bits as another type    nothing ⚠
 *                        (low-level, dangerous)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  static_cast  —  the everyday cast                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: static_cast does conversions that make sense and that
 *    the compiler can check at compile time.
 *
 *  Syntax:
 *        static_cast<int>(3.7)              // 3   (decimal part dropped)
 *        static_cast<double>(a) / b         // real division, not integer
 *        static_cast<Color>(2)              // int → enum
 *        static_cast<int*>(voidPtr)         // void* → T*
 *        static_cast<Base*>(derivedPtr)     // upcast (always safe)
 *
 *  ✔ Compiler rokta hai jab conversion bekaar ho:
 *        static_cast<double*>(&someInt)    ✘ compile error  (good!)
 *  ⚠ Downcast (Base* → Derived*) compile ho jaata hai, par agar object
 *    asal me Derived NAHI hai → UNDEFINED BEHAVIOUR. Pakka pata ho tabhi.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  UPCAST vs DOWNCAST  —  the picture                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *                   ┌──────────┐
 *                   │  Animal  │   ▲ UPCAST: Dog* → Animal*
 *                   └────△─────┘   │ always safe (a Dog IS an Animal)
 *               ┌───────┴───────┐  │ happens automatically
 *          ┌────┴───┐      ┌────┴───┐
 *          │  Dog   │      │  Cat   │   ▼ DOWNCAST: Animal* → Dog*
 *          └────────┘      └────────┘     only safe if the object
 *                                         REALLY is a Dog → check it!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  dynamic_cast  —  the SAFE downcast                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: dynamic_cast checks at RUN time whether a base-class
 *    pointer / reference really points to the derived type you want.
 *
 *  Syntax:
 *        Dog* d = dynamic_cast<Dog*>(animalPtr);   // pointer form
 *        if (d) { ...it IS a Dog... }              // nullptr if not
 *
 *        Dog& r = dynamic_cast<Dog&>(animalRef);   // reference form
 *                                                  // throws bad_cast
 *
 *  ✔ The class must be POLYMORPHIC (have at least one virtual function)
 *    — the object needs type information at run time
 *  ⚠ It has a run-time cost. Bahut zyada dynamic_cast = design smell:
 *    aksar ek virtual function us kaam ko better karta hai.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  const_cast  —  only for const                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: const_cast adds or removes const (or volatile). It
 *    can't change the type in any other way.
 *
 *  Syntax:
 *        char* p = const_cast<char*>(constCharPtr);
 *
 *  ✔ Real use: an old C function takes char* but never writes to it,
 *    and you have a const char*
 *  ⚠ If the object was REALLY created const, modifying it after
 *    const_cast = UNDEFINED BEHAVIOUR
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  reinterpret_cast  —  "same bits, different type"                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: reinterpret_cast tells the compiler to read the SAME
 *    memory as a completely different type. No conversion, no checks.
 *
 *  Syntax:
 *        uintptr_t n = reinterpret_cast<uintptr_t>(ptr);    // address → number
 *        auto bytes = reinterpret_cast<unsigned char*>(&obj); // see raw bytes
 *
 *  ✔ Uses: binary file I/O, hardware registers, looking at raw bytes
 *  ⚠ The MOST dangerous cast; results can differ between machines
 *  ✔ To copy the bits of one type into another safely → std::bit_cast
 *    (C++20)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  RTTI  —  Run-Time Type Information  (typeid)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        #include <typeinfo>
 *        typeid(x).name()                  // type name (compiler-specific)
 *        typeid(*basePtr) == typeid(Dog)   // compare types
 *
 *  ✔ On a polymorphic object → the REAL (dynamic) type
 *  ✔ On a non-polymorphic object → only the declared (static) type
 *  ✔ GCC prints short "mangled" names: int → "i", double → "d"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   WHICH CAST WHEN?                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Need a cast?
 *          ├─ numbers / enum / void* / upcast ........... static_cast
 *          ├─ Base* → Derived*
 *          │     ├─ 100% sure of the real type ......... static_cast
 *          │     └─ not sure ........................... dynamic_cast
 *          ├─ only add / remove const .................. const_cast
 *          ├─ raw bytes / addresses .................... reinterpret_cast
 *          ├─ copy float bits into an int .............. std::bit_cast
 *          └─ C-style (Type)x .......................... ✘ avoid
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.1 : static_cast -> numbers, enum, void*                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

enum class Color { Red = 1, Green = 2 };

int main() {

    double d = 9.87;
    int    i = static_cast<int>(d);             // decimal part dropped
    cout << i << endl;                          // 9

    int a = 7, b = 2;
    cout << a / b << endl;                      // 3     (integer division)
    cout << static_cast<double>(a) / b << endl; // 3.5   (real division)

    Color c = static_cast<Color>(2);            // int → enum
    cout << static_cast<int>(c) << endl;        // 2

    cout << static_cast<char>(65) << endl;      // A

    int   x  = 42;
    void* vp = &x;
    int*  ip = static_cast<int*>(vp);           // void* → int*
    cout << *ip << endl;                        // 42

    // double* dp = static_cast<double*>(&x);   ✘ compile error (good!)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.2 : upcast is automatic, downcast needs dynamic_cast          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

class Animal {
public:
    virtual ~Animal() = default;               // makes it polymorphic
    virtual void speak() const { cout << "..." << endl; }
};
class Dog : public Animal {
public:
    void speak() const override { cout << "Woof" << endl; }
    void fetch() const { cout << "Dog brought the ball" << endl; }
};
class Cat : public Animal {
public:
    void speak() const override { cout << "Meow" << endl; }
};

int main() {

    Dog d;
    Animal* a = &d;                            // upcast: automatic, safe
    a->speak();                                // Woof

    Animal* animals[] = {new Dog, new Cat};
    for (Animal* p : animals) {
        if (Dog* dog = dynamic_cast<Dog*>(p))  // run-time check
            dog->fetch();
        else
            cout << "not a Dog -> got nullptr" << endl;
    }
    // Dog brought the ball
    // not a Dog -> got nullptr
    for (Animal* p : animals) delete p;
    return 0;
}
// ⚠ static_cast<Dog*>(catPtr) would ALSO compile — and calling fetch()
//   on it would be undefined behaviour


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.3 : dynamic_cast with a reference -> bad_cast                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <typeinfo>
using namespace std;

struct Base { virtual ~Base() = default; };
struct A : Base {};
struct B : Base {};

void check(Base& obj) {
    try {
        A& a = dynamic_cast<A&>(obj);          // a reference can't be null,
        (void)a;                               // so failure THROWS
        cout << "it is an A" << endl;
    } catch (const bad_cast&) {
        cout << "bad_cast: not an A" << endl;
    }
}

int main() {
    A a; B b;
    check(a);                                  // it is an A
    check(b);                                  // bad_cast: not an A
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.4 : const_cast                                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstring>
#include <iostream>
using namespace std;

size_t legacyLength(char* s) { return strlen(s); }  // old C API: no const,
                                                    // but doesn't modify
int main() {

    const char* msg = "Hello";
    // legacyLength(msg);                      ✘ error: const char*
    cout << legacyLength(const_cast<char*>(msg)) << endl;   // 5

    int value = 10;                            // NOT really const
    const int& ref = value;
    const_cast<int&>(ref) = 20;                // ✔ fine
    cout << value << endl;                     // 20

    // ⚠ const int real = 5;
    //   const_cast<int&>(real) = 6;   → UNDEFINED BEHAVIOUR
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.5 : reinterpret_cast + bit_cast                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <bit>
#include <cstdint>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {

    int x = 100;
    uintptr_t addr = reinterpret_cast<uintptr_t>(&x);   // address → number
    cout << "address: 0x" << hex << addr << dec << endl;
    // address: 0x5ffe8c   (differs every run)

    uint32_t n = 0x11223344;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&n);
    for (int i = 0; i < 4; ++i)
        cout << hex << setw(2) << setfill('0') << +bytes[i] << " ";
    cout << dec << (bytes[0] == 0x44 ? "(little-endian)" : "(big-endian)")
         << endl;                              // 44 33 22 11 (little-endian)

    float f = 1.0f;
    uint32_t bits = bit_cast<uint32_t>(f);     // C++20: safe bit copy
    cout << "1.0f bits: 0x" << hex << bits << dec << endl;  // 0x3f800000
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.6 : RTTI -> typeid                                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <typeinfo>
using namespace std;

struct Shape  { virtual ~Shape() = default; };
struct Circle : Shape {};
struct Plain  {};                              // non-polymorphic
struct PlainChild : Plain {};

int main() {

    int i = 5; double d = 2.5;
    cout << typeid(i).name() << " " << typeid(d).name() << endl;   // i d
    cout << boolalpha << (typeid(i) == typeid(int)) << endl;       // true

    Circle c;
    Shape& sh = c;                             // polymorphic → REAL type
    cout << (typeid(sh) == typeid(Circle)) << endl;                // true

    PlainChild pc;
    Plain& pl = pc;                            // non-polymorphic → only
    cout << (typeid(pl) == typeid(Plain)) << endl;  // true (static type)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.7 : why C-style casts are dangerous                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

struct A { int x = 1; };
struct B { double y = 2.0; };

int main() {

    A a;
    B* bad = (B*)&a;                           // ✘ C-style: no error at all,
    (void)bad;                                 //   silently wrong

    // B* safe = static_cast<B*>(&a);          ✘ C++ cast: compile error ✔

    double big = 3.99;
    // int n{big};                             ✘ brace init blocks narrowing
    int n = static_cast<int>(big);             // ✔ explicit and visible
    cout << "n = " << n << endl;               // n = 3
    return 0;
}
// ✔ Rule: write a named cast instead of (Type)x — it says WHAT you mean
//   and the compiler can stop the dangerous ones
