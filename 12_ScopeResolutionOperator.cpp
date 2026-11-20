/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                     SCOPE RESOLUTION OPERATOR  ( :: )                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Scope Resolution Operator kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ C++ mein Scope Resolution Operator →  ::  hota hai
 *  ✔ "Scope" matlab → jahan variable/function accessible hai
 *  ✔ Hidden variable ko uncover karta hai
 *  ✔ Global variable tak access deta hai jab local chhupa le
 *
 *  Syntax:
 *        :: variable_name ;          // global variable access
 *        ClassName :: member ;       // class member access
 *        ClassName :: function() {}  // function define outside class
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         USES OF SCOPE RESOLUTION OPERATOR                                │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  1) Global variable access karna jab same naam ka local ho
 *  2) Class ke bahar function define karna
 *  3) Class ki static variable access karna
 *  4) Multiple Inheritance mein conflict resolve karna
 *  5) Namespace mein use karna
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 1 : Global Variable Access  (Same name ka local ho)                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Jab local aur global dono mein same naam ho
 *  ✔ Local variable global ko "hide" kar leta hai
 *  ✔ :: lagao → global tak pahuncho
 *
 *  Example:
 *        int x = 20;         // global x
 *        int main() {
 *            int x = 10;     // local x → global x hide ho gaya
 *            cout << x;      // 10  (local)
 *            cout << ::x;    // 20  (global)
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 2 : Function Define Outside Class                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Class ke andar sirf function declare karte hain
 *  ✔ Definition bahar likhte hain → :: use karke
 *  ✔ Code organized aur readable rehta hai
 *
 *  Syntax:
 *        return_type ClassName :: functionName() {
 *            // definition here
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 3 : Static Variable of Class                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Static variable → class ka hota hai, object ka nahi
 *  ✔ Bina object banaye bhi access kar sakte hain
 *  ✔ ClassName :: staticVar se access hota hai
 *
 *  Example:
 *        class Student {
 *            public:
 *                static int count;   // static variable
 *        };
 *        cout << Student :: count;   // :: se access
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 4 : Multiple Inheritance  (Conflict Resolve)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Jab 2 parent classes mein same naam ka function ho
 *  ✔ :: se batao ki kaunsi class ka function chahiye
 *
 *  Example:
 *        class A { public: void show() { cout << "A"; } };
 *        class B { public: void show() { cout << "B"; } };
 *        class C : public A, public B {
 *            void display() {
 *                A :: show();   // A ka show()
 *                B :: show();   // B ka show()
 *            }
 *        };
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 5 : Namespace                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Namespace ek group hota hai jisme functions/variables hote hain
 *  ✔ std :: cout  →  std namespace ka cout use karo
 *  ✔ Name conflicts avoid karne ke liye use hota hai
 *
 *  Example:
 *        std :: cout << "Hello";    // std namespace ka cout
 *        std :: cin  >> x;          // std namespace ka cin
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 6 : Base class ka function call (override ke baad)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Derived class ne function override kiya, phir bhi base
 *    wala version chahiye → Base::function()
 *
 *        class Dog : public Animal {
 *            void speak() override {
 *                Animal::speak();       // pehle base wala
 *                cout << "Woof";        // phir apna
 *            }
 *        };
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  USE 7 : enum class, nested class, static function                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Color c = Color::Red;              // enum class value
 *        Outer::Inner obj;                  // nested class
 *        Math::square(5);                   // static member fn
 *        std::vector<int>::iterator it;     // class ke andar type
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                    QUICK SUMMARY  →  ::  ke saare use                    │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   SYNTAX                  KAAM
 *   ──────────────────────  ──────────────────────────────────────
 *   ::x                     global x (local ne chhupaya ho)
 *   Class::func() { }       class ke bahar function define
 *   Class::staticVar        static member access
 *   Class::staticFunc()     static function call
 *   Base::func()            base class ka version
 *   A::x / B::x             multiple inheritance conflict
 *   ns::name                namespace member
 *   Enum::Value             enum class value
 *   Outer::Inner            nested class / type
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Global vs Local Variable Access
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int x = 20;    // Global x

int main() {

    int x = 10;    // Local x → global x hide ho gaya

    {   // Inner Block
        int y = x;     // local x (10) assign hua
        int x = 30;    // inner block ka x

        cout << "── Inner Block ──"       << endl;
        cout << "y   : " << y            << endl;  // 10
        cout << "x   : " << x            << endl;  // 30 (inner)
        cout << "::x : " << ::x          << endl;  // 20 (global)
    }

    cout << "\n── Outer Block ──"         << endl;
    cout << "x   : " << x                << endl;  // 10 (local)
    cout << "::x : " << ::x              << endl;  // 20 (global)

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Function Define Outside Class
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

class Engineer {
    private:
        string name;
        int    marks;

    public:
        // Sirf declaration andar
        void setData(string n, int m);
        void showData();
};

// Definition bahar → ClassName :: functionName()
void Engineer::setData(string n, int m) {
    name  = n;
    marks = m;
}

void Engineer::showData() {
    cout << "Name  : " << name  << endl;
    cout << "Marks : " << marks << endl;
}

int main() {

    Engineer s1;
    s1.setData("Dev", 95);

    cout << "── Engineer Details ──"  << endl;
    s1.showData();

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Static Variable using ::
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class Student {
    public:
        string name;
        static int count;    // static → class ka variable

        Student(string n) {
            name = n;
            count++;         // har object bante waqt count badhao
        }

        void showCount() {
            // :: se static variable access
            cout << "Total Students : " << Student :: count << endl;
        }
};

// Static variable ko class ke bahar initialize karna zaroori
int Student :: count = 0;

int main() {

    Student s1("Dev");
    Student s2("Nandini");
    Student s3("Shivani");

    s1.showCount();              // 3

    // Bina object ke bhi access kar sakte hain
    cout << "Direct Access : " << Student :: count << endl;  // 3

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Multiple Inheritance Conflict
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class ClassA {
    public:
        void show() {
            cout << "Show from Class A" << endl;
        }
};

class ClassB {
    public:
        void show() {
            cout << "Show from Class B" << endl;
        }
};

// C → A aur B dono se inherit karta hai
class ClassC : public ClassA, public ClassB {
    public:
        void display() {
            ClassA :: show();   // A ka show() → :: se specify kiya
            ClassB :: show();   // B ka show() → :: se specify kiya
        }
};

int main() {

    ClassC obj;

    cout << "── Multiple Inheritance ──"  << endl;
    obj.display();

    // Direct bhi call kar sakte hain
    obj.ClassA :: show();
    obj.ClassB :: show();

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Namespace using ::
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>

// Custom namespace banana
namespace School {
    std::string name  = "ABC School";
    int    grade = 10;

    void showInfo() {
        std :: cout << "School : " << name  << std :: endl;
        std :: cout << "Grade  : " << grade << std :: endl;
    }
}

namespace College {
    std::string name = "XYZ College";

    void showInfo() {
        std :: cout << "College : " << name << std :: endl;
    }
}

int main() {

    // :: se specify karo kaunsa namespace chahiye
    std :: cout << "── Namespace Example ──" << std :: endl;

    School  :: showInfo();    // School namespace
    College :: showInfo();    // College namespace

    // Direct variable access
    std :: cout << "School Name  : " << School  :: name << std :: endl;
    std :: cout << "College Name : " << College :: name << std :: endl;

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Base class ka version call karna (Base::)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class Animal {
public:
    virtual ~Animal() = default;
    virtual void speak() const { cout << "  [Animal] koi awaaz\n"; }
};

class Dog : public Animal {
public:
    void speak() const override {
        Animal::speak();                 // base wala pehle
        cout << "  [Dog] Woof!\n";       // phir apna
    }
};

int main() {
    Dog d;
    cout << "d.speak():\n";
    d.speak();

    cout << "d.Animal::speak():\n";
    d.Animal::speak();                   // bahar se bhi base wala
    return 0;
}

/*
 *  Output:
 *        d.speak():
 *          [Animal] koi awaaz
 *          [Dog] Woof!
 *        d.Animal::speak():
 *          [Animal] koi awaaz
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : enum class, nested class, static function
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
using namespace std;

enum class Level { Low, High };

class Outer {
public:
    class Inner {                          // nested class
    public:
        void hello() const { cout << "Inner::hello()\n"; }
    };
    static int square(int x) { return x * x; }   // static fn
};

int main() {

    Level l = Level::High;                 // enum class → :: zaroori
    cout << "Level::High = " << static_cast<int>(l) << endl;

    Outer::Inner in;                       // nested class ka object
    in.hello();

    cout << "Outer::square(6) = " << Outer::square(6) << endl;

    vector<int> v = {1, 2, 3};
    vector<int>::size_type n = v.size();   // class ke andar ka type
    cout << "vector<int>::size_type n = " << n << endl;
    return 0;
}

/*
 *  Output:
 *        Level::High = 1
 *        Inner::hello()
 *        Outer::square(6) = 36
 *        vector<int>::size_type n = 3
 */
