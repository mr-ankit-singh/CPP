/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║          TYPE TRAITS,  SFINAE,  if constexpr,  CONCEPTS (C++20)           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Problem kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Template KISI BHI type ko accept karta hai
 *        template <typename T> T square(T x) { return x * x; }
 *        square("hello");   → 50 line ka confusing error!
 *  ✔ Hum chahte hain: sirf NUMBERS allowed, aur saaf error
 *
 *  Solution ka evolution:
 *  ────────────────────────────────────────────────────────────────────────────
 *   C++11  → type_traits + SFINAE (enable_if)   ← mushkil syntax
 *   C++17  → if constexpr                       ← andar branch
 *   C++20  → CONCEPTS + requires                ← saaf ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  TYPE TRAITS  (<type_traits>)                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Compile time par type ke baare mein SAWAAL / BADLAV
 *
 *   TRAIT (sawaal)                 TRUE KAB
 *   ─────────────────────────────  ──────────────────────────────
 *   is_integral_v<T>               int, char, bool, long ...
 *   is_floating_point_v<T>         float, double
 *   is_arithmetic_v<T>             integral ya floating
 *   is_pointer_v<T>                T*
 *   is_reference_v<T>              T& / T&&
 *   is_const_v<T>                  const T
 *   is_same_v<T, U>                dono same type
 *   is_base_of_v<Base, Derived>    inheritance
 *   is_class_v<T>                  class / struct
 *
 *   TRAIT (badlav)                 RESULT
 *   ─────────────────────────────  ──────────────────────────────
 *   remove_const_t<const int>      int
 *   remove_reference_t<int&>       int
 *   remove_pointer_t<int*>         int
 *   add_pointer_t<int>             int*
 *   decay_t<const int&>            int  (function param jaisa)
 *   conditional_t<B, T, F>         B true → T, warna F
 *   common_type_t<int, double>     double
 *
 *  ✔ _v = ::value (C++17),  _t = ::type (C++14) shortcut
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SFINAE  &  enable_if  (purana tarika)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  SFINAE = "Substitution Failure Is Not An Error"
 *  ✔ Template mein type daalne par galti → ERROR nahi, bas wo
 *    overload candidate list se HAT jaata hai
 *
 *        template <typename T,
 *                  std::enable_if_t<std::is_integral_v<T>, int> = 0>
 *        void f(T x);         // sirf integral types ke liye
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  if constexpr  (C++17)                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        if constexpr (std::is_integral_v<T>) { ... }
 *        else { ... }
 *
 *  ✔ Condition COMPILE TIME par check → jo branch false hai uska
 *    code compile hi NAHI hota (normal if mein dono compile)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  CONCEPTS  (C++20,  <concepts>)                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Concept = type par lagne wali NAMED condition
 *
 *        template <typename T>
 *        concept Number = std::is_arithmetic_v<T>;
 *
 *  Use karne ke 4 tarike:
 *        template <Number T> T sq(T x);                 // 1
 *        template <typename T> requires Number<T> ...   // 2
 *        template <typename T> T sq(T x) requires Number<T>; // 3
 *        Number auto sq(Number auto x);                 // 4 (short)
 *
 *  requires expression → "ye code valid hona chahiye":
 *        template <typename T>
 *        concept Printable = requires(T x) {
 *            { std::cout << x };              // ye compile ho
 *            { x.size() } -> std::convertible_to<size_t>;
 *        };
 *
 *  Standard concepts (<concepts>):
 *        integral, floating_point, signed_integral,
 *        same_as<T,U>, derived_from<D,B>, convertible_to<F,T>,
 *        equality_comparable, totally_ordered, invocable<F,Args>,
 *        copyable, movable, default_initializable ...
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA          VERSION  READABLE?  ERROR MESSAGE
 *   ──────────────  ───────  ─────────  ─────────────────────────
 *   enable_if       C++11    ✘ mushkil  lamba, confusing
 *   if constexpr    C++17    ✔          andar ka branch hi chune
 *   concepts        C++20    ✔✔         "constraint not satisfied"
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.1 : Type traits → sawaal puchna                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
#include <string>
#include <cstdint>
using namespace std;

struct Animal {};
struct Dog : Animal {};

int main() {

    cout << boolalpha;
    cout << "is_integral<int>         : " << is_integral_v<int>       << endl;
    cout << "is_integral<double>      : " << is_integral_v<double>    << endl;
    cout << "is_floating_point<float> : " << is_floating_point_v<float>
         << endl;
    cout << "is_pointer<int*>         : " << is_pointer_v<int*>       << endl;
    cout << "is_same<int, int32_t>    : " << is_same_v<int, int32_t>  << endl;
    cout << "is_class<string>         : " << is_class_v<string>       << endl;
    cout << "is_base_of<Animal, Dog>  : " << is_base_of_v<Animal, Dog>
         << endl;
    return 0;
}

/*
 *  Output:
 *        is_integral<int>         : true
 *        is_integral<double>      : false
 *        is_floating_point<float> : true
 *        is_pointer<int*>         : true
 *        is_same<int, int32_t>    : true
 *        is_class<string>         : true
 *        is_base_of<Animal, Dog>  : true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.2 : Type transformations (_t traits)                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

int main() {

    using A = remove_const_t<const int>;          // int
    using B = remove_reference_t<double&>;        // double
    using C = remove_pointer_t<char*>;            // char
    using D = decay_t<const int&>;                // int
    using E = conditional_t<(sizeof(int) == 4), long, short>;
    using F = common_type_t<int, float, double>;  // double

    cout << boolalpha;
    cout << "A is int    : " << is_same_v<A, int>    << endl;
    cout << "B is double : " << is_same_v<B, double> << endl;
    cout << "C is char   : " << is_same_v<C, char>   << endl;
    cout << "D is int    : " << is_same_v<D, int>    << endl;
    cout << "E is long   : " << is_same_v<E, long>   << endl;
    cout << "F is double : " << is_same_v<F, double> << endl;
    return 0;
}

/*
 *  Output:
 *        A is int    : true
 *        B is double : true
 *        C is char   : true
 *        D is int    : true
 *        E is long   : true
 *        F is double : true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.3 : static_assert + type trait                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

template <typename T>
T average(T a, T b) {
    static_assert(is_arithmetic_v<T>,
                  "average() sirf numbers ke liye hai!");
    return (a + b) / 2;
}

int main() {
    cout << average(4, 8)     << endl;
    cout << average(2.5, 3.5) << endl;
    // average(string("a"), string("b"));
    //   → error: static assertion failed: average() sirf numbers...
    return 0;
}

/*
 *  Output:
 *        6
 *        3
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.4 : SFINAE with enable_if (C++11 style)                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <type_traits>
using namespace std;

// Sirf integral types ke liye
template <typename T, enable_if_t<is_integral_v<T>, int> = 0>
void describe(T x) { cout << x << " → integer version\n"; }

// Sirf floating types ke liye
template <typename T, enable_if_t<is_floating_point_v<T>, int> = 0>
void describe(T x) { cout << x << " → floating version\n"; }

int main() {
    describe(10);
    describe(3.14);
    describe('A');          // char bhi integral hai
    // describe("hi");      → koi overload match nahi (error)
    return 0;
}

/*
 *  Output:
 *        10 → integer version
 *        3.14 → floating version
 *        A → integer version
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.5 : if constexpr (C++17)                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>
using namespace std;

template <typename T>
string toText(const T& x) {
    if constexpr (is_same_v<T, string>) {
        return "\"" + x + "\"";
    } else if constexpr (is_arithmetic_v<T>) {
        return to_string(x);          // string ke liye compile hi nahi
    } else if constexpr (is_pointer_v<T>) {
        return x ? "ptr→" + toText(*x) : "nullptr";
    } else {
        return "[unknown type]";
    }
}

int main() {
    int n = 7;
    cout << toText(42)           << endl;
    cout << toText(string("hi")) << endl;
    cout << toText(&n)           << endl;
    cout << toText(vector<int>{}) << endl;
    return 0;
}

/*
 *  Output:
 *        42
 *        "hi"
 *        ptr→7
 *        [unknown type]
 *
 *  ✔ Normal "if" hota toh to_string(string) bhi compile hota
 *    aur ERROR aata
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.6 : Concepts → apna concept + 4 syntax                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <concepts>
#include <type_traits>
using namespace std;

template <typename T>
concept Number = is_arithmetic_v<T>;

template <Number T>                              // tarika 1
T square(T x) { return x * x; }

template <typename T> requires Number<T>         // tarika 2
T cube(T x) { return x * x * x; }

template <typename T>
T twice(T x) requires Number<T> { return 2 * x; }   // tarika 3

Number auto half(Number auto x) { return x / 2; }  // tarika 4

int main() {
    cout << square(5)   << endl;
    cout << cube(1.5)   << endl;
    cout << twice(21)   << endl;
    cout << half(9.0)   << endl;
    // square("hi");
    //   → error: template constraint failure ... 'Number<const char*>'
    //     evaluated to false     (chhota aur saaf message ✔)
    return 0;
}

/*
 *  Output:
 *        25
 *        3.375
 *        42
 *        4.5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.7 : requires expression → behaviour check                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <concepts>
#include <string>
#include <vector>
#include <list>
using namespace std;

// "Jiska .size() ho aur jis par [] chale"
template <typename T>
concept RandomAccessContainer = requires(T c, size_t i) {
    { c.size() } -> convertible_to<size_t>;
    c[i];
};

// "Jo cout mein print ho sake"
template <typename T>
concept Printable = requires(ostream& os, T x) { os << x; };

template <RandomAccessContainer C>
void printMiddle(const C& c) {
    cout << "middle = " << c[c.size() / 2] << endl;
}

void show(const Printable auto& x) { cout << "show: " << x << endl; }

int main() {
    printMiddle(vector<int>{1, 2, 3, 4, 5});
    printMiddle(string("abcde"));
    // printMiddle(list<int>{1, 2, 3});   → list mein [] nahi → error

    show(42);
    show("text");
    cout << boolalpha << "list RandomAccess? "
         << RandomAccessContainer<list<int>> << endl;
    return 0;
}

/*
 *  Output:
 *        middle = 3
 *        middle = c
 *        show: 42
 *        show: text
 *        list RandomAccess? false
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 39.8 : Standard concepts + concept overloading                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <concepts>
#include <string>
using namespace std;

void info(integral auto x)       { cout << x << " : integral\n"; }
void info(floating_point auto x) { cout << x << " : floating\n"; }
void info(const string& s)       { cout << s << " : string\n"; }

struct Shape { virtual ~Shape() = default; };
struct Circle : Shape {};
struct Car {};

template <typename T>
void draw(const T&) requires derived_from<T, Shape> {
    cout << "drawing a shape ✔\n";
}

int main() {
    info(10);
    info(2.5f);
    info(string("hello"));

    draw(Circle{});
    // draw(Car{});   → error: Car derived_from Shape nahi
    return 0;
}

/*
 *  Output:
 *        10 : integral
 *        2.5 : floating
 *        hello : string
 *        drawing a shape ✔
 */
