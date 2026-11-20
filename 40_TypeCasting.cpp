/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             C++ CASTS  (static, dynamic, const, reinterpret)              ║
 * ║                             +  RTTI  (typeid)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  10_TypeCompatibility.cpp mein C-style cast dekha:  (int)3.7
 *  ────────────────────────────────────────────────────────────────────────────
 *  ⚠ C-style cast KUCH BHI kar deta hai, chupchaap
 *    → galti pakadna mushkil, code mein dhoondhna mushkil
 *  ✔ C++ ke 4 NAMED casts → har ek ka kaam saaf, safe
 *
 *   CAST                  KAAM                         KAB CHECK
 *   ────────────────────  ───────────────────────────  ──────────
 *   static_cast<T>        normal, "samajhdaar" convert  compile
 *   dynamic_cast<T>       polymorphic downcast (safe)  RUNTIME
 *   const_cast<T>         const hatao / lagao          compile
 *   reinterpret_cast<T>   bits ko dusre type jaisa     koi nahi ⚠
 *                         padho (low-level)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  static_cast                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Numbers ke beech:       static_cast<int>(3.7)   → 3
 *  ✔ enum ↔ int
 *  ✔ void* → T*
 *  ✔ Upcast (Derived* → Base*)    → hamesha safe
 *  ⚠ Downcast (Base* → Derived*)  → compile hoga, lekin agar
 *    object asal mein Derived nahi hai → UNDEFINED BEHAVIOUR
 *  ✘ Unrelated pointers (int* → double*) → compile error ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  dynamic_cast                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Base* → Derived* SAFE downcast (runtime par check)
 *  ✔ Class POLYMORPHIC honi chahiye (kam se kam ek virtual fn)
 *        Pointer fail → nullptr
 *        Reference fail → std::bad_cast exception
 *  ⚠ Runtime cost hai → zyada use = design problem
 *    (virtual functions se kaam ho sakta hai?)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  const_cast                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Sirf const / volatile hatane ya lagane ke liye
 *  ✔ Use: purani C API jo char* leti hai par likhti nahi
 *  ⚠ Asal mein const object ko badla → UNDEFINED BEHAVIOUR
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  reinterpret_cast                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Pointer ↔ integer, pointer ↔ unrelated pointer
 *  ✔ Use: binary file I/O, hardware registers, hashing address
 *  ⚠ Sabse KHATARNAK. Portable nahi.
 *  ✔ Bits copy karne ka safe tarika → std::bit_cast (C++20)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  RTTI  (Run-Time Type Information)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        #include <typeinfo>
 *        typeid(x).name()          // type ka naam (compiler-specific)
 *        typeid(*basePtr) == typeid(Derived)
 *
 *  ✔ Polymorphic object par → ASLI (dynamic) type batata hai
 *  ✔ Non-polymorphic par → static type
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  kab kaunsa?                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                         USE
 *   ────────────────────────────────  ──────────────────────────
 *   double → int, int → enum          static_cast
 *   Base* → Derived* (pakka pata)     static_cast
 *   Base* → Derived* (pata nahi)      dynamic_cast
 *   const hatana (C API)              const_cast
 *   bytes / address level kaam        reinterpret_cast
 *   float ke bits int mein            std::bit_cast (C++20)
 *   C-style (int)x                    ✘ avoid
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.1 : static_cast → numbers, enum, void*                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

enum class Color { Red = 1, Green = 2 };

int main() {

    double d = 9.87;
    int    i = static_cast<int>(d);             // decimal cut
    cout << "double → int   : " << i << endl;

    int a = 7, b = 2;
    cout << "7 / 2          : " << a / b << endl;
    cout << "7 / 2 (double) : " << static_cast<double>(a) / b << endl;

    Color c = static_cast<Color>(2);
    cout << "int → enum     : " << static_cast<int>(c) << endl;

    char ch = static_cast<char>(65);
    cout << "int → char     : " << ch << endl;

    int  x  = 42;
    void* vp = &x;
    int*  ip = static_cast<int*>(vp);           // void* → int*
    cout << "void* → int*   : " << *ip << endl;

    // double* dp = static_cast<double*>(&x);   ✘ compile error ✔
    return 0;
}

/*
 *  Output:
 *        double → int   : 9
 *        7 / 2          : 3
 *        7 / 2 (double) : 3.5
 *        int → enum     : 2
 *        int → char     : A
 *        void* → int*   : 42
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.2 : Upcast vs downcast (static vs dynamic)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

class Animal {
public:
    virtual ~Animal() = default;               // polymorphic
    virtual void speak() const { cout << "..." << endl; }
};
class Dog : public Animal {
public:
    void speak() const override { cout << "Woof" << endl; }
    void fetch() const { cout << "Dog ball laaya" << endl; }
};
class Cat : public Animal {
public:
    void speak() const override { cout << "Meow" << endl; }
};

int main() {

    Dog d;
    Animal* a = &d;                            // upcast → implicit, safe
    a->speak();

    Animal* animals[] = {new Dog, new Cat};
    for (Animal* p : animals) {
        // dynamic_cast → runtime check
        if (Dog* dog = dynamic_cast<Dog*>(p)) {
            dog->fetch();
        } else {
            cout << "ye Dog nahi hai → nullptr mila" << endl;
        }
    }
    for (Animal* p : animals) delete p;
    return 0;
}

/*
 *  Output:
 *        Woof
 *        Dog ball laaya
 *        ye Dog nahi hai → nullptr mila
 *
 *  ⚠ static_cast<Dog*>(catPtr) bhi compile ho jaata, lekin
 *    fetch() call karna UNDEFINED BEHAVIOUR hota
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.3 : dynamic_cast with reference → bad_cast                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <typeinfo>
using namespace std;

struct Base { virtual ~Base() = default; };
struct A : Base {};
struct B : Base {};

void check(Base& obj) {
    try {
        A& a = dynamic_cast<A&>(obj);          // reference → null nahi
        (void)a;                               // ho sakta, throw karega
        cout << "A mila ✔" << endl;
    } catch (const bad_cast& e) {
        cout << "bad_cast: ye A nahi hai" << endl;
    }
}

int main() {
    A a; B b;
    check(a);
    check(b);
    return 0;
}

/*
 *  Output:
 *        A mila ✔
 *        bad_cast: ye A nahi hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.4 : const_cast                                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstring>
using namespace std;

// Purani C-style API: const nahi likha, lekin badalti bhi nahi
size_t legacyLength(char* s) { return strlen(s); }

int main() {

    const char* msg = "Hello";
    // legacyLength(msg);                      ✘ error: const char*
    cout << "length = " << legacyLength(const_cast<char*>(msg)) << endl;

    int value = 10;                            // asal mein const NAHI
    const int& ref = value;
    const_cast<int&>(ref) = 20;                // ✔ theek hai
    cout << "value  = " << value << endl;

    // ⚠ const int real = 5;
    //   const_cast<int&>(real) = 6;   → UNDEFINED BEHAVIOUR
    return 0;
}

/*
 *  Output:
 *        length = 5
 *        value  = 20
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.5 : reinterpret_cast + bit_cast                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstdint>
#include <bit>
#include <iomanip>
using namespace std;

int main() {

    // 1. Pointer → integer (address as number)
    int x = 100;
    uintptr_t addr = reinterpret_cast<uintptr_t>(&x);
    cout << "address as int : 0x" << hex << addr << dec << endl;

    // 2. Object ke bytes dekhna
    uint32_t n = 0x11223344;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&n);
    cout << "bytes in memory: ";
    for (int i = 0; i < 4; ++i)
        cout << hex << setw(2) << setfill('0') << +bytes[i] << " ";
    cout << dec << (bytes[0] == 0x44 ? " (little-endian)" : " (big)")
         << endl;

    // 3. float ke bits → C++20 bit_cast (safe, no UB)
    float f = 1.0f;
    uint32_t bits = bit_cast<uint32_t>(f);
    cout << "1.0f bits      : 0x" << hex << bits << dec << endl;

    return 0;
}

/*
 *  Output:
 *        address as int : 0x5ffe8c        (alag hoga)
 *        bytes in memory: 44 33 22 11  (little-endian)
 *        1.0f bits      : 0x3f800000
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.6 : RTTI → typeid                                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <typeinfo>
#include <string>
using namespace std;

struct Shape  { virtual ~Shape() = default; };
struct Circle : Shape {};
struct Plain  {};                              // non-polymorphic
struct PlainChild : Plain {};

int main() {

    int i = 5; double d = 2.5; string s = "x";
    cout << "typeid(int)    : " << typeid(i).name() << endl;
    cout << "typeid(double) : " << typeid(d).name() << endl;
    cout << boolalpha;
    cout << "i is int?      : " << (typeid(i) == typeid(int)) << endl;

    Circle c;
    Shape& sh = c;
    cout << "polymorphic → dynamic type Circle? "
         << (typeid(sh) == typeid(Circle)) << endl;

    PlainChild pc;
    Plain& pl = pc;
    cout << "non-polymorphic → sirf static type Plain? "
         << (typeid(pl) == typeid(Plain)) << endl;
    return 0;
}

/*
 *  Output (GCC naam "mangled" deta hai):
 *        typeid(int)    : i
 *        typeid(double) : d
 *        i is int?      : true
 *        polymorphic → dynamic type Circle? true
 *        non-polymorphic → sirf static type Plain? true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 40.7 : C-style cast ka khatra                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

struct A { int x = 1; };
struct B { double y = 2.0; };

int main() {

    A a;
    // C-style: koi error nahi, chupchaap galat kaam
    B* bad = (B*)&a;                           // ✘ dangerous
    (void)bad;

    // C++ cast: compiler rok deta hai
    // B* safe = static_cast<B*>(&a);          ✘ compile error ✔

    // Narrowing bhi pakdo → brace init
    double big = 3.99;
    // int n{big};                             ✘ error: narrowing
    int n = static_cast<int>(big);             // ✔ explicit, saaf
    cout << "n = " << n << endl;

    cout << "✔ Rule: (Type)x ki jagah named casts likho\n";
    return 0;
}

/*
 *  Output:
 *        n = 3
 *        ✔ Rule: (Type)x ki jagah named casts likho
 */
