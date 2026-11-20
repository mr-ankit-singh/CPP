/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  MODERN C++  →  C++11 / 14 / 17 FEATURES                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Is file mein C++17 tak ke wo features jo pehle ki files
 *  mein nahi aaye (ya sirf naam aaya):
 *  ────────────────────────────────────────────────────────────────────────────
 *   FEATURE                   VERSION   KAAM
 *   ────────────────────────  ────────  ───────────────────────
 *   uniform init { }          C++11     narrowing se bachao
 *   nullptr                   C++11     NULL ka type-safe roop
 *   decltype                  C++11     expression ka type
 *   = default / = delete      C++11     special functions control
 *   override / final          C++11     virtual safety
 *   std::initializer_list     C++11     {1,2,3} lene wala ctor
 *   digit separator 1'000     C++14     padhne mein aasaan
 *   binary literal 0b1010     C++14
 *   structured bindings       C++17     auto [a, b] = pair
 *   std::optional             C++17     value ho bhi / na bhi
 *   std::variant              C++17     type-safe union
 *   std::any                  C++17     koi bhi type
 *   inline variables          C++17     header mein global
 *   [[nodiscard]] etc.        C++17     attributes
 *   nested namespace a::b     C++17     (32 file)
 *   if constexpr              C++17     (39 file)
 *   fold expressions          C++17     (38 file)
 *   string_view               C++17     (25 file)
 *   filesystem                C++17     (InstallingLibraries)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  std::optional<T>                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ "Value ho bhi sakti hai, nahi bhi" → -1 / nullptr jaise
 *    magic values ki zaroorat nahi
 *
 *        std::optional<int> find(...);
 *        if (auto r = find(...)) use(*r);
 *        r.value();           // khaali → bad_optional_access
 *        r.value_or(0);       // khaali → default
 *        r.has_value();  r.reset();  std::nullopt
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  std::variant<A, B, C>                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Ek time par in types mein se KOI EK (type-safe union)
 *
 *        std::variant<int, std::string> v = 5;
 *        v = "hi";
 *        std::get<std::string>(v);         // galat type → throw
 *        std::get_if<int>(&v);             // pointer ya nullptr
 *        std::holds_alternative<int>(v);
 *        v.index();                        // kaunsa type (0, 1..)
 *        std::visit(visitor, v);           // har type ka handler
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  std::any                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ KOI BHI type rakh sakta hai (runtime par pata chalta)
 *        std::any a = 5;  a = std::string("x");
 *        std::any_cast<std::string>(a);   // galat → bad_any_cast
 *  ⚠ Slow + type safety kam → variant better (types pata ho toh)
 *
 *   POINT          union      variant        any
 *   ─────────────  ─────────  ─────────────  ─────────────────
 *   Types          fixed      fixed list     koi bhi
 *   Type safe      NAHI       HAAN           runtime check
 *   Heap           nahi       nahi           ho sakta hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  ATTRIBUTES                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   ATTRIBUTE              KAAM
 *   ─────────────────────  ─────────────────────────────────────
 *   [[nodiscard]]          return value ignore kiya → warning
 *   [[maybe_unused]]       unused warning band
 *   [[deprecated("msg")]]  purana hai → warning
 *   [[fallthrough]]        switch mein (14 file)
 *   [[noreturn]]           function kabhi return nahi karta
 *   [[likely]]/[[unlikely]] branch hint (C++20)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.1 : Uniform init, narrowing, nullptr, literals                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

void f(int)   { cout << "  f(int)\n"; }
void f(int*)  { cout << "  f(int*)\n"; }

int main() {

    int a{5};                        // uniform initialization
    int b{};                         // 0
    vector<int> v{1, 2, 3};
    // int c{3.7};                   ✘ error: narrowing (data loss)
    int d = 3.7;                     // = se chupchaap 3 (warning)
    cout << a << " " << b << " " << v.size() << " " << d << endl;

    cout << "f(0):\n";       f(0);         // int wala
    cout << "f(nullptr):\n"; f(nullptr);   // ✔ pointer wala

    long big   = 1'000'000'000;      // digit separator (C++14)
    int  mask  = 0b1010'1010;        // binary literal
    cout << big << " " << mask << endl;
    return 0;
}

/*
 *  Output:
 *        5 0 3 3
 *        f(0):
 *          f(int)
 *        f(nullptr):
 *          f(int*)
 *        1000000000 170
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.2 : decltype + auto + trailing return                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <type_traits>
using namespace std;

template <typename A, typename B>
auto add(A a, B b) -> decltype(a + b) {     // trailing return type
    return a + b;
}

int main() {

    int x = 5;
    decltype(x) y = 10;                     // y ka type = int
    decltype(x + 2.5) z = 0;                // double

    const int& ref = x;
    auto            a1 = ref;               // int  (const & hat gaya)
    decltype(auto)  a2 = ref;               // const int& (as-is)

    cout << boolalpha;
    cout << "y int?          " << is_same_v<decltype(y), int>     << endl;
    cout << "z double?       " << is_same_v<decltype(z), double>  << endl;
    cout << "a1 int?         " << is_same_v<decltype(a1), int>    << endl;
    cout << "a2 const int&?  " << is_same_v<decltype(a2), const int&>
         << endl;
    cout << "add(2, 1.5) =   " << add(2, 1.5) << endl;
    return 0;
}

/*
 *  Output:
 *        y int?          true
 *        z double?       true
 *        a1 int?         true
 *        a2 const int&?  true
 *        add(2, 1.5) =   3.5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.3 : = default, = delete, override, final                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

class NonCopyable {
public:
    NonCopyable() = default;                         // compiler wala
    NonCopyable(const NonCopyable&) = delete;        // copy band
    NonCopyable& operator=(const NonCopyable&) = delete;
};

void onlyInt(int x)    { cout << "onlyInt(" << x << ")\n"; }
void onlyInt(double)   = delete;                     // double band

class Base {
public:
    virtual ~Base() = default;
    virtual void show() const { cout << "Base\n"; }
};

class Derived final : public Base {                  // aage inherit nahi
public:
    void show() const override { cout << "Derived\n"; }
    // void shwo() const override {}   ✘ typo pakda gaya (override)
};
// class More : public Derived {};     ✘ Derived final hai

int main() {
    NonCopyable a;
    // NonCopyable b = a;               ✘ deleted
    (void)a;

    onlyInt(5);
    // onlyInt(2.5);                    ✘ deleted overload

    Derived d;
    const Base& b = d;
    b.show();
    return 0;
}

/*
 *  Output:
 *        onlyInt(5)
 *        Derived
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.4 : std::initializer_list constructor                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <initializer_list>
#include <vector>
using namespace std;

class Bag {
    vector<int> items;
public:
    Bag(initializer_list<int> list) : items(list) {
        cout << "  init_list ctor, size " << list.size() << endl;
    }
    Bag(int count, int value) : items(count, value) {
        cout << "  (count, value) ctor\n";
    }
    void show() const { for (int x : items) cout << x << " "; cout << endl; }
};

int main() {
    Bag a{1, 2, 3, 4};     a.show();
    Bag b(3, 9);           b.show();
    Bag c{3, 9};           c.show();    // ⚠ init_list jeet jaata hai!

    vector<int> v1(5, 1);  // 5 elements, sab 1
    vector<int> v2{5, 1};  // 2 elements: 5, 1
    cout << "v1.size=" << v1.size() << " v2.size=" << v2.size() << endl;
    return 0;
}

/*
 *  Output:
 *          init_list ctor, size 4
 *        1 2 3 4
 *          (count, value) ctor
 *        9 9 9
 *          init_list ctor, size 2
 *        3 9
 *        v1.size=5 v2.size=2
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.5 : Structured bindings (C++17)                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <map>
#include <tuple>
#include <string>
using namespace std;

struct Point { int x, y; };

pair<bool, string> login(const string& user) {
    if (user == "admin") return {true, "Welcome!"};
    return {false, "Access denied"};
}

int main() {

    auto [ok, msg] = login("admin");                 // pair
    cout << ok << " " << msg << endl;

    Point p{3, 4};
    auto [x, y] = p;                                 // struct
    cout << "x=" << x << " y=" << y << endl;

    int arr[3] = {7, 8, 9};
    auto [a, b, c] = arr;                            // array
    cout << a + b + c << endl;

    map<string, int> stock{{"pen", 10}, {"book", 3}};
    for (const auto& [item, qty] : stock)            // map loop
        cout << item << " → " << qty << endl;

    if (auto [it, inserted] = stock.insert({"pen", 99}); !inserted)
        cout << "pen pehle se hai: " << it->second << endl;
    return 0;
}

/*
 *  Output:
 *        1 Welcome!
 *        x=3 y=4
 *        24
 *        book → 3
 *        pen → 10
 *        pen pehle se hai: 10
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.6 : std::optional                                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <optional>
#include <string>
#include <vector>
using namespace std;

optional<int> findIndex(const vector<string>& v, const string& key) {
    for (size_t i = 0; i < v.size(); ++i)
        if (v[i] == key) return i;
    return nullopt;                               // "kuch nahi mila"
}

optional<int> parseAge(const string& s) {
    try { int a = stoi(s); if (a >= 0) return a; } catch (...) {}
    return {};
}

int main() {
    vector<string> names = {"ram", "shyam", "gita"};

    if (auto idx = findIndex(names, "gita"))
        cout << "gita mili index " << *idx << " par\n";

    auto missing = findIndex(names, "sita");
    cout << boolalpha << "sita mili? " << missing.has_value() << endl;
    cout << "value_or(-1) = " << missing.value_or(-1) << endl;

    try { missing.value(); }
    catch (const bad_optional_access&) { cout << "value() → exception\n"; }

    for (string s : {"25", "abc", "-3"})
        cout << s << " → " << parseAge(s).value_or(0) << endl;
    return 0;
}

/*
 *  Output:
 *        gita mili index 2 par
 *        sita mili? false
 *        value_or(-1) = -1
 *        value() → exception
 *        25 → 25
 *        abc → 0
 *        -3 → 0
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.7 : std::variant + std::visit                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <variant>
#include <string>
#include <vector>
using namespace std;

// "overloaded" trick → kai lambdas ko ek visitor banao
template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };

using Value = variant<int, double, string>;

int main() {

    Value v = 42;
    cout << "index = " << v.index() << ", int = " << get<int>(v) << endl;

    v = string("hello");
    cout << boolalpha << "holds string? "
         << holds_alternative<string>(v) << endl;

    if (auto p = get_if<int>(&v)) cout << *p;
    else cout << "get_if<int> → nullptr\n";

    try { get<double>(v); }
    catch (const bad_variant_access&) { cout << "get<double> → exception\n"; }

    vector<Value> list = {10, 2.5, string("text")};
    for (const auto& item : list) {
        visit(overloaded{
            [](int i)            { cout << "int    : " << i << endl; },
            [](double d)         { cout << "double : " << d << endl; },
            [](const string& s)  { cout << "string : " << s << endl; }
        }, item);
    }
    return 0;
}

/*
 *  Output:
 *        index = 0, int = 42
 *        holds string? true
 *        get_if<int> → nullptr
 *        get<double> → exception
 *        int    : 10
 *        double : 2.5
 *        string : text
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.8 : std::any                                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <any>
#include <string>
#include <vector>
using namespace std;

int main() {

    vector<any> bag = {42, 3.14, string("hi"), 'c'};

    for (const any& a : bag) {
        if (a.type() == typeid(int))
            cout << "int    " << any_cast<int>(a);
        else if (a.type() == typeid(double))
            cout << "double " << any_cast<double>(a);
        else if (a.type() == typeid(string))
            cout << "string " << any_cast<string>(a);
        else
            cout << "other type";
        cout << endl;
    }

    any x = 5;
    try { any_cast<string>(x); }
    catch (const bad_any_cast&) { cout << "any_cast galat type → exception\n"; }

    x.reset();
    cout << boolalpha << "has_value? " << x.has_value() << endl;
    return 0;
}

/*
 *  Output:
 *        int    42
 *        double 3.14
 *        string hi
 *        other type
 *        any_cast galat type → exception
 *        has_value? false
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 43.9 : Attributes → nodiscard, maybe_unused ...                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstdlib>
using namespace std;

[[nodiscard]] int computeImportant() { return 42; }

[[deprecated("newApi() use karo")]]
void oldApi() {}

[[noreturn]] void fatal(const char* msg) {
    cerr << "FATAL: " << msg << endl;
    exit(1);
}

int main() {

    int r = computeImportant();       // ✔ value use ki
    // computeImportant();            → warning: ignoring return value
    cout << "r = " << r << endl;

    [[maybe_unused]] int debugOnly = 7;   // unused warning nahi

    // oldApi();                      → warning: deprecated

    if (r < 0) [[unlikely]] fatal("negative");   // C++20 hint
    cout << "sab theek ✔" << endl;
    return 0;
}

/*
 *  Output:
 *        r = 42
 *        sab theek ✔
 */
