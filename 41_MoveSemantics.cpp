/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            MOVE SEMANTICS,  RULE OF 0/3/5,  PERFECT FORWARDING            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Problem kya tha? (C++03)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Bade object (1 GB vector) ko return / pass karne par
 *    poori COPY banti thi, chahe original turant mar jaaye
 *
 *        vector<int> make() { vector<int> v(1e9); return v; }
 *        auto x = make();    // C++03: 1 GB copy  😱
 *
 *  Solution (C++11) → MOVE:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Copy  = ghar ka saara saamaan naya khareedna
 *  ✔ Move  = sirf ghar ki CHAABI de dena (pointer swap)
 *  ✔ Jo object waise bhi khatam hone wala hai, uske resources
 *    "chura" lo → O(1)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  lvalue  vs  rvalue                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE     MATLAB                         EXAMPLE
 *   ───────  ─────────────────────────────  ──────────────────────
 *   lvalue   NAAM hai, address le sakte     x, arr[0], *p, obj.m
 *   rvalue   temporary, naam nahi           5, x + y, f(), string("a")
 *
 *  Trick: jiska &address le sako → lvalue
 *
 *   REFERENCE         BIND HOTA HAI
 *   ────────────────  ─────────────────────────────────────────
 *   T&                sirf lvalue
 *   const T&          lvalue + rvalue (dono)
 *   T&&               sirf rvalue  ← "rvalue reference" (C++11)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  std::move                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ std::move KUCH MOVE NAHI KARTA!
 *    Ye sirf lvalue ko rvalue mein CAST karta hai:
 *        static_cast<T&&>(x)
 *    → "is object ko move kar sakte ho" ka signal
 *  ⚠ Move ke baad object "valid but unspecified" state mein
 *    → dobara use mat karo (sirf naya value assign / destroy)
 *  ⚠ const object ko move → chupchaap COPY ho jaata hai
 *  ⚠ return local;  par std::move MAT lagao (RVO tod deta hai)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  SPECIAL MEMBER FUNCTIONS  (6)                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        T();                          // default constructor
 *        ~T();                         // destructor
 *        T(const T&);                  // copy constructor
 *        T& operator=(const T&);       // copy assignment
 *        T(T&&) noexcept;              // MOVE constructor
 *        T& operator=(T&&) noexcept;   // MOVE assignment
 *
 *  ✔ Move functions ko noexcept rakho → vector resize mein
 *    tabhi move use karta hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  RULE OF 0 / 3 / 5                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   RULE         KAB                        KYA KARO
 *   ───────────  ─────────────────────────  ─────────────────────
 *   Rule of 0    class raw resource nahi    kuch mat likho ✔
 *                rakhti (string, vector,    (compiler sab sahi
 *                unique_ptr use karo)       bana dega) → BEST
 *   Rule of 3    destructor / copy ctor /   teeno likho (C++03)
 *                copy assign mein se EK
 *                bhi likha
 *   Rule of 5    raw resource (new, file,   teeno + 2 move
 *                socket) khud manage        functions
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  COPY ELISION  /  RVO                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ return T(...);   → C++17 se GUARANTEED no copy, no move
 *  ✔ return localVar; → NRVO (compiler aksar copy hata deta hai)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  PERFECT FORWARDING                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        template <typename T>
 *        void wrapper(T&& arg) {             // "forwarding ref"
 *            target(std::forward<T>(arg));   // lvalue → lvalue,
 *        }                                   // rvalue → rvalue
 *
 *  ✔ Template mein  T&&  = universal / forwarding reference
 *    (lvalue aur rvalue DONO le sakta hai)
 *  ✔ Reference collapsing:  T& && → T&,   T&& && → T&&
 *
 *   FUNCTION         KAAM
 *   ───────────────  ───────────────────────────────────────────
 *   std::move(x)     hamesha rvalue bana do
 *   std::forward<T>  jaisa aaya tha waisa hi aage bhejo
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.1 : lvalue / rvalue + reference binding                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

void check(int&)        { cout << "  lvalue reference (int&)\n"; }
void check(const int&&) = delete;
void check(int&&)       { cout << "  rvalue reference (int&&)\n"; }

int main() {

    int x = 10;

    cout << "check(x):\n";              check(x);          // naam hai
    cout << "check(5):\n";              check(5);          // temporary
    cout << "check(x + 1):\n";          check(x + 1);      // temporary
    cout << "check(std::move(x)):\n";   check(std::move(x));

    // int& r1 = 5;           ✘ error
    const int& r2 = 5;        // ✔ const ref temporary le sakta
    int&&      r3 = 5;        // ✔ rvalue ref
    r3 = 50;                  // aur badal bhi sakte
    cout << "r2 = " << r2 << ", r3 = " << r3 << endl;

    return 0;
}

/*
 *  Output:
 *        check(x):
 *          lvalue reference (int&)
 *        check(5):
 *          rvalue reference (int&&)
 *        check(x + 1):
 *          rvalue reference (int&&)
 *        check(std::move(x)):
 *          rvalue reference (int&&)
 *        r2 = 5, r3 = 50
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.2 : Copy vs Move (string / vector)                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
#include <utility>
using namespace std;

int main() {

    string a = "Ye ek bahut lambi string hai jo heap par rehti hai";
    string b = a;                       // COPY → a same
    string c = std::move(a);            // MOVE → a ka buffer c ko

    cout << "b      : " << b << endl;
    cout << "c      : " << c << endl;
    cout << "a ab   : [" << a << "]  (moved-from, khaali)\n";

    vector<int> v1(1'000'000, 7);
    auto ptr = v1.data();
    vector<int> v2 = std::move(v1);     // sirf pointer transfer
    cout << boolalpha;
    cout << "same buffer? " << (v2.data() == ptr) << endl;
    cout << "v1.size()  = " << v1.size() << endl;

    a = "naya value";                   // ✔ moved-from ko assign ok
    cout << "a reuse : " << a << endl;
    return 0;
}

/*
 *  Output:
 *        b      : Ye ek bahut lambi string hai jo heap par rehti hai
 *        c      : Ye ek bahut lambi string hai jo heap par rehti hai
 *        a ab   : []  (moved-from, khaali)
 *        same buffer? true
 *        v1.size()  = 0
 *        a reuse : naya value
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.3 : Rule of 5 → apna Buffer class                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstring>
#include <utility>
using namespace std;

class Buffer {
    char*  data;
    size_t size;
public:
    explicit Buffer(const char* s)
        : data(new char[strlen(s) + 1]), size(strlen(s)) {
        strcpy(data, s);
        cout << "  ctor      : " << data << endl;
    }
    ~Buffer() {                                    // 1
        cout << "  dtor      : " << (data ? data : "(null)") << endl;
        delete[] data;
    }
    Buffer(const Buffer& o)                        // 2 copy ctor
        : data(new char[o.size + 1]), size(o.size) {
        strcpy(data, o.data);
        cout << "  COPY ctor : " << data << endl;
    }
    Buffer& operator=(const Buffer& o) {           // 3 copy assign
        if (this != &o) {
            Buffer temp(o);                        // copy-and-swap
            swap(data, temp.data);
            swap(size, temp.size);
        }
        cout << "  COPY =    : " << data << endl;
        return *this;
    }
    Buffer(Buffer&& o) noexcept                    // 4 MOVE ctor
        : data(o.data), size(o.size) {
        o.data = nullptr;                          // chura liya
        o.size = 0;
        cout << "  MOVE ctor : " << data << endl;
    }
    Buffer& operator=(Buffer&& o) noexcept {       // 5 MOVE assign
        if (this != &o) {
            delete[] data;
            data = o.data;  size = o.size;
            o.data = nullptr; o.size = 0;
        }
        cout << "  MOVE =    : " << data << endl;
        return *this;
    }
};

int main() {
    cout << "1) Buffer a(\"alpha\")\n";      Buffer a("alpha");
    cout << "2) Buffer b = a\n";            Buffer b = a;
    cout << "3) Buffer c = move(a)\n";      Buffer c = std::move(a);
    cout << "4) b = Buffer(\"temp\")\n";    b = Buffer("temp");
    cout << "5) end of main\n";
    return 0;
}

/*
 *  Output:
 *        1) Buffer a("alpha")
 *          ctor      : alpha
 *        2) Buffer b = a
 *          COPY ctor : alpha
 *        3) Buffer c = move(a)
 *          MOVE ctor : alpha
 *        4) b = Buffer("temp")
 *          ctor      : temp
 *          MOVE =    : temp
 *          dtor      : (null)
 *        5) end of main
 *          dtor      : alpha
 *          dtor      : temp
 *          dtor      : (null)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.4 : Rule of 0 → kuch mat likho ✔                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// Saare members khud copy/move jaante hain → compiler sab bana dega
class Student {
    string           name;
    vector<int>      marks;
    unique_ptr<int>  rollNo;              // move-only member
public:
    Student(string n, vector<int> m, int r)
        : name(std::move(n)), marks(std::move(m)),
          rollNo(make_unique<int>(r)) {}
    void show() const {
        cout << name << " (roll " << (rollNo ? *rollNo : -1)
             << ") marks: " << marks.size() << endl;
    }
};

int main() {
    Student s1("Ankit", {90, 85, 77}, 12);
    Student s2 = std::move(s1);           // compiler wala move ctor
    s2.show();
    s1.show();                            // moved-from state
    // Student s3 = s2;  ✘ unique_ptr ki wajah se copy deleted
    return 0;
}

/*
 *  Output:
 *        Ankit (roll 12) marks: 3
 *         (roll -1) marks: 0
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.5 : vector reallocation → noexcept move ka asar               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

struct WithNoexcept {
    WithNoexcept() = default;
    WithNoexcept(const WithNoexcept&) { ++copies; }
    WithNoexcept(WithNoexcept&&) noexcept { ++moves; }
    static inline int copies = 0, moves = 0;
};

struct WithoutNoexcept {
    WithoutNoexcept() = default;
    WithoutNoexcept(const WithoutNoexcept&) { ++copies; }
    WithoutNoexcept(WithoutNoexcept&&) { ++moves; }        // no noexcept
    static inline int copies = 0, moves = 0;
};

int main() {
    vector<WithNoexcept> a;
    vector<WithoutNoexcept> b;
    for (int i = 0; i < 100; ++i) { a.emplace_back(); b.emplace_back(); }

    cout << "noexcept move    → copies " << WithNoexcept::copies
         << ", moves " << WithNoexcept::moves << endl;
    cout << "no-noexcept move → copies " << WithoutNoexcept::copies
         << ", moves " << WithoutNoexcept::moves << endl;
    return 0;
}

/*
 *  Output:
 *        noexcept move    → copies 0, moves 127
 *        no-noexcept move → copies 127, moves 0
 *
 *  ✔ noexcept nahi toh vector "strong guarantee" ke liye COPY
 *    karta hai (slow). Isliye move ko hamesha noexcept rakho!
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.6 : Copy elision / RVO                                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

struct Tracker {
    Tracker()                { cout << "  ctor\n"; }
    Tracker(const Tracker&)  { cout << "  COPY\n"; }
    Tracker(Tracker&&) noexcept { cout << "  MOVE\n"; }
};

Tracker makeRVO()  { return Tracker(); }          // guaranteed (C++17)
Tracker makeNRVO() { Tracker t; return t; }       // named → aksar elide
Tracker makeBad()  { Tracker t; return std::move(t); }   // ✘ RVO toda

int main() {
    cout << "makeRVO:\n";   Tracker a = makeRVO();
    cout << "makeNRVO:\n";  Tracker b = makeNRVO();
    cout << "makeBad:\n";   Tracker c = makeBad();
    (void)a; (void)b; (void)c;            // unused warning hatao
    return 0;
}

/*
 *  Output:
 *        makeRVO:
 *          ctor
 *        makeNRVO:
 *          ctor
 *        makeBad:
 *          ctor
 *          MOVE           ← std::move ne extra kaam karwaya
 *
 *  ✔ Compiler warning: moving a local object in a return
 *    statement prevents copy elision [-Wpessimizing-move]
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.7 : Perfect forwarding (std::forward)                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
using namespace std;

void target(const string& s) {
    cout << "  target(const&) : copy  " << s << endl;
}
void target(string&& s) {
    cout << "  target(&&)     : move  " << s << endl;
}

template <typename T>
void badWrapper(T&& arg) {
    target(arg);                      // ✘ arg ka naam hai → lvalue
}

template <typename T>
void goodWrapper(T&& arg) {
    target(std::forward<T>(arg));     // ✔ jaisa aaya waisa bhejo
}

int main() {
    string s = "hello";

    cout << "badWrapper(s):\n";            badWrapper(s);
    cout << "badWrapper(\"temp\"):\n";     badWrapper(string("temp"));
    cout << "goodWrapper(s):\n";           goodWrapper(s);
    cout << "goodWrapper(\"temp\"):\n";    goodWrapper(string("temp"));
    return 0;
}

/*
 *  Output:
 *        badWrapper(s):
 *          target(const&) : copy  hello
 *        badWrapper("temp"):
 *          target(const&) : copy  temp     ← move ka mauka gaya
 *        goodWrapper(s):
 *          target(const&) : copy  hello
 *        goodWrapper("temp"):
 *          target(&&)     : move  temp     ✔
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.8 : Practical → push_back vs emplace_back                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Item {
    string name; int qty;
    Item(string n, int q) : name(std::move(n)), qty(q) {
        cout << "  construct " << name << endl;
    }
    Item(const Item& o) : name(o.name), qty(o.qty) {
        cout << "  COPY " << name << endl;
    }
    Item(Item&& o) noexcept : name(std::move(o.name)), qty(o.qty) {
        cout << "  MOVE " << name << endl;
    }
};

int main() {
    vector<Item> v;
    v.reserve(4);                          // realloc wala noise hatao

    Item pen("pen", 2);
    cout << "push_back(pen):\n";            v.push_back(pen);
    cout << "push_back(move(pen)):\n";      v.push_back(std::move(pen));
    cout << "push_back(Item(...)):\n";      v.push_back(Item("book", 1));
    cout << "emplace_back(...):\n";         v.emplace_back("bag", 3);
    return 0;
}

/*
 *  Output:
 *          construct pen
 *        push_back(pen):
 *          COPY pen
 *        push_back(move(pen)):
 *          MOVE pen
 *        push_back(Item(...)):
 *          construct book
 *          MOVE book
 *        emplace_back(...):
 *          construct bag       ← seedha vector ke andar bana ✔
 */
