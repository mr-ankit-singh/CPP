/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                       MODERN C++  →  C++20 / C++23                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  C++20 = C++11 ke baad sabse bada update
 *  ────────────────────────────────────────────────────────────────────────────
 *   FEATURE                    KAAM                    FILE
 *   ─────────────────────────  ──────────────────────  ────────
 *   Concepts                   template constraints    39
 *   Ranges                     pipeline style algos    yahan
 *   Spaceship  <=>             saare compare ek saath  yahan
 *   std::span                  array ka "view"         yahan
 *   std::format                Python jaisa format     yahan
 *   Designated initializers    .x = 1                  yahan
 *   consteval / constinit      compile time            45
 *   Coroutines                 co_await, co_yield      51
 *   Modules                    #include ka replacement yahan
 *   Abbreviated templates      auto params             37
 *   starts_with / ends_with    string                  25
 *   std::source_location       __LINE__ replacement    33
 *   [[likely]] [[unlikely]]    branch hints            43
 *   <bit>, bit_cast            bit utilities           50
 *   jthread, stop_token        thread auto join        46
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RANGES  (<ranges>)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Purana:
 *        std::sort(v.begin(), v.end());
 *  Naya:
 *        std::ranges::sort(v);              // poora container
 *
 *  Views → LAZY pipeline (copy nahi, jab chahiye tab calculate)
 *        auto r = v | std::views::filter(isEven)
 *                   | std::views::transform(square)
 *                   | std::views::take(3);
 *
 *   VIEW                      KAAM
 *   ────────────────────────  ─────────────────────────────────
 *   views::filter(pred)       condition wale rakho
 *   views::transform(fn)      har element badlo
 *   views::take(n)            pehle n
 *   views::drop(n)            pehle n chhodo
 *   views::reverse            ulta
 *   views::iota(a, b)         a se b-1 tak numbers
 *   views::keys / values      map ke key / value
 *   views::split(delim)       string tukde
 *   views::enumerate (C++23)  index + value
 *   views::zip       (C++23)  do ranges saath
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THREE-WAY COMPARISON  <=>  (spaceship)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        auto operator<=>(const T&) const = default;
 *
 *  ✔ Ek line → == != < <= > >= SAB ban jaate hain
 *  ✔ a <=> b result:  < 0  (a chhota),  == 0,  > 0 (a bada)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  std::span<T>  (<span>)                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Contiguous data ka VIEW (pointer + size), copy nahi
 *  ✔ C-array, std::array, vector → sab ek hi function mein
 *        void print(std::span<const int> data);
 *  ✔ "array + size" alag-alag bhejne ka modern replacement
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  std::format  (<format>)                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::format("{} + {} = {}", 2, 3, 5)     // "2 + 3 = 5"
 *        std::format("{:.2f}", 3.14159)           // "3.14"
 *        std::format("{:>8}", "hi")               // right align
 *        std::format("{:08.3f}", 3.5)             // zero pad
 *        std::format("{:x} {:b}", 255, 5)         // hex, binary
 *        std::print("Hello {}\n", name);          // C++23
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  MODULES  (sirf jaankari)                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        // math.cppm
 *        export module math;
 *        export int add(int a, int b) { return a + b; }
 *
 *        // main.cpp
 *        import math;
 *        import std;          // C++23 → poori std library
 *
 *  ✔ #include ki tarah text copy nahi → compile bahut tez
 *  ✔ Macros leak nahi hote, include guards ki zaroorat nahi
 *  ⚠ Compiler / build system support abhi bhi badh raha hai
 *    (g++ -std=c++20 -fmodules-ts)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.1 : Ranges algorithms (container seedha do)                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <algorithm>
#include <ranges>
using namespace std;

struct Student { string name; int marks; };

int main() {

    vector<int> v = {5, 2, 9, 1, 7};
    ranges::sort(v);                               // begin/end nahi
    for (int x : v) cout << x << " ";
    cout << endl;

    cout << "max  = " << ranges::max(v) << endl;
    cout << "has 9? " << boolalpha << (ranges::find(v, 9) != v.end())
         << endl;

    // Projection → kis member se sort karna hai
    vector<Student> s = {{"Shivani", 70}, {"Nandini", 95}, {"Dev", 82}};
    ranges::sort(s, greater{}, &Student::marks);
    for (const auto& st : s) cout << st.name << "(" << st.marks << ") ";
    cout << endl;
    return 0;
}

/*
 *  Output:
 *        1 2 5 7 9
 *        max  = 9
 *        has 9? true
 *        Nandini(95) Dev(82) Shivani(70)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.2 : Views pipeline  ( | operator )                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <ranges>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Even numbers ka square, pehle 3
    auto result = nums
                | views::filter([](int n) { return n % 2 == 0; })
                | views::transform([](int n) { return n * n; })
                | views::take(3);

    cout << "even² take 3 : ";
    for (int x : result) cout << x << " ";
    cout << endl;

    cout << "reverse      : ";
    for (int x : nums | views::reverse | views::drop(7)) cout << x << " ";
    cout << endl;

    cout << "iota(1, 6)   : ";
    for (int i : views::iota(1, 6)) cout << i << " ";
    cout << endl;

    // nums abhi bhi same hai (views copy / modify nahi karte)
    cout << "nums.size()  : " << nums.size() << endl;
    return 0;
}

/*
 *  Output:
 *        even² take 3 : 4 16 36
 *        reverse      : 3 2 1
 *        iota(1, 6)   : 1 2 3 4 5
 *        nums.size()  : 10
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.3 : Views on map + string split                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <ranges>
using namespace std;

int main() {

    map<string, int> price = {{"apple", 120}, {"mango", 80},
                              {"kiwi", 200}};

    cout << "keys   : ";
    for (const auto& k : price | views::keys) cout << k << " ";
    cout << "\nvalues : ";
    for (int v : price | views::values) cout << v << " ";
    cout << endl;

    // Mehenge fruits (> 100)
    cout << "costly : ";
    for (const auto& [name, p] :
         price | views::filter([](const auto& kv) {
                     return kv.second > 100; }))
        cout << name << " ";
    cout << endl;

    string_view csv = "red,green,blue";
    cout << "split  : ";
    for (auto part : csv | views::split(','))
        cout << "[" << string_view(part.begin(), part.end()) << "] ";
    cout << endl;
    return 0;
}

/*
 *  Output:
 *        keys   : apple kiwi mango
 *        values : 120 200 80
 *        costly : apple kiwi
 *        split  : [red] [green] [blue]
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.4 : Spaceship operator <=>                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <compare>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Version {
    int major, minor, patch;
    // Ek line → == != < <= > >= sab (member order mein compare)
    auto operator<=>(const Version&) const = default;
};

int main() {

    Version a{1, 4, 2}, b{1, 10, 0};

    cout << boolalpha;
    cout << "a <  b : " << (a < b)  << endl;
    cout << "a == b : " << (a == b) << endl;
    cout << "a >= b : " << (a >= b) << endl;

    auto r = (5 <=> 3);
    cout << "5 <=> 3 > 0 ? " << (r > 0) << endl;

    vector<Version> list = {{2, 0, 0}, {1, 2, 3}, {1, 2, 0}};
    sort(list.begin(), list.end());              // < apne aap mila
    for (auto& v : list)
        cout << v.major << "." << v.minor << "." << v.patch << "  ";
    cout << endl;
    return 0;
}

/*
 *  Output:
 *        a <  b : true
 *        a == b : false
 *        a >= b : false
 *        5 <=> 3 > 0 ? true
 *        1.2.0  1.2.3  2.0.0
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.5 : std::span → ek function, saare arrays                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <span>
#include <vector>
#include <array>
using namespace std;

int sum(span<const int> data) {               // view, copy nahi
    int s = 0;
    for (int x : data) s += x;
    return s;
}

void doubleAll(span<int> data) {              // badal bhi sakte
    for (int& x : data) x *= 2;
}

int main() {

    int         c[]  = {1, 2, 3};
    array<int, 4> a  = {10, 20, 30, 40};
    vector<int>   v  = {5, 5, 5, 5, 5};

    cout << "C-array : " << sum(c) << endl;   // size apne aap
    cout << "array   : " << sum(a) << endl;
    cout << "vector  : " << sum(v) << endl;

    span<int> part(v.data() + 1, 3);          // beech ke 3
    doubleAll(part);
    cout << "after doubling middle: ";
    for (int x : v) cout << x << " ";
    cout << endl;

    cout << "first(2) sum: " << sum(span(a).first(2)) << endl;
    return 0;
}

/*
 *  Output:
 *        C-array : 6
 *        array   : 100
 *        vector  : 25
 *        after doubling middle: 5 10 10 10 5
 *        first(2) sum: 30
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.6 : std::format                                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <format>
#include <string>
using namespace std;

int main() {

    string name = "Ankit";
    int    age  = 22;
    double cgpa = 8.6789;

    cout << format("Naam: {}, Age: {}", name, age) << endl;
    cout << format("CGPA: {:.2f}", cgpa) << endl;
    cout << format("Order: {1} {0}", "world", "hello") << endl;

    // Alignment + width
    cout << format("|{:<8}|{:^8}|{:>8}|", "left", "mid", "right") << endl;
    cout << format("|{:*^12}|", "C++20") << endl;

    // Numbers
    cout << format("hex={:x} HEX={:#X} bin={:b} oct={:o}",
                   255, 255, 5, 8) << endl;
    cout << format("pad={:05} sign={:+}", 42, 7) << endl;

    // Table
    cout << format("{:<6}{:>6}\n{:<6}{:>6}\n", "Item", "Qty",
                   "Pen", 10);
    return 0;
}

/*
 *  Output:
 *        Naam: Ankit, Age: 22
 *        CGPA: 8.68
 *        Order: hello world
 *        |left    |  mid   |   right|
 *        |***C++20****|
 *        hex=ff HEX=0XFF bin=101 oct=10
 *        pad=00042 sign=+7
 *        Item     Qty
 *        Pen       10
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 44.7 : Designated init, constexpr containers etc.                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
#include <numbers>
using namespace std;

struct Config {
    string host = "localhost";
    int    port = 80;
    bool   ssl  = false;
};

int main() {

    // Designated initializers → kaunsa field, saaf dikhta hai
    Config c1{.port = 8080};                   // baaki default
    Config c2{.host = "api.site.com", .port = 443, .ssl = true};
    cout << c1.host << ":" << c1.port << " ssl=" << c1.ssl << endl;
    cout << c2.host << ":" << c2.port << " ssl=" << c2.ssl << endl;

    // <numbers> → math constants
    cout << "pi = " << numbers::pi << ", e = " << numbers::e << endl;

    // Range-for with initializer
    vector<string> v = {"a", "b", "c"};
    for (int i = 0; const auto& s : v) cout << i++ << ":" << s << " ";
    cout << endl;

    // contains / starts_with
    string url = "https://example.com";
    cout << boolalpha << "https? " << url.starts_with("https") << endl;
    return 0;
}

/*
 *  Output:
 *        localhost:8080 ssl=0
 *        api.site.com:443 ssl=1
 *        pi = 3.14159, e = 2.71828
 *        0:a 1:b 2:c
 *        https? true
 */
