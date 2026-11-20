/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               TOKENS IN C++                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Token kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Program ki sabse chhoti individual unit → Token kehlaati hai
 *  ✔ Jaise words ek sentence banate hain,
 *    waise hi tokens ek program banate hain
 *
 *  TYPES OF TOKENS:
 *  ┌─────┬──────────────────────────────┬─────────────────────────────────────┐
 *  │  1  │  Keywords                    │  int, return, class                 │
 *  │  2  │  Identifiers                 │  age, sum, myFunc                   │
 *  │  3  │  Constants / Literals        │  10, 3.14, 'A'                      │
 *  │  4  │  Strings (string literals)   │  "Hello"                            │
 *  │  5  │  Operators                   │  + - * / == &&                      │
 *  │  6  │  Punctuators (special sym.)  │  ; , { } ( ) [ ] #                  │
 *  └─────┴──────────────────────────────┴─────────────────────────────────────┘
 *
 *  ✔ White space (space, tab, newline) aur comments token NAHI
 *    hote → ye tokens ko ALAG karne ka kaam karte hain
 *
 *  Example → is line mein kitne tokens?
 *        int sum = a + 10;
 *        [int] [sum] [=] [a] [+] [10] [;]   →  7 tokens
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOKEN 1  →  KEYWORDS                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Pre-defined / Reserved words hote hain language mein
 *  ✔ Har keyword ka ek specific kaam hota hai
 *  ✔ Compiler ke liye reserved hain → variable name ke roop
 *    mein use NAHI kar sakte
 *  ✔ Redefine nahi kar sakte
 *  ✔ Hamesha lowercase mein likhe jaate hain
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │   C LANGUAGE  →  32 Keywords                                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   auto        double      int         struct
 *   break       else        long        switch
 *   case        enum        register    typedef
 *   char        extern      return      union
 *   const       float       short       unsigned
 *   continue    for         signed      void
 *   default     goto        sizeof      volatile
 *   do          if          static      while
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │   C++  →  31 Additional Keywords  (C keywords + yeh bhi)                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   asm            bool           catch          class
 *   const_cast     delete         dynamic_cast   explicit
 *   export         false          friend         inline
 *   mutable        namespace      new            operator
 *   private        protected      public         reinterpret_cast
 *   static_cast    template       this           throw
 *   true           try            typeid         typename
 *   using          virtual        wchar_t
 *
 *  ⚠ C++98 tak = 32 (C) + 31 (C++) = 63 Keywords
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │   MODERN C++ (11 / 20) ke naye keywords                                  │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   C++11 :  alignas      alignof      char16_t     char32_t
 *            constexpr    decltype     noexcept     nullptr
 *            static_assert             thread_local
 *   C++20 :  char8_t      concept      consteval    constinit
 *            co_await     co_return    co_yield     requires
 *
 *  ✔ Alternative operator keywords:
 *        and (&&)   or (||)   not (!)   xor (^)   bitand (&)
 *        bitor (|)  compl (~) and_eq   or_eq    xor_eq  not_eq
 *  ✔ Context-sensitive (sirf khaas jagah keyword): override,
 *    final, import, module
 *  ✔ register → C++17 se kaam nahi karta, sirf reserved
 *  ✔ Aaj C++ mein lagbhag 90+ reserved words hain
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOKEN 2  →  IDENTIFIERS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Variables, functions, arrays etc. ko naam dena → Identifier
 *
 *  RULES:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Letter ya underscore ( _ ) se start hona chahiye
 *  ✔ Sirf letters, digits, ya underscore allowed hain
 *  ✔ Koi aur special character allowed NAHI  (!, @, #, $ etc.)
 *  ✔ Keyword nahi hona chahiye
 *  ✔ White space allowed NAHI hai
 *  ✔ Length ki koi practical limit nahi (purane C mein sirf
 *    31 characters significant the)
 *  ✔ Case-sensitive hota hai  →  name ≠ Name ≠ NAME
 *  ⚠ _ + Capital letter (_Name) aur double underscore (__x) se
 *    shuru hone wale naam compiler / library ke liye RESERVED →
 *    apne code mein mat use karo
 *
 *  Naming styles:
 *        camelCase  → totalMarks      snake_case → total_marks
 *        PascalCase → StudentRecord   UPPER_CASE → MAX_SIZE
 *
 *  ┌──────────────────┬───────────────────────────────────────────────────────┐
 *  │  Valid           │  Invalid                                              │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  myVar           │  1myVar    (digit se start)                           │
 *  │  _count          │  my Var    (space hai beech mein)                     │
 *  │  total_sum       │  my@Var    (special char hai)                         │
 *  │  marks2          │  int       (keyword hai)                              │
 *  │  firstName       │  float     (keyword hai)                              │
 *  └──────────────────┴───────────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOKEN 3  →  CONSTANTS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        const data_type variable_name = value;
 *
 *  ✔ Fixed values hoti hain jo program execution mein
 *    change nahi hoti
 *  ✔ Kisi bhi data type ki ho sakti hain
 *  ✔ Literals bhi kehte hain inhe
 *  ✔ Literal constants ki memory location nahi hoti
 *  ✔ Agar change karne ki koshish karo → compiler error dega
 *
 *  TYPES OF CONSTANTS:
 *  ────────────────────────────────────────────────────────────────────────────
 *  ┌─────┬──────────────────────────────┬─────────────────────────────────────┐
 *  │  #  │  Type                        │  Example                            │
 *  ├─────┼──────────────────────────────┼─────────────────────────────────────┤
 *  │  1  │  Integer Constant            │  10, -5, 0, 999                     │
 *  │  2  │  Real / Float Constant       │  3.14, -2.5, 0.001                  │
 *  │  3  │  Octal Constant              │  017, 045   (0 se)                  │
 *  │  4  │  Hexadecimal Constant        │  0x1A, 0xFF (0x se)                 │
 *  │  5  │  Binary Constant (C++14)     │  0b1010                             │
 *  │  6  │  Character Constant          │  'A', 'z', '9'                      │
 *  │  7  │  String Constant             │  "Hello", "C++"                     │
 *  │  8  │  Boolean Constant            │  true, false                        │
 *  │  9  │  Pointer Literal (C++11)     │  nullptr                            │
 *  └─────┴──────────────────────────────┴─────────────────────────────────────┘
 *
 *  Literal SUFFIXES (type batate hain):
 *  ────────────────────────────────────────────────────────────────────────────
 *   10u  → unsigned      10L → long       10LL → long long
 *   3.14f → float        3.14 → double    3.14L → long double
 *   1'000'000 → digit separator (C++14, sirf padhne ke liye)
 *   1.5e3 → 1500 (scientific)
 *
 *  Constant banane ke 4 tarike:
 *  ────────────────────────────────────────────────────────────────────────────
 *   const int A = 5;        → runtime value bhi ho sakti
 *   constexpr int B = 5;    → compile time pakka (45 file)
 *   #define C 5             → macro (purana, avoid) (33 file)
 *   enum { D = 5 };         → enum constant
 *
 *  Example:
 *        const int DAYS  = 7;        // Integer constant
 *        const float PI  = 3.14;     // Float constant
 *        const char GRADE = 'A';     // Character constant
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOKEN 4  →  STRINGS                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ String = characters ka array hota hai
 *  ✔ End mein null character ( '\0' ) hota hai → string ka end mark
 *  ✔ Hamesha double quotes ( " " ) mein likhi jaati hai
 *  ✔ Single character → 'A'  (single quote)
 *    String          → "A"  (double quote + '\0' bhi store hota)
 *
 *  Memory representation of "Hello":
 *
 *   ┌───┬───┬───┬───┬───┬────┐
 *   │ H │ e │ l │ l │ o │ \0 │  ← null character end mein
 *   └───┴───┴───┴───┴───┴────┘
 *
 *  2 Ways to declare string:
 *
 *   char name[] = "Dev";         // C-style string (array)
 *   string name = "Dev";         // C++ style (string class)
 *
 *  ⚠ C++ style string use karne ke liye
 *    #include <string> zaroori hai
 *
 *  Special string literals:
 *        "Line1\nLine2"          → escape sequences ke saath
 *        R"(C:\new\folder)"      → RAW string: \ ka matlab nahi
 *        "Hello " "World"        → paas-paas likho → jud jaate
 *        u8"text"  L"text"       → UTF-8 / wide string
 *        "hi"s                   → std::string literal (C++14,
 *                                  using namespace std::literals)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOKEN 5  →  OPERATORS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Values par operation karne wale symbols
 *        Arithmetic  + - * / %       Relational  == != < > <= >=
 *        Logical     && || !         Bitwise     & | ^ ~ << >>
 *        Assignment  = += -= ...     Others      ?: sizeof :: ->
 *  ✔ Poori detail → 11_Operators.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   TOKEN 6  →  PUNCTUATORS  (Special Symbols)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SYMBOL   NAAM            KAAM
 *   ───────  ──────────────  ──────────────────────────────────
 *   ;        semicolon       statement khatam
 *   ,        comma           items alag karna
 *   { }      braces          block / body
 *   ( )      parentheses     function call, grouping
 *   [ ]      brackets        array index
 *   #        hash            preprocessor directive
 *   ::       scope           namespace / class member
 *   ...      ellipsis        variadic (38 file)
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Keywords → Use as variable (Error)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // int int = 5;    // ❌ Error → 'int' ek keyword hai
    int myInt = 5;     // ✔ Sahi tarika

    cout << "Value: " << myInt << endl;
    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Constants → const keyword
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    const int DAYS_IN_WEEK = 7;      // Integer constant
    const float PI         = 3.14;   // Float constant
    const char GRADE       = 'A';    // Character constant

    cout << "Days in a week : " << DAYS_IN_WEEK << endl;
    cout << "Value of PI    : " << PI            << endl;
    cout << "Grade          : " << GRADE         << endl;

    // DAYS_IN_WEEK = 10;  // ❌ Error → const change nahi hoti

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Strings → C style vs C++ style
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

int main() {

    char oldStyle[]  = "Hello";       // C-style   → char array
    string newStyle  = "Hello C++";   // C++ style → string class

    cout << "C-Style   String : " << oldStyle  << endl;
    cout << "C++ Style String : " << newStyle  << endl;

    // String ki length
    cout << "Length : " << newStyle.length() << endl;

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Identifiers → valid naam + case sensitivity
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int age = 20;
    int Age = 30;                 // age se ALAG variable
    int _count = 5;
    int total_marks2 = 450;
    int studentRollNumberInClassTen = 7;     // lamba naam bhi ok

    // int 2nd = 1;      ✘ digit se shuru
    // int my-var = 1;   ✘ - allowed nahi
    // int class = 1;    ✘ keyword

    cout << "age = " << age << ", Age = " << Age << endl;
    cout << "_count = " << _count << ", total_marks2 = " << total_marks2
         << endl;
    cout << "long name = " << studentRollNumberInClassTen << endl;
    return 0;
}

/*
 *  Output:
 *        age = 20, Age = 30
 *        _count = 5, total_marks2 = 450
 *        long name = 7
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Saare types ke literals
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <type_traits>
using namespace std;

int main() {

    cout << "decimal 42      : " << 42        << endl;
    cout << "octal 052       : " << 052       << endl;
    cout << "hex 0x2A        : " << 0x2A      << endl;
    cout << "binary 0b101010 : " << 0b101010  << endl;
    cout << "1'000'000       : " << 1'000'000 << endl;
    cout << "1.5e3           : " << 1.5e3     << endl;
    cout << "char 'A'        : " << 'A'       << endl;
    cout << "bool true       : " << true << " / " << boolalpha << true
         << endl;

    // Suffix se type badalta hai
    cout << "3.14f is float? " << is_same_v<decltype(3.14f), float>
         << endl;
    cout << "3.14  is double? " << is_same_v<decltype(3.14), double>
         << endl;
    cout << "10LL  is long long? " << is_same_v<decltype(10LL), long long>
         << endl;
    cout << "sizeof(10) = " << sizeof(10) << ", sizeof(10LL) = "
         << sizeof(10LL) << endl;

    int* p = nullptr;                    // pointer literal
    cout << "nullptr? " << (p == nullptr) << endl;
    return 0;
}

/*
 *  Output:
 *        decimal 42      : 42
 *        octal 052       : 42
 *        hex 0x2A        : 42
 *        binary 0b101010 : 42
 *        1'000'000       : 1000000
 *        1.5e3           : 1500
 *        char 'A'        : A
 *        bool true       : 1 / true
 *        3.14f is float? true
 *        3.14  is double? true
 *        10LL  is long long? true
 *        sizeof(10) = 4, sizeof(10LL) = 8
 *        nullptr? true
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : String literals → raw, concat, 's' suffix
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;
using namespace std::string_literals;

int main() {

    cout << "Escape  : C:\\new\\folder" << endl;   // \\ likhna padta
    cout << "Raw     : " << R"(C:\new\folder)" << endl;   // as-is

    cout << R"(Raw mein "quotes" aur
newline bhi seedha)" << endl;

    cout << "Concat  : " "Hello " "World" << endl;   // apne aap jude

    auto s = "C++"s;                     // std::string (char* nahi)
    cout << "s.size(): " << s.size() << ", s + \"20\" = " << s + "20"
         << endl;

    cout << "sizeof(\"Hi\") = " << sizeof("Hi") << "  (H, i, \\0)\n";
    return 0;
}

/*
 *  Output:
 *        Escape  : C:\new\folder
 *        Raw     : C:\new\folder
 *        Raw mein "quotes" aur
 *        newline bhi seedha
 *        Concat  : Hello World
 *        s.size(): 3, s + "20" = C++20
 *        sizeof("Hi") = 3  (H, i, \0)
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Tokens ginna + alternative operator keywords
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // int  sum  =  a  +  10  ;   → 7 tokens
    int a = 5;
    int sum = a + 10;
    cout << "sum = " << sum << endl;

    // Same code, whitespace alag → tokens SAME (compiler ko farak nahi)
    int sum2=a+10;
    cout << "sum2 = " << sum2 << endl;

    // Alternative operator keywords
    bool x = true, y = false;
    cout << boolalpha;
    cout << "x and y  : " << (x and y) << endl;   // &&
    cout << "x or y   : " << (x or y)  << endl;   // ||
    cout << "not x    : " << (not x)   << endl;   // !
    return 0;
}

/*
 *  Output:
 *        sum = 15
 *        sum2 = 15
 *        x and y  : false
 *        x or y   : true
 *        not x    : false
 */
