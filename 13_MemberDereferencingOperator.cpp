/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   MEMBER DEREFERENCING OPERATORS IN C++                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Member Dereferencing Operator kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Class ke members (variables/functions) ko pointer ke
 *    zariye access karne ke liye use hote hain
 *  ✔ Yeh operators specifically C++ mein hain → C mein nahi
 *  ✔ 3 tarah ke Member Dereferencing Operators hote hain
 *
 *  ┌──────────────┬───────────────────────────────────────────────────────────┐
 *  │  Operator    │  Kaam                                                     │
 *  ├──────────────┼───────────────────────────────────────────────────────────┤
 *  │    ::*       │  Pointer-to-member DECLARE karna                          │
 *  │    .*        │  Object se pointer-to-member ACCESS karna                 │
 *  │    ->*       │  Pointer se pointer-to-member ACCESS karna                │
 *  └──────────────┴───────────────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  OPERATOR 1 :  ::*  (Pointer-to-Member Declaration)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Class ke member ka pointer DECLARE karne ke liye
 *  ✔ Yeh pointer kisi specific object se bind nahi hota
 *  ✔ Pehle declare karo, phir object ke saath use karo
 *
 *  Syntax (Data Member ka pointer):
 *        data_type ClassName ::* pointerName ;
 *
 *  Syntax (Function Member ka pointer):
 *        return_type (ClassName ::* pointerName)(parameters) ;
 *
 *  Example:
 *        class Student {
 *            public:
 *                int marks;
 *        };
 *
 *        int Student ::* ptr;    // marks ka pointer declare kiya
 *        ptr = &Student::marks;  // marks se bind kiya
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  OPERATOR 2 :  .*  (Object se Member Access)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Normal object (non-pointer) ke saath use hota hai
 *  ✔ Object aur pointer-to-member ko combine karta hai
 *  ✔ object .* pointerName → member access hota hai
 *
 *  Syntax:
 *        object .* pointerToMember ;
 *
 *  Example:
 *        Student s1;
 *        s1.marks = 95;
 *
 *        int Student ::* ptr = &Student::marks;
 *        cout << s1 .* ptr;    // 95 → s1 ka marks access hua
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║  OPERATOR 3 :  ->*  (Pointer se Member Access)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Object ka POINTER ho tab use hota hai
 *  ✔ -> aur * ka combination hai
 *  ✔ objectPointer ->* pointerToMember → member access hota hai
 *
 *  Syntax:
 *        objectPointer ->* pointerToMember ;
 *
 *  Example:
 *        Student *sPtr = &s1;
 *        cout << sPtr ->* ptr;  // 95 → pointer se marks access
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         .*  vs  ->*  COMPARISON                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌─────────────────────┬────────────────────────────────────────────────────┐
 *  │   .*                │   ->*                                              │
 *  ├─────────────────────┼────────────────────────────────────────────────────┤
 *  │ Normal object use   │ Pointer to object use karo                         │
 *  │ s1 .* ptr           │ sPtr ->* ptr                                       │
 *  │ Direct object       │ Dynamic/heap objects ke liye                       │
 *  └─────────────────────┴────────────────────────────────────────────────────┘
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         NORMAL POINTER  vs  MEMBER POINTER                               │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌─────────────────────────┬────────────────────────────────────────────────┐
 *  │  Normal Pointer         │  Member Pointer                                │
 *  ├─────────────────────────┼────────────────────────────────────────────────┤
 *  │ Kisi bhi variable ka    │ Sirf usi class ke member ka                    │
 *  │ address store karta hai │ reference store karta hai                      │
 *  │ int *p = &x;            │ int Cls::*p = &Cls::x;                         │
 *  │ Object se independent   │ Object ke saath use karna padta                │
 *  └─────────────────────────┴────────────────────────────────────────────────┘
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │               ⚠ BRACKETS ZAROORI (function member pointer)               │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        void (Student::*fp)() = &Student::show;
 *
 *        s1.*fp();       // ✘ error → () ka precedence .* se zyada
 *        (s1.*fp)();     // ✔ pehle member nikalo, phir call
 *        (sPtr->*fp)();  // ✔
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         REAL USE CASE  +  MODERN ALTERNATIVE                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Runtime par decide karna ki KAUNSA member use karein
 *        → "marks se sort karo ya age se?"  (PROGRAM 5)
 *  ✔ Callbacks / event systems / generic code
 *  ✔ Member pointer khaali bhi ho sakta hai:  ptr = nullptr;
 *
 *  Modern C++ (zyada readable):
 *        std::invoke(&Student::show, s1);       // C++17
 *        auto f = std::mem_fn(&Student::show);  f(s1);
 *        ranges::sort(v, {}, &Student::marks);  // projection
 *                                               // (44 file)
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : ::*  and  .*  Operator
//              (Data Member Pointer)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class Student {
    public:
        string name;
        int    marks;
};

int main() {

    // ::* → pointer-to-member declare karo
    int    Student ::* marksPtr = &Student :: marks;
    string Student ::* namePtr  = &Student :: name;

    // Object banao
    Student s1;
    s1.name  = "Dev";
    s1.marks = 95;

    // .* → object se member access karo
    cout << "── Using .* Operator ──"        << endl;
    cout << "Name  : " << s1 .* namePtr      << endl;  // Dev
    cout << "Marks : " << s1 .* marksPtr     << endl;  // 95

    // Doosra object bhi same pointer se access kar sakte hain
    Student s2;
    s2.name  = "Nandini";
    s2.marks = 88;

    cout << "\n── Second Object ──"          << endl;
    cout << "Name  : " << s2 .* namePtr      << endl;  // Nandini
    cout << "Marks : " << s2 .* marksPtr     << endl;  // 88

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : ->*  Operator
//              (Pointer to Object ke saath)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class Student {
    public:
        string name;
        int    marks;
};

int main() {

    // Member pointer declare karo
    int    Student ::* marksPtr = &Student :: marks;
    string Student ::* namePtr  = &Student :: name;

    // Object ka pointer banao
    Student  s1;
    s1.name  = "Dev";
    s1.marks = 78;

    Student *sPtr = &s1;    // object ka pointer

    // ->* → pointer se member access karo
    cout << "── Using ->* Operator ──"        << endl;
    cout << "Name  : " << sPtr ->* namePtr    << endl;  // Dev
    cout << "Marks : " << sPtr ->* marksPtr   << endl;  // 78

    // Heap pe object banao (new)
    Student *s2 = new Student();
    s2->name    = "Muskan";
    s2->marks   = 91;

    cout << "\n── Heap Object with ->* ──"    << endl;
    cout << "Name  : " << s2 ->* namePtr      << endl;  // Muskan
    cout << "Marks : " << s2 ->* marksPtr     << endl;  // 91

    delete s2;   // memory free karo

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Function Member Pointer
//              (Member Function ka pointer)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class Calculator {
    public:
        int add(int a, int b) {
            return a + b;
        }

        int subtract(int a, int b) {
            return a - b;
        }

        int multiply(int a, int b) {
            return a * b;
        }
};

int main() {

    // Function member pointer declare karo
    // return_type (ClassName ::* pointerName)(parameters)
    int (Calculator ::* funcPtr)(int, int);

    Calculator calc;        // normal object
    Calculator *calcPtr = &calc;   // object ka pointer

    // add() function ka pointer
    funcPtr = &Calculator :: add;
    cout << "── Function Pointer ──"                  << endl;
    cout << "Add      : " << (calc     .*  funcPtr)(10, 5) << endl; // 15
    cout << "Add (ptr): " << (calcPtr  ->* funcPtr)(10, 5) << endl; // 15

    // subtract() function ka pointer
    funcPtr = &Calculator :: subtract;
    cout << "Subtract : " << (calc     .*  funcPtr)(10, 5) << endl; // 5

    // multiply() function ka pointer
    funcPtr = &Calculator :: multiply;
    cout << "Multiply : " << (calc     .*  funcPtr)(10, 5) << endl; // 50

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Teeno Operators ek saath
//              (Complete Example)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

class Employee {
    public:
        string name;
        string dept;
        double salary;

        void showInfo() {
            cout << "Name   : " << name   << endl;
            cout << "Dept   : " << dept   << endl;
            cout << "Salary : " << salary << endl;
        }
};

int main() {

    // Data member pointers  →  ::*
    string Employee ::* namePtr   = &Employee :: name;
    string Employee ::* deptPtr   = &Employee :: dept;
    double Employee ::* salaryPtr = &Employee :: salary;

    // Function member pointer  →  ::*
    void (Employee ::* showPtr)() = &Employee :: showInfo;

    // Normal object
    Employee e1;
    e1.name   = "Dev";
    e1.dept   = "IT";
    e1.salary = 75000.0;

    // Pointer to object
    Employee *ePtr = &e1;

    cout << "── Using .* (object) ──"          << endl;
    cout << "Name   : " << e1 .* namePtr        << endl;
    cout << "Dept   : " << e1 .* deptPtr        << endl;
    cout << "Salary : " << e1 .* salaryPtr      << endl;

    cout << "\n── Using ->* (pointer) ──"       << endl;
    cout << "Name   : " << ePtr ->* namePtr     << endl;
    cout << "Dept   : " << ePtr ->* deptPtr     << endl;
    cout << "Salary : " << ePtr ->* salaryPtr   << endl;

    cout << "\n── Function via .* ──"           << endl;
    (e1   .*  showPtr)();    // .* se function call

    cout << "\n── Function via ->* ──"          << endl;
    (ePtr ->* showPtr)();    // ->* se function call

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Real use → runtime par sort field chunna
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Student {
    string name;
    int    marks;
    int    age;
};

// Kaunse member se sort karna hai → member pointer se batao
void sortBy(vector<Student>& v, int Student::*field) {
    sort(v.begin(), v.end(), [field](const Student& a, const Student& b) {
        return a.*field < b.*field;
    });
}

void print(const vector<Student>& v) {
    for (const auto& s : v)
        cout << "  " << s.name << " (marks " << s.marks
             << ", age " << s.age << ")\n";
}

int main() {
    vector<Student> cls = {{"Khushi", 82, 21}, {"Ankit", 91, 19},
                           {"Muskan", 76, 22}};

    cout << "Sort by marks:\n";
    sortBy(cls, &Student::marks);
    print(cls);

    cout << "Sort by age:\n";
    sortBy(cls, &Student::age);
    print(cls);
    return 0;
}

/*
 *  Output:
 *        Sort by marks:
 *          Muskan (marks 76, age 22)
 *          Khushi (marks 82, age 21)
 *          Ankit (marks 91, age 19)
 *        Sort by age:
 *          Ankit (marks 91, age 19)
 *          Khushi (marks 82, age 21)
 *          Muskan (marks 76, age 22)
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Brackets ka rule + std::invoke / mem_fn
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <functional>
using namespace std;

class Player {
public:
    int score = 10;
    void boost(int by) { score += by; }
    void show() const  { cout << "  score = " << score << endl; }
};

int main() {

    Player p;
    Player* pp = &p;

    void (Player::*act)(int) = &Player::boost;
    void (Player::*disp)() const = &Player::show;

    // p.*act(5);              ✘ error: () pehle chalega
    (p.*act)(5);               // ✔
    (pp->*act)(5);             // ✔
    (p.*disp)();

    // Modern tarike
    invoke(act, p, 100);                  // C++17
    auto showFn = mem_fn(&Player::show);
    showFn(p);

    // Data member pointer bhi invoke ho sakta hai
    cout << "  invoke(&Player::score, p) = "
         << invoke(&Player::score, p) << endl;

    int Player::*none = nullptr;          // khaali member pointer
    cout << "  none null? " << (none == nullptr ? "haan" : "nahi")
         << endl;
    return 0;
}

/*
 *  Output:
 *          score = 20
 *          score = 120
 *          invoke(&Player::score, p) = 120
 *          none null? haan
 */
