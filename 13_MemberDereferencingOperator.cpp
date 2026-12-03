/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            MEMBER DEREFERENCING OPERATORS  ( ::*   .*   ->* )             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The idea in one picture
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A normal pointer says "the value is at THIS address".
 *  ✔ A POINTER TO MEMBER says "use THIS member" — like choosing a
 *    COLUMN of a table, without choosing the ROW (object) yet.
 *
 *                       name       marks     ← columns (members)
 *                     ┌──────────┬─────────┐
 *        s1  (row) →  │ "Dev"    │   95    │
 *        s2  (row) →  │ "Nandini"│   88    │
 *                     └──────────┴─────────┘
 *                                  ▲
 *        int Student::* p = &Student::marks;     ← p = "the marks column"
 *
 *        s1.*p  → 95        s2.*p  → 88          ← pick a row, get the value
 *
 *  ✔ Simple words me: member pointer kisi OBJECT ka address nahi rakhta,
 *    sirf ye yaad rakhta hai ki "kaunsa member". Object tum use karte
 *    waqt dete ho.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE THREE OPERATORS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   OPERATOR   USED FOR                          EXAMPLE
 *   ────────   ────────────────────────────────  ─────────────────────────
 *   ::*        DECLARE a pointer to a member     int Student::* p;
 *   .*         use it with an OBJECT             s1.*p
 *   ->*        use it with a POINTER to object   sPtr->*p
 *
 *  ✔ These exist only in C++ (not in C)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  POINTER TO A DATA MEMBER                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a pointer to a data member identifies ONE member
 *    variable of a class (for example "marks"), for ANY object of that
 *    class.
 *
 *  Syntax:
 *        type ClassName::* pointerName = &ClassName::member;
 *
 *        int    Student::* marksPtr = &Student::marks;
 *        string Student::* namePtr  = &Student::name;
 *
 *        s1.*marksPtr          // marks of s1    (object)
 *        sPtr->*marksPtr       // marks of *sPtr (pointer to object)
 *        s1.*marksPtr = 100;   // can also WRITE through it
 *
 *  Reading the declaration
 *  ────────────────────────────────────────────────────────────────────────────
 *        int   Student::*   marksPtr
 *        ───   ──────────   ────────
 *         │        │            └── the variable's name
 *         │        └─────────────── "pointer to a member of Student"
 *         └──────────────────────── the member's type is int
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  POINTER TO A MEMBER FUNCTION                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a pointer to a member function identifies one method
 *    of a class. To call it you must also give an object (because the
 *    method needs `this`).
 *
 *  Syntax:
 *        return_type (ClassName::* name)(parameter_types) = &ClassName::fn;
 *
 *        int (Calculator::* op)(int, int) = &Calculator::add;
 *        (calc.*op)(10, 5);        // with an object
 *        (calcPtr->*op)(10, 5);    // with a pointer to an object
 *
 *  ⚠ Brackets are compulsory when calling:
 *        calc.*op(10, 5);     ✘ error: () binds tighter than .*
 *        (calc.*op)(10, 5);   ✔ first "pick the method", then call it
 *  ⚠ For a const method, the pointer type also needs const:
 *        void (Player::* disp)() const = &Player::show;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  .*  vs  ->*                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   .*                                  ->*
 *   ──────────────────────────────────  ──────────────────────────────────
 *   left side is an OBJECT              left side is a POINTER to an object
 *   s1.*ptr                             sPtr->*ptr
 *   like  s1.member                     like  sPtr->member
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  NORMAL POINTER  vs  MEMBER POINTER                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NORMAL POINTER  (int* p)            MEMBER POINTER  (int Cls::* p)
 *   ──────────────────────────────────  ──────────────────────────────────
 *   stores a real memory address        stores "which member" (an offset)
 *   usable on its own: *p               needs an object: obj.*p
 *   int* p = &x;                        int Cls::* p = &Cls::x;
 *   can point to any int anywhere       only to int members of Cls
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  WHERE IS THIS USEFUL?  +  MODERN ALTERNATIVES                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Choose at RUN TIME which member to use:
 *        "sort students by marks OR by age"  → PROGRAM 13.5
 *  ✔ Generic code, callbacks, event tables, serialization
 *  ✔ A member pointer can be empty:  ptr = nullptr;
 *
 *  Modern, more readable ways:
 *        std::invoke(&Student::show, s1);        // C++17: calls anything
 *        std::invoke(&Student::marks, s1);       // reads a data member
 *        auto f = std::mem_fn(&Student::show);   f(s1);
 *        ranges::sort(v, {}, &Student::marks);   // "projection" (file 44)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 13.1 : ::* and .* -> pointer to a data member                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    string name;
    int    marks;
};

int main() {

    int    Student::* marksPtr = &Student::marks;   // "the marks column"
    string Student::* namePtr  = &Student::name;    // "the name column"

    Student s1{"Dev", 95};
    Student s2{"Nandini", 88};

    cout << s1.*namePtr << " " << s1.*marksPtr << endl;    // Dev 95
    cout << s2.*namePtr << " " << s2.*marksPtr << endl;    // Nandini 88
    // same pointers, different objects ✔

    s2.*marksPtr = 90;                              // writing works too
    cout << s2.marks << endl;                       // 90
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 13.2 : ->* -> through a pointer to the object                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

class Student {
public:
    string name;
    int    marks;
};

int main() {

    int    Student::* marksPtr = &Student::marks;
    string Student::* namePtr  = &Student::name;

    Student s1{"Dev", 78};
    Student* sPtr = &s1;                            // pointer to an object
    cout << sPtr->*namePtr << " " << sPtr->*marksPtr << endl;  // Dev 78

    auto s2 = make_unique<Student>(Student{"Muskan", 91});     // heap object
    Student* raw = s2.get();
    cout << raw->*namePtr << " " << raw->*marksPtr << endl;    // Muskan 91
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 13.3 : pointer to a member FUNCTION                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

class Calculator {
public:
    int add(int a, int b)      { return a + b; }
    int subtract(int a, int b) { return a - b; }
    int multiply(int a, int b) { return a * b; }
};

int main() {

    int (Calculator::* op)(int, int);       // declare: return (Cls::*)(args)

    Calculator calc;
    Calculator* calcPtr = &calc;

    op = &Calculator::add;
    cout << (calc.*op)(10, 5) << endl;      // 15   (object + .*)
    cout << (calcPtr->*op)(10, 5) << endl;  // 15   (pointer + ->*)

    op = &Calculator::subtract;
    cout << (calc.*op)(10, 5) << endl;      // 5

    op = &Calculator::multiply;
    cout << (calc.*op)(10, 5) << endl;      // 50
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 13.4 : all three operators together                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Employee {
public:
    string name;
    string dept;
    double salary;
    void showInfo() {
        cout << "  " << name << " | " << dept << " | " << salary << endl;
    }
};

int main() {

    string Employee::* namePtr   = &Employee::name;      // ::*
    double Employee::* salaryPtr = &Employee::salary;
    void (Employee::* showPtr)() = &Employee::showInfo;  // ::* (function)

    Employee e1{"Dev", "IT", 75000};
    Employee* ePtr = &e1;

    cout << e1.*namePtr << " earns " << e1.*salaryPtr << endl;
    // Dev earns 75000
    ePtr->*salaryPtr += 5000;                            // ->* write
    cout << ePtr->*namePtr << " now earns " << e1.salary << endl;
    // Dev now earns 80000

    (e1.*showPtr)();                        //   Dev | IT | 80000
    (ePtr->*showPtr)();                     //   Dev | IT | 80000
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 13.5 : real use -> choose the sort field at run time             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    string name;
    int    marks;
    int    age;
};

void sortBy(vector<Student>& v, int Student::* field) {     // which column?
    sort(v.begin(), v.end(), [field](const Student& a, const Student& b) {
        return a.*field < b.*field;
    });
}

void print(const vector<Student>& v) {
    for (const auto& s : v) cout << s.name << " ";
    cout << endl;
}

int main() {
    vector<Student> cls = {{"Khushi", 82, 21}, {"Ankit", 91, 19},
                           {"Muskan", 76, 22}};

    sortBy(cls, &Student::marks);
    print(cls);                         // Muskan Khushi Ankit   (by marks)
    sortBy(cls, &Student::age);
    print(cls);                         // Ankit Khushi Muskan   (by age)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 13.6 : the bracket rule + std::invoke / std::mem_fn              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <functional>
#include <iostream>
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

    void (Player::* act)(int) = &Player::boost;
    void (Player::* disp)() const = &Player::show;      // const method

    // p.*act(5);                ✘ error: () runs before .*
    (p.*act)(5);                 // ✔
    (pp->*act)(5);               // ✔
    (p.*disp)();                 //   score = 20

    invoke(act, p, 100);         // C++17: no brackets puzzle
    auto showFn = mem_fn(&Player::show);
    showFn(p);                   //   score = 120

    cout << "  " << invoke(&Player::score, p) << endl;  //   120

    int Player::* none = nullptr;                       // empty member ptr
    cout << "  " << (none == nullptr ? "empty" : "set") << endl;  //   empty
    return 0;
}
