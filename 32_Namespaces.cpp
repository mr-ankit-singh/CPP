/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             NAMESPACES IN C++                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Namespace kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Naamon ka "folder" → same naam ke functions / variables
 *    alag namespace mein rakh sakte ho
 *  ✔ Bade projects / libraries mein NAME CLASH se bachata hai
 *  ✔ Standard library sab kuch  std  namespace mein rakhti hai
 *
 *  Problem:
 *        libA.h →  void print();
 *        libB.h →  void print();     ✘ dono include = clash!
 *  Solution:
 *        namespace A { void print(); }
 *        namespace B { void print(); }
 *        A::print();  B::print();    ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DEFINE  &  ACCESS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        namespace Math {
 *            const double PI = 3.14159;
 *            double area(double r) { return PI * r * r; }
 *        }
 *
 *        Math::area(2.0);                 // :: se access
 *
 *  ✔ Same namespace kai jagah / files mein khol sakte ho
 *    (open namespace → baad mein aur cheezein add)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  using  KE 3 TARIKE                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA                    MATLAB
 *   ────────────────────────  ───────────────────────────────────
 *   std::cout                 poora naam (sabse safe) ✔
 *   using std::cout;          sirf cout laao (using declaration)
 *   using namespace std;      SAB kuch laao (using directive)
 *
 *  ⚠ HEADER file mein  "using namespace std;"  KABHI mat likho
 *    → jo bhi include karega uske saare naam gande ho jaayenge
 *  ✔ .cpp file / function ke andar likhna theek hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  NESTED  &  ALIAS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        namespace Company { namespace Project { ... } }
 *        namespace Company::Project { ... }      // C++17 short
 *
 *        namespace CP = Company::Project;         // alias
 *        namespace fs = std::filesystem;          // famous example
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  ANONYMOUS (unnamed) NAMESPACE                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        namespace { int helper = 5; }
 *
 *  ✔ Andar ki cheezein SIRF ISI .cpp file mein dikhti hain
 *  ✔ "static global" ka modern replacement ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  inline NAMESPACE  (versioning)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        namespace Lib {
 *            inline namespace v2 { void f(); }   // default
 *            namespace v1        { void f(); }
 *        }
 *        Lib::f();      → v2::f()   Lib::v1::f() → purana
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  ADL  (Argument Dependent Lookup)                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Function ko namespace bina likhe call kar sakte ho agar
 *    ARGUMENT usi namespace ka ho
 *        std::cout << x;   → operator<< ko std:: nahi likhna pada
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.1 : Name clash ka solution                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

namespace English {
    void greet() { cout << "Hello!" << endl; }
}

namespace Hindi {
    void greet() { cout << "Namaste!" << endl; }
}

int main() {
    English::greet();          // same naam, alag namespace
    Hindi::greet();
    return 0;
}

/*
 *  Output:
 *        Hello!
 *        Namaste!
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.2 : Variables, functions, class in namespace                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

namespace Geometry {
    const double PI = 3.14159;

    double circleArea(double r) { return PI * r * r; }

    struct Point {
        double x, y;
        void show() const { cout << "(" << x << ", " << y << ")\n"; }
    };
}

// Namespace ko dobara khol kar aur add karo
namespace Geometry {
    double square(double s) { return s * s; }
}

int main() {
    cout << "PI      = " << Geometry::PI << endl;
    cout << "area(2) = " << Geometry::circleArea(2) << endl;
    cout << "sq(4)   = " << Geometry::square(4) << endl;

    Geometry::Point p{3, 4};
    p.show();
    return 0;
}

/*
 *  Output:
 *        PI      = 3.14159
 *        area(2) = 12.5664
 *        sq(4)   = 16
 *        (3, 4)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.3 : using declaration vs using directive                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>

namespace Shop {
    std::string name = "Gupta Store";
    int discount = 10;
}

int main() {

    // 1. Poora naam
    std::cout << Shop::name << std::endl;

    // 2. Using declaration → sirf ek naam
    using std::cout;
    using std::endl;
    cout << "discount = " << Shop::discount << "%" << endl;

    // 3. Using directive (sirf is block mein)
    {
        using namespace Shop;
        cout << name << " → " << discount << "% off" << endl;
    }

    return 0;
}

/*
 *  Output:
 *        Gupta Store
 *        discount = 10%
 *        Gupta Store → 10% off
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.4 : using namespace std ka nuksaan                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <algorithm>

using namespace std;

// Apna "count" function → std::count se clash ho sakta hai
int counter = 0;

int myMax(int a, int b) { return a > b ? a : b; }

int main() {

    // ✘ Agar apna function "max" ya "count" naam se banaate aur
    //   using namespace std lagaya hota, toh call AMBIGUOUS ho
    //   jaati (22 file mein "negate" ke saath yahi hua tha)

    cout << "std::max(3, 7) = " << std::max(3, 7) << endl;
    cout << "myMax(3, 7)    = " << myMax(3, 7)    << endl;

    // ✔ Best practice: bade projects mein std:: likho
    return 0;
}

/*
 *  Output:
 *        std::max(3, 7) = 7
 *        myMax(3, 7)    = 7
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.5 : Nested namespace + alias                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

namespace Company {
    namespace Payroll {
        double tax(double salary) { return salary * 0.1; }
    }
}

namespace Company::HR {                 // C++17 short syntax
    void hire() { cout << "Hired!" << endl; }
}

int main() {
    cout << "tax = " << Company::Payroll::tax(50000) << endl;

    namespace PR = Company::Payroll;    // alias
    cout << "tax = " << PR::tax(80000) << endl;

    Company::HR::hire();
    return 0;
}

/*
 *  Output:
 *        tax = 5000
 *        tax = 8000
 *        Hired!
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.6 : Anonymous namespace + inline namespace                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

namespace {                              // sirf is file ke liye
    int secret = 42;
    void helper() { cout << "helper chala, secret = " << secret << endl; }
}

namespace Api {
    namespace v1 {
        void version() { cout << "API v1 (purana)" << endl; }
    }
    inline namespace v2 {                // default version
        void version() { cout << "API v2 (naya)" << endl; }
    }
}

int main() {
    helper();                            // seedha call (bina naam)
    Api::version();                      // inline → v2
    Api::v1::version();                  // purana explicitly
    return 0;
}

/*
 *  Output:
 *        helper chala, secret = 42
 *        API v2 (naya)
 *        API v1 (purana)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 32.7 : ADL (Argument Dependent Lookup)                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

namespace Bank {
    struct Account { int balance; };
    void print(const Account& a) {
        cout << "Balance: " << a.balance << endl;
    }
    ostream& operator<<(ostream& os, const Account& a) {
        return os << "[Account " << a.balance << "]";
    }
}

int main() {
    Bank::Account acc{5000};

    print(acc);              // Bank:: nahi likha → ADL ne dhoonda
    cout << acc << endl;     // operator<< bhi ADL se mila
    return 0;
}

/*
 *  Output:
 *        Balance: 5000
 *        [Account 5000]
 */
