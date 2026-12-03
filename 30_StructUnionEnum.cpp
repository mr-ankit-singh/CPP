/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               STRUCTURE, UNION, ENUM  (User-defined types)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  User-defined type kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Built-in types (int, char...) se apna naya type banana
 *
 *   TYPE         KAAM
 *   ───────────  ─────────────────────────────────────────────
 *   struct       alag-alag types ko ek group mein (record)
 *   union        sab members EK HI memory share karte hain
 *   enum         naam wale integer constants
 *   enum class   type-safe enum (C++11) ✔
 *   class        struct jaisa + default private (OOP folder)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  struct                                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        struct Student {
 *            std::string name;
 *            int         roll;
 *            float       marks = 0;    // default member value
 *        };
 *
 *        Student s1;                         // members default
 *        Student s2 = {"Shivani", 1, 88.5};  // aggregate init
 *        Student s3{"Muskan", 2};            // marks = 0
 *        s1.name = "Dev";                    // dot se access
 *
 *  ✔ C++ struct mein functions, constructors bhi ho sakte hain
 *  ✔ struct vs class → sirf DEFAULT access ka farak
 *        struct → public     class → private
 *  ✔ Convention: sirf data → struct, behaviour + data → class
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  MEMORY  &  PADDING                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        struct A { char c; int i; char d; };   // 12 bytes!
 *        struct B { int i; char c; char d; };   //  8 bytes
 *
 *        A:  [c][ pad pad pad ][ i i i i ][d][ pad pad pad ]
 *        B:  [ i i i i ][c][d][ pad pad ]
 *
 *  ✔ CPU ko aligned memory pasand hai → compiler padding daalta
 *  ✔ Bade members PEHLE likho → memory bachegi
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  union                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        union Value { int i; float f; char c; };
 *
 *  ✔ Size = sabse bade member ka size
 *  ✔ Ek time par sirf EK member valid
 *  ⚠ Jo member last mein likha, wahi padho (warna UB)
 *  ✔ Modern C++ → std::variant (type-safe union) (43 file)
 *
 *   POINT          struct              union
 *   ─────────────  ──────────────────  ──────────────────────
 *   Memory         sabka alag          sab share karte
 *   Size           sab ka jod (+pad)   sabse bada member
 *   Ek saath use   saare members       sirf ek
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  enum  vs  enum class                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        enum Color { RED, GREEN, BLUE };         // 0, 1, 2
 *        enum class Fruit { Apple, Mango };       // scoped
 *
 *   POINT              enum (plain)        enum class
 *   ─────────────────  ──────────────────  ──────────────────────
 *   Naam ka scope      bahar leak hota     Fruit::Apple likhna
 *   int mein convert   apne aap            static_cast zaroori
 *   Naam clash         ho sakta hai        nahi
 *   Underlying type    implementation      default int, chuno:
 *                                          enum class E : char
 *
 *  ✔ Values khud set kar sakte:  enum E { A = 1, B = 5, C };  C=6
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  BIT FIELDS                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        struct Flags { unsigned read : 1; unsigned write : 1;
 *                       unsigned level : 3; };
 *
 *  ✔ Member ko kitne BITS chahiye wo batao → memory bachao
 *  ✔ Embedded / network protocols mein use
 *  ⚠ Bit field ka address (&) nahi le sakte
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.1 : struct basics + initialization                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int    roll  = 0;
    float  marks = 0;                     // default values
};

int main() {

    Student s1;                           // defaults
    s1.name = "Dev";

    Student s2 = {"Shivani", 1, 88.5f};       // aggregate init
    Student s3{"Muskan", 2};               // marks default 0

    // C++20 designated initializer
    Student s4{.name = "Nandini", .roll = 4, .marks = 91};

    for (const Student& s : {s1, s2, s3, s4})
        cout << s.roll << " | " << s.name << " | " << s.marks << endl;

    return 0;
}

/*
 *  Output:
 *        0 | Dev | 0
 *        1 | Shivani | 88.5
 *        2 | Muskan | 0
 *        4 | Nandini | 91
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.2 : struct + functions + array of structs                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Product {
    string name;
    double price;
    int    qty;

    double total() const { return price * qty; }   // member fn
};

// Bada struct → const reference se bhejo
void print(const Product& p) {
    cout << p.name << " : " << p.qty << " x " << p.price
         << " = " << p.total() << endl;
}

int main() {

    vector<Product> cart = {
        {"Pen", 10, 5}, {"Book", 250, 2}, {"Bag", 799, 1}
    };

    sort(cart.begin(), cart.end(),
         [](const Product& a, const Product& b) {
             return a.total() > b.total();
         });

    double bill = 0;
    for (const auto& p : cart) { print(p); bill += p.total(); }
    cout << "Bill = " << bill << endl;

    return 0;
}

/*
 *  Output:
 *        Bag : 1 x 799 = 799
 *        Book : 2 x 250 = 500
 *        Pen : 5 x 10 = 50
 *        Bill = 1349
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.3 : Nested struct + copy                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Address { string city; int pin; };

struct Employee {
    string  name;
    Address addr;                         // struct ke andar struct
};

int main() {

    Employee e1{"Dev", {"Delhi", 110001}};
    Employee e2 = e1;                     // poori COPY (deep for string)
    e2.addr.city = "Mumbai";

    cout << e1.name << " → " << e1.addr.city << endl;
    cout << e2.name << " → " << e2.addr.city << "  (e1 nahi badla)\n";

    return 0;
}

/*
 *  Output:
 *        Dev → Delhi
 *        Dev → Mumbai  (e1 nahi badla)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.4 : Padding → member order se size badalta                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstddef>
using namespace std;

struct Bad  { char c; int i; char d; };
struct Good { int i; char c; char d; };

int main() {

    cout << "sizeof(Bad)  = " << sizeof(Bad)  << endl;
    cout << "sizeof(Good) = " << sizeof(Good) << endl;

    cout << "Bad offsets  : c=" << offsetof(Bad, c)
         << " i=" << offsetof(Bad, i) << " d=" << offsetof(Bad, d) << endl;
    cout << "alignof(int) = " << alignof(int) << endl;

    return 0;
}

/*
 *  Output:
 *        sizeof(Bad)  = 12
 *        sizeof(Good) = 8
 *        Bad offsets  : c=0 i=4 d=8
 *        alignof(int) = 4
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.5 : union → shared memory                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

union Value {
    int    i;
    float  f;
    char   c;
};

// Tagged union → kaunsa member active hai, khud track karo
struct Token {
    enum Kind { INT, FLOAT } kind;
    Value v;
};

int main() {

    cout << "sizeof(Value) = " << sizeof(Value) << "  (sabse bada)\n";

    Value val;
    val.i = 65;
    cout << "val.i = " << val.i << endl;
    val.f = 3.5f;                          // ab i invalid
    cout << "val.f = " << val.f << endl;

    Token t{Token::FLOAT, {}};
    t.v.f = 9.81f;
    if (t.kind == Token::FLOAT) cout << "token float = " << t.v.f << endl;

    return 0;
}

/*
 *  Output:
 *        sizeof(Value) = 4  (sabse bada)
 *        val.i = 65
 *        val.f = 3.5
 *        token float = 9.81
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.6 : enum (plain) → problems                                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

enum Day { MON = 1, TUE, WED, THU, FRI, SAT, SUN };   // 1..7
enum Level { LOW = 10, MEDIUM = 20, HIGH = 30 };

int main() {

    Day d = WED;
    cout << "WED = " << d << endl;              // int mein convert

    int x = FRI + 1;                             // math bhi chal gaya
    cout << "FRI + 1 = " << x << endl;

    // ⚠ Problem: alag enums compare ho jaate (bekaar ka logic)
    if (d < HIGH) cout << "WED < HIGH ?? (meaningless but compiles)\n";

    return 0;
}

/*
 *  Output:
 *        WED = 3
 *        FRI + 1 = 6
 *        WED < HIGH ?? (meaningless but compiles)
 *
 *  ✔ Compiler warning deta hai: comparison between different
 *    enumeration types. Isliye → enum class
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.7 : enum class → type-safe                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

enum class Status : char { Active = 'A', Blocked = 'B' };  // char base
enum class Signal { Red, Yellow, Green };

string toText(Signal s) {
    switch (s) {
        case Signal::Red:    return "RUKO";
        case Signal::Yellow: return "TAIYAAR";
        case Signal::Green:  return "CHALO";
    }
    return "?";
}

int main() {

    Signal s = Signal::Yellow;             // naam ke saath scope
    cout << "Signal : " << toText(s) << endl;

    // int x = s;                         ✘ error
    int x = static_cast<int>(s);          // ✔ explicit
    cout << "int    : " << x << endl;

    Status st = Status::Blocked;
    cout << "Status : " << static_cast<char>(st) << endl;
    cout << "sizeof(Status) = " << sizeof(Status) << " byte\n";

    return 0;
}

/*
 *  Output:
 *        Signal : TAIYAAR
 *        int    : 1
 *        Status : B
 *        sizeof(Status) = 1 byte
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 30.8 : Bit fields + enum as flags                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

struct FilePerm {
    unsigned read  : 1;      // sirf 1 bit
    unsigned write : 1;
    unsigned exec  : 1;
    unsigned level : 3;      // 0-7
};

// Flags pattern (bitmask)
enum Perm : unsigned { READ = 1, WRITE = 2, EXEC = 4 };

int main() {

    FilePerm p{1, 0, 1, 5};
    cout << "sizeof(FilePerm) = " << sizeof(p) << endl;
    cout << "read=" << p.read << " write=" << p.write
         << " exec=" << p.exec << " level=" << p.level << endl;

    unsigned mine = READ | EXEC;          // bits jodo
    cout << "has WRITE? " << ((mine & WRITE) ? "haan" : "nahi") << endl;
    mine |= WRITE;                        // add
    mine &= ~EXEC;                        // remove
    cout << "flags = " << mine << "  (READ + WRITE)\n";

    return 0;
}

/*
 *  Output:
 *        sizeof(FilePerm) = 4
 *        read=1 write=0 exec=1 level=5
 *        has WRITE? nahi
 *        flags = 3  (READ + WRITE)
 */
