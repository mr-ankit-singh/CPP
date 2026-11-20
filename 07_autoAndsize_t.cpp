/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         auto  AND  size_t  IN C++                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART 1  :  auto  KEYWORD                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  auto kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ auto ek keyword hai jo compiler ko khud data type decide karne deta hai.
 *  ✔ Programmer ko data type likhna nahi padta
 *  ✔ C++11 se introduce hua hai
 *  ✔ Compile time pe type decide hota hai → runtime pe nahi
 *  ✔ Code short aur readable ho jaata hai
 *
 *  Syntax:
 *        auto variable_name = value ;
 *
 *  Example:
 *        auto x    = 10;       // int
 *        auto y    = 3.14;     // double
 *        auto ch   = 'A';      // char
 *        auto name = "Dev";    // const char*
 *        auto flag = true;     // bool
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         auto  KE USES                                                    │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  USE 1 → Simple Variables
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Value dekh ke compiler type decide karta hai
 *
 *        auto a = 5;        // int
 *        auto b = 5.5;      // double
 *        auto c = 5.5f;     // float  (f lagao)
 *        auto d = 'Z';      // char
 *        auto e = true;     // bool
 *
 *
 *  USE 2 → Loops mein (Range-based for loop)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Array/vector ke elements pe loop karte waqt
 *  ✔ Type likhna nahi padta → auto khud samajh leta hai
 *
 *        int arr[] = {1, 2, 3, 4, 5};
 *        for (auto x : arr) {       // x automatically int
 *            cout << x;
 *        }
 *
 *
 *  USE 3 → Complex Types ke saath (Iterator)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Long type names likhne se bachao
 *
 *        // Bina auto → bahut lamba likhna padta
 *        vector<int>::iterator it = v.begin();
 *
 *        // auto ke saath → clean aur short
 *        auto it = v.begin();
 *
 *
 *  USE 4 → Function Return Type
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ C++14 se function return type bhi auto ho sakti hai
 *  ✔ Compiler return statement dekh ke type decide karta hai
 *
 *        auto add(int a, int b) {
 *            return a + b;    // int return hoga → auto = int
 *        }
 *
 *
 *  USE 5 → auto& (Reference ke saath)
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ auto& → reference milta hai, copy nahi
 *  ✔ Large objects ke liye efficient hota hai
 *
 *        for (auto& x : arr) {   // reference → original modify hoga
 *            x = x * 2;
 *        }
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         auto  KI LIMITATIONS                                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ⚠ auto se declare karte waqt initialize karna ZAROORI hai
 *        auto x;        // ❌ Error → value nahi di, type kaise pata?
 *        auto x = 10;   // ✔ Sahi
 *
 *  ⚠ Function parameters mein auto → C++20 se hi allowed
 *        void func(auto x) { }   // ✔ C++20 (abbreviated template)
 *        [](auto x) { }          // ✔ lambda mein C++14 se
 *
 *  ⚠ auto float aur double mein confuse ho sakta hai
 *        auto x = 5.5;    // double  (float nahi!)
 *        auto x = 5.5f;   // float   (f zaroori hai)
 *
 *  ┌──────────────┬───────────────────────────────────────────────────────────┐
 *  │  Value       │  auto ka type                                             │
 *  ├──────────────┼───────────────────────────────────────────────────────────┤
 *  │  10          │  int                                                      │
 *  │  10L         │  long                                                     │
 *  │  10LL        │  long long                                                │
 *  │  10.0        │  double                                                   │
 *  │  10.0f       │  float                                                    │
 *  │  'A'         │  char                                                     │
 *  │  true/false  │  bool                                                     │
 *  │  "hello"     │  const char*                                              │
 *  └──────────────┴───────────────────────────────────────────────────────────┘
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │            auto  KE HIDDEN RULES  (const / & drop hote hain)             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        const int  cx = 5;
 *        const int& rx = cx;
 *
 *   DECLARATION              TYPE BANTA HAI      KYUN
 *   ───────────────────────  ──────────────────  ────────────────────
 *   auto a = rx;             int                 const + & hat gaye
 *                                                (COPY banti hai)
 *   auto& b = rx;            const int&          & likha → ref,
 *                                                const bacha
 *   const auto& c = x;       const int&          read-only, no copy ✔
 *   auto* p = &cx;           const int*          pointer
 *   decltype(auto) d = rx;   const int&          jaisa hai waisa
 *   auto&& f = 5;            int&&               forwarding ref
 *
 *  ⚠ BRACE GOTCHA:
 *        auto x{5};        // int  (C++17)
 *        auto y = {5};     // std::initializer_list<int> !!
 *        auto z = {1, 2};  // initializer_list<int>
 *
 *  ✔ Structured binding (C++17):
 *        auto [name, age] = std::pair{"Ankit", 21};
 *
 *  ✔ KAB auto use karein:
 *        type obvious ho ( auto v = make_unique<Car>() ),
 *        type lamba ho (iterators), lambda store karna ho
 *  ⚠ KAB avoid:  jab type padhne waale ko samajh na aaye
 *        auto r = calculate();   // kya return hua? unclear
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART 2  :  size_t  TYPE                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  size_t kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ size_t ek special unsigned integer type hai
 *  ✔ Memory size aur array index store karne ke liye use hota hai
 *  ✔ Hamesha positive (non-negative) hota hai → unsigned
 *  ✔ sizeof() operator ka return type → size_t hota hai
 *  ✔ <cstddef> ya <string> header mein defined hai
 *  ✔ 32-bit system  → 4 bytes  (0 to 4,294,967,295)
 *     64-bit system  → 8 bytes  (0 to 18,446,744,073,709,551,615)
 *
 *  Syntax:
 *        size_t variable_name = value ;
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         size_t  KE USES                                                  │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  USE 1 → sizeof() ka result store karna
 *  ────────────────────────────────────────────────────────────────────────────
 *        size_t s = sizeof(int);    // 4
 *        size_t s = sizeof(double); // 8
 *
 *
 *  USE 2 → Array size aur index
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Array ka index kabhi negative nahi hota → size_t perfect hai
 *
 *        int arr[5] = {10, 20, 30, 40, 50};
 *        for (size_t i = 0; i < 5; i++) {
 *            cout << arr[i];
 *        }
 *
 *
 *  USE 3 → String ki length
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ string.length() aur string.size() → size_t return karte hain
 *
 *        string name = "Dev";
 *        size_t len  = name.length();   // 5
 *
 *
 *  USE 4 → Vector/Container ka size
 *  ────────────────────────────────────────────────────────────────────────────
 *        vector<int> v = {1, 2, 3, 4};
 *        size_t sz = v.size();    // 4
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         int  vs  size_t  COMPARISON                                      │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌──────────────────────┬───────────────────────────────────────────────────┐
 *  │   int                │   size_t                                          │
 *  ├──────────────────────┼───────────────────────────────────────────────────┤
 *  │ Signed (+ aur -)     │ Unsigned (sirf +)                                 │
 *  │ -2B to +2B (32-bit)  │ 0 to 4B  (32-bit)                                 │
 *  │ General purpose      │ Memory/size ke liye best                          │
 *  │ Negative ho sakta    │ Kabhi negative nahi                               │
 *  │ sizeof → int nahi    │ sizeof → size_t return karta                      │
 *  └──────────────────────┴───────────────────────────────────────────────────┘
 *
 *  ⚠ size_t ko int se compare karte waqt warning aa sakti hai
 *        int n = 5;
 *        size_t s = 5;
 *        if (n == s) { }   // ⚠ signed/unsigned comparison warning
 *
 *  ⚠ UNDERFLOW TRAP (sabse common bug):
 *        size_t s = 0;
 *        s - 1   →  18446744073709551615  (negative nahi hota!)
 *
 *        // ✘ ulta loop → kabhi khatam nahi hoga
 *        for (size_t i = n - 1; i >= 0; --i)
 *        // ✔ sahi tarika
 *        for (size_t i = n; i-- > 0; )
 *
 *  ✔ Related types:
 *        ptrdiff_t  → do pointers ka farak (signed)
 *        std::ssize(v) (C++20) → signed size, int se compare safe
 *        "%zu"      → printf mein size_t print karna
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : auto → Basic Variables
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <typeinfo>    // typeid() ke liye → type name dekhna
using namespace std;

int main() {

    auto a = 10;       // int
    auto b = 3.14;     // double
    auto c = 3.14f;    // float
    auto d = 'Z';      // char
    auto e = true;     // bool
    auto f = "Hello";  // const char*

    cout << "── auto Variables ──"                      << endl;
    cout << "a = " << a << " | type : " << typeid(a).name() << endl;
    cout << "b = " << b << " | type : " << typeid(b).name() << endl;
    cout << "c = " << c << " | type : " << typeid(c).name() << endl;
    cout << "d = " << d << " | type : " << typeid(d).name() << endl;
    cout << "e = " << e << " | type : " << typeid(e).name() << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : auto → Loops mein
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int arr[] = {10, 20, 30, 40, 50};

    // auto → copy milti hai (original change nahi hoga)
    cout << "── auto (copy) ──"      << endl;
    for (auto x : arr) {
        cout << x << " ";
    }
    cout << endl;

    // auto& → reference milta hai (original change hoga)
    cout << "── auto& (reference) ──" << endl;
    for (auto& x : arr) {
        x = x * 2;                   // original double kar diya
    }
    for (auto x : arr) {
        cout << x << " ";            // 20 40 60 80 100
    }
    cout << endl;

    // Vector ke saath auto iterator
    vector<int> v = {1, 2, 3, 4, 5};
    cout << "\n── Vector with auto ──"  << endl;

    // Bina auto → lamba likhna padta
    // vector<int>::iterator it = v.begin();

    // auto ke saath → clean
    for (auto it = v.begin(); it != v.end(); it++) {
        cout << *it << " ";
    }
    cout << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : auto → Function Return Type
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// auto return type → compiler decide karega
auto add(int a, int b) {
    return a + b;        // int return → auto = int
}

auto divide(double a, double b) {
    return a / b;        // double return → auto = double
}

auto getMessage() {
    return "Hello C++";  // const char* return
}

int main() {

    cout << "── auto Return Type ──"      << endl;
    cout << "add(5,3)      : " << add(5, 3)         << endl;  // 8
    cout << "divide(10,3)  : " << divide(10.0, 3.0) << endl;  // 3.333
    cout << "getMessage()  : " << getMessage()       << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : size_t → Basic Use
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

int main() {

    // sizeof() → size_t return karta hai
    size_t intSize    = sizeof(int);
    size_t doubleSize = sizeof(double);
    size_t charSize   = sizeof(char);

    cout << "── sizeof() with size_t ──"             << endl;
    cout << "int    size : " << intSize    << " bytes" << endl;  // 4
    cout << "double size : " << doubleSize << " bytes" << endl;  // 8
    cout << "char   size : " << charSize   << " bytes" << endl;  // 1

    // String length → size_t
    string name = "Dev Singh";
    size_t len  = name.length();

    cout << "\n── String with size_t ──"             << endl;
    cout << "Name   : " << name                      << endl;
    cout << "Length : " << len                       << endl;  // 11

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : size_t → Array & Loop
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int arr[] = {10, 20, 30, 40, 50};

    // Array ka size size_t mein
    size_t arrSize = sizeof(arr) / sizeof(arr[0]);

    cout << "── Array with size_t ──"           << endl;
    cout << "Array Size : " << arrSize           << endl;  // 5

    // size_t se loop → index kabhi negative nahi hoga
    for (size_t i = 0; i < arrSize; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : auto  +  size_t  ek saath
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> students = {"Dev", "Nandini", "Shivani", "Muskan"};

    // size() → size_t return karta hai
    size_t total = students.size();
    cout << "Total Students : " << total << endl;

    // auto + size_t loop → clean aur safe
    cout << "\n── Student List ──"               << endl;
    for (size_t i = 0; i < students.size(); i++) {
        auto name = students[i];                 // auto → string
        cout << i + 1 << ". " << name           << endl;
    }

    // Range-based loop with auto
    cout << "\n── Range Loop ──"                 << endl;
    for (auto& s : students) {
        size_t len = s.length();                 // har naam ki length
        cout << s << " → " << len << " chars"   << endl;
    }

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : auto → const / reference kab drop hote hain
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <type_traits>
using namespace std;

int main() {

    int        x  = 10;
    const int& rx = x;

    auto           a = rx;       // int        (copy)
    auto&          b = rx;       // const int&
    const auto&    c = x;        // const int&
    decltype(auto) d = rx;       // const int&

    cout << boolalpha;
    cout << "a is int        : " << is_same_v<decltype(a), int> << endl;
    cout << "b is const int& : " << is_same_v<decltype(b), const int&>
         << endl;
    cout << "c is const int& : " << is_same_v<decltype(c), const int&>
         << endl;
    cout << "d is const int& : " << is_same_v<decltype(d), const int&>
         << endl;

    a = 99;                      // ✔ copy hai → x par asar nahi
    cout << "a = 99 ke baad x = " << x << endl;

    // Brace gotcha
    auto p{5};
    auto q = {5};
    cout << "auto p{5}   int?              "
         << is_same_v<decltype(p), int> << endl;
    cout << "auto q = {5} initializer_list? "
         << is_same_v<decltype(q), initializer_list<int>> << endl;
    return 0;
}

/*
 *  Output:
 *        a is int        : true
 *        b is const int& : true
 *        c is const int& : true
 *        d is const int& : true
 *        a = 99 ke baad x = 10
 *        auto p{5}   int?              true
 *        auto q = {5} initializer_list? true
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : auto with map, structured binding, lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <map>
#include <string>
using namespace std;

auto describe(auto value) {               // C++20 auto parameter
    return value * 2;
}

int main() {

    map<string, int> stock = {{"pen", 10}, {"book", 4}};

    // Bina auto: map<string,int>::iterator it = stock.begin();
    for (auto it = stock.begin(); it != stock.end(); ++it)
        cout << it->first << " → " << it->second << endl;

    // Structured binding (C++17)
    for (const auto& [item, qty] : stock)
        cout << item << " qty " << qty << endl;

    auto square = [](auto n) { return n * n; };   // generic lambda
    cout << "square(4)   = " << square(4)   << endl;
    cout << "square(1.5) = " << square(1.5) << endl;
    cout << "describe(21) = " << describe(21) << endl;
    return 0;
}

/*
 *  Output:
 *        book → 4
 *        pen → 10
 *        book qty 4
 *        pen qty 10
 *        square(4)   = 16
 *        square(1.5) = 2.25
 *        describe(21) = 42
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : size_t underflow trap + safe reverse loop
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <cstdio>
using namespace std;

int main() {

    size_t zero = 0;
    cout << "size_t 0 - 1 = " << zero - 1 << "  ← wrap around!\n";

    vector<int> v = {10, 20, 30};

    // ✔ Safe reverse loop
    cout << "reverse: ";
    for (size_t i = v.size(); i-- > 0; ) cout << v[i] << " ";
    cout << endl;

    // ✔ C++20 ssize → signed, int ke saath compare safe
    for (int i = 0; i < ssize(v); ++i) {}
    cout << "ssize(v) = " << ssize(v) << endl;

    printf("printf %%zu → %zu\n", v.size());
    return 0;
}

/*
 *  Output:
 *        size_t 0 - 1 = 18446744073709551615  ← wrap around!
 *        reverse: 30 20 10
 *        ssize(v) = 3
 *        printf %zu → 3
 */
