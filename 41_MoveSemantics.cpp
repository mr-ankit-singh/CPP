/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║            MOVE SEMANTICS,  RULE OF 0/3/5,  PERFECT FORWARDING            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem move semantics solves
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ std::string / std::vector stack par sirf ek chhota "handle" rakhte
 *    hain (pointer + size + capacity), asli DATA heap par hota hai.
 *  ✔ COPY ka matlab: naya heap memory lo + har element copy karo.
 *
 *    1 GB vector ke liye ye slow hai — aur aksar bekaar bhi, kyunki
 *    original object waise bhi turant destroy hone wala hai.
 *
 *        vector<int> make() { vector<int> v(1'000'000); return v; }
 *        vector<int> x = make();   // old C++ (C++03): a full copy
 *
 *  ✔ MOVE ka matlab: dusre object ka heap pointer le lo, aur usko khaali
 *    chhod do. Na naya allocation, na element copy.
 *    Data kitna bhi bada ho → O(1).
 *
 *  Copy vs move in memory  (string a = "hello world ...")
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        COPY:  string b = a;
 *
 *          a ┌──────────┐         heap
 *            │ ptr ─────┼────►  [h e l l o   w o r l d ...]
 *            │ size 30  │
 *            └──────────┘
 *          b ┌──────────┐
 *            │ ptr ─────┼────►  [h e l l o   w o r l d ...]  ← NEW copy
 *            │ size 30  │                                      (slow)
 *            └──────────┘
 *
 *        MOVE:  string c = std::move(a);
 *
 *          a ┌──────────┐
 *            │ ptr = ∅  │       (a is now empty, but still valid)
 *            │ size 0   │
 *            └──────────┘
 *          c ┌──────────┐
 *            │ ptr ─────┼────►  [h e l l o   w o r l d ...]  ← SAME buffer
 *            │ size 30  │                                      (instant)
 *            └──────────┘
 *
 *  ✔ Real-life: COPY = bilkul same doosra ghar banwana.
 *    MOVE = sirf ghar ki CHAABI de dena. Ghar wahi ka wahi rehta hai.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  lvalue  vs  rvalue  —  "does it have a name?"                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KIND     MEANING                              EXAMPLES
 *   ───────  ───────────────────────────────────  ───────────────────────
 *   lvalue   has a NAME / an address; lives on    x, arr[0], *p, obj.m,
 *            after this line                      a function returning T&
 *   rvalue   a TEMPORARY with no name; dies at    5, x + y, f() returning
 *            the end of the full expression       T, string("hi")
 *
 *  ✔ Simple test: &expr likh sakte ho?  haan → lvalue,  nahi → rvalue
 *        &x        ✔ (lvalue)          &(x + 1)   ✘ (rvalue)
 *  ✔ Ye kyun zaroori hai: RVALUE waise bhi marne wala hai, to uske
 *    resources "chura" lena SAFE hai. lvalue se churaoge to jo code
 *    usko aage use kar raha hai woh pareshan hoga — jab tak tum khud
 *    na bolo (std::move).
 *
 *  (Exact names in the standard: lvalue, prvalue (pure temporary), and
 *   xvalue ("expiring", e.g. the result of std::move). prvalue +
 *   xvalue together are called rvalues.)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE THREE REFERENCE KINDS                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        T&        name = lvalue;      // lvalue reference
 *        const T&  name = anything;    // const lvalue reference
 *        T&&       name = rvalue;      // rvalue reference (C++11)
 *
 *   REFERENCE    BINDS TO LVALUE?   BINDS TO RVALUE?   CAN MODIFY?
 *   ───────────  ─────────────────  ─────────────────  ───────────
 *   T&           ✔                  ✘                  ✔
 *   const T&     ✔                  ✔                  ✘
 *   T&&          ✘                  ✔                  ✔
 *
 *        int x = 10;
 *        int&       a = x;      ✔        int&       b = 5;   ✘
 *        const int& c = 5;      ✔ (keeps the temporary alive)
 *        int&&      d = 5;      ✔        int&&      e = x;   ✘
 *        int&&      f = std::move(x);    ✔ (x cast to rvalue)
 *
 *  ⚠ SABSE CONFUSING RULE: T&& type ka variable khud ek LVALUE hai,
 *    kyunki uska NAAM hai.
 *
 *        void take(string&& s) {
 *            string other = s;            ← COPY! (s has a name)
 *            string other2 = std::move(s);← move (cast it again)
 *        }
 *
 *    "rvalue reference" batata hai ki ye kis cheez se BIND hota hai,
 *    ye nahi ki use karte waqt variable kya HAI.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  MOVE CONSTRUCTOR  +  MOVE ASSIGNMENT  —  syntax                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        class T {
 *        public:
 *            T(T&& other) noexcept;              // move constructor
 *            T& operator=(T&& other) noexcept;   // move assignment
 *        };
 *
 *  ✔ Parameter T&& hai (rvalue reference), const NAHI — kyunki `other`
 *    ko modify (khaali) karna padta hai
 *  ✔ Mark both noexcept (section 6 explains why)
 *
 *  What the MOVE CONSTRUCTOR must do  (3 steps)
 *  ────────────────────────────────────────────────────────────────────────────
 *        T(T&& o) noexcept
 *            : data(o.data), size(o.size)   ← 1. take o's resources
 *        {
 *            o.data = nullptr;              ← 2. leave o empty so its
 *            o.size = 0;                          destructor frees nothing
 *        }                                  ← 3. no allocation at all
 *
 *  What the MOVE ASSIGNMENT must do  (4 steps)
 *  ────────────────────────────────────────────────────────────────────────────
 *        T& operator=(T&& o) noexcept {
 *            if (this != &o) {              ← 1. guard self-move
 *                delete[] data;             ← 2. free MY old resource
 *                data = o.data;             ← 3. take o's resource
 *                size = o.size;
 *                o.data = nullptr;          ← 4. leave o empty
 *                o.size = 0;
 *            }
 *            return *this;
 *        }
 *
 *  When does C++ pick the MOVE version instead of the COPY version?
 *  ────────────────────────────────────────────────────────────────────────────
 *   EXPRESSION                        PICKS        WHY
 *   ────────────────────────────────  ───────────  ──────────────────────
 *   T b = a;                          copy         a is an lvalue
 *   T b = std::move(a);               move         cast to rvalue
 *   T b = T(...);   / T b = make();   (elided)     C++17: built in place
 *   b = make();                       move assign  temporary on the right
 *   b = a;                            copy assign  lvalue on the right
 *   v.push_back(T(...));              move         temporary argument
 *   return local;                     move*        *if not elided (NRVO)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  std::move  —  it does NOT move anything!                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        #include <utility>
 *        std::move(x)            // ≈ static_cast<T&&>(x)
 *
 *  ✔ std::move sirf ek CAST hai: "x ko rvalue samjho, isse churane ki
 *    permission hai". Asli move to move constructor / move assignment
 *    karta hai, jo iske baad choose hota hai.
 *
 *        string a = "data";
 *        std::move(a);           ← does NOTHING by itself
 *        string b = std::move(a);← the MOVE CONSTRUCTOR of b steals
 *
 *  After a move: the "moved-from" object
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Woh "valid but unspecified" state me hota hai: usko DESTROY karo
 *    ya naya value ASSIGN karo. Uski value padh ke kuch expect mat karo.
 *        string s = std::move(a);
 *        a = "fresh";            ✔ ok, reuse by assigning
 *        cout << a.size();       ⚠ legal, but the value is unspecified
 *  ✔ Standard types document it: a moved-from vector / string is empty
 *    in practice, a moved-from unique_ptr is nullptr (guaranteed)
 *
 *  ⚠ Traps
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ std::move on a const object → silently COPIES (a const T&& can't
 *    bind to T&&, so the copy constructor is chosen)
 *  ✔ return std::move(local);  → STOPS copy elision, makes it slower
 *    (write just  return local;)
 *  ✔ Using an object after moving from it (a classic bug)
 *  ✔ Moving an int / double / small struct of ints gives no benefit —
 *    move helps only for types that OWN resources (heap, files …)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  THE 6 SPECIAL MEMBER FUNCTIONS  +  RULE OF 0 / 3 / 5                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        T();                          // default constructor
 *        ~T();                         // destructor
 *        T(const T&);                  // copy constructor
 *        T& operator=(const T&);       // copy assignment
 *        T(T&&) noexcept;              // MOVE constructor
 *        T& operator=(T&&) noexcept;   // MOVE assignment
 *
 *  When does the compiler write the MOVE functions for you?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Only if you declared NONE of: destructor, copy constructor, copy
 *    assignment, move constructor, move assignment.
 *  ✔ Agar tumne khud destructor (ya copy function) likha, to compiler
 *    move functions NAHI banata → "move" chupchaap COPY ban jaata hai.
 *  ✔ The generated move = move each member one by one.
 *  ✔ Ask for them explicitly with = default, forbid with = delete:
 *        T(T&&) noexcept = default;
 *        T(const T&) = delete;          // move-only type
 *
 *   RULE         WHEN                                WHAT TO DO
 *   ───────────  ──────────────────────────────────  ───────────────────
 *   Rule of 0 ⭐ all members manage themselves       write NONE of the 5
 *                (string, vector, unique_ptr)        → compiler is right
 *   Rule of 3    (C++98) you manage a raw resource   destructor + copy
 *                                                    ctor + copy assign
 *   Rule of 5    (C++11) you manage a raw resource   the 3 above + move
 *                (new[], FILE*, socket)              ctor + move assign
 *
 *  ✔ Best design: wrap raw resources in RAII members so your class can
 *    follow the Rule of 0
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  WHY MOVE OPERATIONS MUST BE noexcept                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ When a vector grows it moves its elements into a bigger buffer.
 *    If a move THREW halfway, the old buffer would be half-emptied and
 *    the data lost. To keep its "strong exception guarantee", vector
 *    uses std::move_if_noexcept:
 *        move constructor is noexcept → MOVE elements  (fast)
 *        otherwise                    → COPY elements  (slow, safe)
 *  ✔ Matlab ek noexcept bhoolne se tumhara vector kai guna slow ho
 *    sakta hai — PROGRAM 41.7 dekho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  COPY ELISION  /  RVO  —  better than a move                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CODE                         WHAT HAPPENS
 *   ───────────────────────────  ───────────────────────────────────────
 *   return T(args);              C++17: GUARANTEED — the object is built
 *   T x = T(args);               directly in its final place; no copy,
 *                                no move (RVO)
 *   T t; ... return t;           NRVO: compilers usually build t in
 *                                place; if not, it is MOVED (never
 *                                copied when a move exists)
 *   return std::move(t);         ✘ blocks NRVO → always a move
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  FORWARDING REFERENCES  +  std::forward  (perfect forwarding)        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        template <typename T>
 *        void wrapper(T&& arg) {                 // forwarding reference
 *            target(std::forward<T>(arg));       // keep lvalue/rvalue-ness
 *        }
 *
 *  ✔ T&& where T is a DEDUCED template parameter (or auto&&) is NOT an
 *    rvalue reference — it is a FORWARDING (universal) reference that
 *    binds to BOTH lvalues and rvalues:
 *
 *   CALL                 T DEDUCED AS   arg's TYPE          (collapsing)
 *   ───────────────────  ─────────────  ──────────────────  ──────────────
 *   wrapper(x)   lvalue  string&        string& && → string&
 *   wrapper(str()) rval  string         string&&
 *
 *  ✔ Reference collapsing: & & → &,  & && → &,  && & → &,  && && → &&
 *    (any & wins)
 *  ✔ wrapper ke andar arg ka NAAM hai → woh lvalue hai (section 2).
 *    Jaisa aaya tha WAISA HI aage bhejna hai to std::forward<T>(arg)
 *    use karo: caller ne rvalue diya tha tabhi woh rvalue banata hai.
 *
 *   FUNCTION              DOES
 *   ────────────────────  ─────────────────────────────────────────────
 *   std::move(x)          ALWAYS cast to rvalue ("I'm done with x")
 *   std::forward<T>(x)    cast to rvalue ONLY if the original argument
 *                         was an rvalue (used in templates)
 *
 *  ✔ Used by: make_unique / make_shared, emplace_back, std::thread,
 *    any wrapper that passes arguments to another function
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   9)  PRACTICAL PATTERNS                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                          WRITE
 *   ─────────────────────────────────  ──────────────────────────────────
 *   function only READS a big object   void f(const string& s)
 *   function STORES its own copy       void setName(string s)      ← by
 *   ("sink" parameter)                 { name = std::move(s); }      value
 *   give a local away for good         v.push_back(std::move(local));
 *   build an element in place          v.emplace_back(args...);
 *   return a local                     return local;   (no std::move)
 *   transfer unique ownership          auto p2 = std::move(p1);
 *                                      (unique_ptr, thread, fstream)
 *
 *  ✔ Sink idiom: caller ne lvalue diya → 1 copy + 1 move; temporary
 *    diya → sirf sasta move. Ek hi function dono case sambhal leta hai.
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.1 : lvalue / rvalue + which reference binds                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
using namespace std;

void check(int&)  { cout << "lvalue -> int&" << endl; }
void check(int&&) { cout << "rvalue -> int&&" << endl; }

int main() {

    int x = 10;
    check(x);                   // lvalue -> int&     (has a name)
    check(5);                   // rvalue -> int&&    (temporary)
    check(x + 1);               // rvalue -> int&&    (temporary result)
    check(std::move(x));        // rvalue -> int&&    (cast to rvalue)

    // int& r1 = 5;             ✘ error: int& can't bind a temporary
    const int& r2 = 5;          // ✔ const& can (temporary kept alive)
    int&&      r3 = 5;          // ✔ rvalue reference
    r3 = 50;                    // and it can be modified
    cout << "r2 = " << r2 << ", r3 = " << r3 << endl;   // r2 = 5, r3 = 50

    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.2 : a named T&& is an LVALUE (the confusing rule)             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
using namespace std;

void sink(const string&) { cout << "  copy version called" << endl; }
void sink(string&&)      { cout << "  move version called" << endl; }

void forwardIt(string&& s) {            // s binds to an rvalue ...
    sink(s);                            // ... par s ka khud NAAM hai
    sink(std::move(s));                 // cast again to get an rvalue
}

int main() {
    forwardIt(string("temp"));
    //   copy version called      ← zyadatar log yahin chaunkte hain
    //   move version called
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.3 : copy vs move on string / vector (same buffer?)            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main() {

    string a = "This is a long string that lives on the heap";
    string b = a;                       // COPY: a is unchanged
    string c = std::move(a);            // MOVE: a ka buffer c ko mila

    cout << "b : " << b << endl;        // b : This is a long string ...
    cout << "c : " << c << endl;        // c : This is a long string ...
    cout << "a : [" << a << "]" << endl;    // a : []   (moved-from)

    vector<int> v1(1'000'000, 7);
    const int* before = v1.data();
    vector<int> v2 = std::move(v1);     // only the pointer is transferred
    cout << boolalpha;
    cout << "same buffer? " << (v2.data() == before) << endl;  // true
    cout << "v1.size() = " << v1.size() << endl;               // 0

    a = "new value";                    // ✔ moved-from ko assign karna ok
    cout << "a reused : " << a << endl; // a reused : new value
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.4 : Rule of 5 -> our own Buffer class, every step printed     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstring>
#include <iostream>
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
    ~Buffer() {                                    // 1 destructor
        cout << "  dtor      : " << (data ? data : "(empty)") << endl;
        delete[] data;
    }
    Buffer(const Buffer& o)                        // 2 copy constructor
        : data(new char[o.size + 1]), size(o.size) {
        strcpy(data, o.data);                      //   (new allocation)
        cout << "  COPY ctor : " << data << endl;
    }
    Buffer& operator=(const Buffer& o) {           // 3 copy assignment
        if (this != &o) {
            Buffer temp(o);                        //   copy-and-swap
            swap(data, temp.data);
            swap(size, temp.size);
        }
        cout << "  COPY =    : " << data << endl;
        return *this;
    }
    Buffer(Buffer&& o) noexcept                    // 4 MOVE constructor
        : data(o.data), size(o.size) {             //   take resources
        o.data = nullptr;                          //   leave o empty
        o.size = 0;
        cout << "  MOVE ctor : " << data << endl;
    }
    Buffer& operator=(Buffer&& o) noexcept {       // 5 MOVE assignment
        if (this != &o) {
            delete[] data;                         //   free mine
            data = o.data;                         //   take theirs
            size = o.size;
            o.data = nullptr;                      //   leave o empty
            o.size = 0;
        }
        cout << "  MOVE =    : " << data << endl;
        return *this;
    }
};

int main() {
    cout << "1) Buffer a(\"alpha\")" << endl;    Buffer a("alpha");
    cout << "2) Buffer b = a" << endl;          Buffer b = a;
    cout << "3) Buffer c = move(a)" << endl;    Buffer c = std::move(a);
    cout << "4) b = Buffer(\"temp\")" << endl;  b = Buffer("temp");
    cout << "5) end of main" << endl;
    return 0;
}
// Output:
// 1) Buffer a("alpha")
//   ctor      : alpha
// 2) Buffer b = a
//   COPY ctor : alpha
// 3) Buffer c = move(a)
//   MOVE ctor : alpha
// 4) b = Buffer("temp")
//   ctor      : temp
//   MOVE =    : temp
//   dtor      : (empty)          ← the temporary, already emptied
// 5) end of main
//   dtor      : alpha            ← c
//   dtor      : temp             ← b
//   dtor      : (empty)          ← a (moved-from)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.5 : Rule of 0 -> write nothing, moves come for free           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

// every member already knows how to copy / move itself
class Student {
    string           name;
    vector<int>      marks;
    unique_ptr<int>  rollNo;                // move-only member
public:
    Student(string n, vector<int> m, int r)
        : name(std::move(n)), marks(std::move(m)),
          rollNo(make_unique<int>(r)) {}
    void show() const {
        cout << "[" << name << "] roll " << (rollNo ? *rollNo : -1)
             << ", " << marks.size() << " marks" << endl;
    }
};

int main() {
    Student s1("Ankit", {90, 85, 77}, 12);
    Student s2 = std::move(s1);             // compiler-generated move ctor
    s2.show();                              // [Ankit] roll 12, 3 marks
    s1.show();                              // [] roll -1, 0 marks
    // Student s3 = s2;   ✘ copy is deleted (unique_ptr can't be copied)
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.6 : a user-written destructor silently disables moves         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
using namespace std;

struct Tracked {
    Tracked() = default;
    Tracked(const Tracked&) { cout << "  COPY" << endl; }
    Tracked(Tracked&&) noexcept { cout << "  MOVE" << endl; }
};

struct NoDtor {                             // compiler makes the move ctor
    Tracked t;
};
struct WithDtor {                           // destructor likha →
    Tracked t;                              // move ctor NAHI bana
    ~WithDtor() {}
};
struct WithDtorFixed {
    Tracked t;
    ~WithDtorFixed() {}
    WithDtorFixed() = default;
    WithDtorFixed(WithDtorFixed&&) noexcept = default;  // wapas maango
};

int main() {
    NoDtor a;         NoDtor b = std::move(a);          //   MOVE
    WithDtor c;       WithDtor d = std::move(c);        //   COPY  ✘
    WithDtorFixed e;  WithDtorFixed f = std::move(e);   //   MOVE
    (void)b; (void)d; (void)f;
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.7 : vector growth -> why move must be noexcept                │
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
    WithoutNoexcept(WithoutNoexcept&&) { ++moves; }    // not noexcept
    static inline int copies = 0, moves = 0;
};

int main() {
    vector<WithNoexcept> a;
    vector<WithoutNoexcept> b;
    for (int i = 0; i < 100; ++i) { a.emplace_back(); b.emplace_back(); }

    cout << "noexcept move   : copies " << WithNoexcept::copies
         << ", moves " << WithNoexcept::moves << endl;
    cout << "no noexcept move: copies " << WithoutNoexcept::copies
         << ", moves " << WithoutNoexcept::moves << endl;
    // noexcept move   : copies 0, moves 127
    // no noexcept move: copies 127, moves 0     ← vector ne safe khela
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.8 : copy elision / RVO (and how return std::move hurts)       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

struct Tracker {
    Tracker()                   { cout << "  ctor" << endl; }
    Tracker(const Tracker&)     { cout << "  COPY" << endl; }
    Tracker(Tracker&&) noexcept { cout << "  MOVE" << endl; }
};

Tracker makeRVO()  { return Tracker(); }        // guaranteed (C++17)
Tracker makeNRVO() { Tracker t; return t; }     // named: usually elided

#pragma GCC diagnostic ignored "-Wpessimizing-move"
Tracker makeBad()  { Tracker t; return std::move(t); }   // ✘ blocks it

int main() {
    cout << "makeRVO:" << endl;   Tracker a = makeRVO();     //   ctor
    cout << "makeNRVO:" << endl;  Tracker b = makeNRVO();    //   ctor
    cout << "makeBad:" << endl;   Tracker c = makeBad();     //   ctor
                                                             //   MOVE
    (void)a; (void)b; (void)c;
    return 0;
}
// g++ normally WARNS: "moving a local object in a return statement
// prevents copy elision [-Wpessimizing-move]" (silenced above for the demo)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.9 : sink parameter -> take by value, then move                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
using namespace std;

struct Tracked {
    string s;
    Tracked(const char* p) : s(p) {}
    Tracked(const Tracked& o) : s(o.s) { cout << "  copy" << endl; }
    Tracked(Tracked&& o) noexcept : s(std::move(o.s)) {
        cout << "  move" << endl;
    }
    Tracked& operator=(Tracked&& o) noexcept {
        s = std::move(o.s);
        cout << "  move=" << endl;
        return *this;
    }
};

class Person {
    Tracked name{""};
public:
    void setName(Tracked n) {               // VALUE se lo ("sink")
        name = std::move(n);                // phir member me move karo
    }
};

int main() {
    Person p;
    Tracked mine("Ravi");
    cout << "lvalue:" << endl;     p.setName(mine);             //   copy
                                                                //   move=
    cout << "temporary:" << endl;  p.setName(Tracked("Neha"));  //   move=
    cout << "moved:" << endl;      p.setName(std::move(mine));  //   move
                                                                //   move=
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.10 : move-only types -> unique ownership is transferred       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <thread>
#include <utility>
#include <vector>
using namespace std;

int main() {
    unique_ptr<int> p1 = make_unique<int>(42);
    // unique_ptr<int> p2 = p1;          ✘ copy deleted: owner sirf EK
    unique_ptr<int> p2 = std::move(p1);  // ✔ ownership p2 ke paas gayi
    cout << (p1 ? "p1 owns" : "p1 empty") << ", p2 = " << *p2 << endl;
    // p1 empty, p2 = 42

    vector<unique_ptr<int>> v;
    v.push_back(std::move(p2));          // move it into the container
    v.push_back(make_unique<int>(7));    // temporary: moved automatically
    cout << v.size() << " owners in vector" << endl;   // 2 owners in vector

    thread t([] { cout << "worker ran" << endl; });
    thread t2 = std::move(t);            // threads are move-only too
    t2.join();                           // worker ran
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.11 : perfect forwarding (std::forward)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <utility>
using namespace std;

void target(const string& s) { cout << "  target(const&) copy: " << s << endl; }
void target(string&& s)      { cout << "  target(&&)     move: " << s << endl; }

template <typename T>
void badWrapper(T&& arg) {
    target(arg);                        // ✘ arg ka naam hai → hamesha lvalue
}

template <typename T>
void goodWrapper(T&& arg) {
    target(std::forward<T>(arg));       // ✔ jaisa aaya waisa hi bhejo
}

int main() {
    string s = "hello";
    cout << "badWrapper:" << endl;
    badWrapper(s);                      //   target(const&) copy: hello
    badWrapper(string("temp"));         //   target(const&) copy: temp  ✘
    cout << "goodWrapper:" << endl;
    goodWrapper(s);                     //   target(const&) copy: hello
    goodWrapper(string("temp"));        //   target(&&)     move: temp  ✔
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 41.12 : push_back vs emplace_back                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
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
    v.reserve(4);                           // reallocation ka shor hatao

    Item pen("pen", 2);                     //   construct pen
    cout << "push_back(pen):" << endl;
    v.push_back(pen);                       //   COPY pen
    cout << "push_back(move(pen)):" << endl;
    v.push_back(std::move(pen));            //   MOVE pen
    cout << "push_back(Item(...)):" << endl;
    v.push_back(Item("book", 1));           //   construct book / MOVE book
    cout << "emplace_back(...):" << endl;
    v.emplace_back("bag", 3);               //   construct bag  (in place ✔)
    return 0;
}
