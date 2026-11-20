/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   BEST PRACTICES,  TOOLS,  CMAKE  &  INTERVIEW QUESTIONS                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART A :  MODERN C++ GUIDELINES                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   #   KARO ✔                           MAT KARO ✘
 *   ──  ───────────────────────────────  ────────────────────────────
 *   1   std::vector / std::array         C-array, new int[n]
 *   2   std::string / string_view        char*, strcpy
 *   3   make_unique / make_shared        raw new / delete
 *   4   RAII (lock_guard, fstream ...)   manual lock/unlock, close
 *   5   const har jagah (const-correct)  bina wajah mutable data
 *   6   const T& se bade objects bhejo   bade objects by value copy
 *   7   enum class                       plain enum
 *   8   nullptr                          NULL / 0
 *   9   static_cast<> etc.               C-style (int)x
 *   10  constexpr / inline functions     #define macros
 *   11  using Alias = ...;               typedef
 *   12  range-for, algorithms            index loops jahan zaroori nahi
 *   13  auto (jab type obvious ho)       har jagah auto (readability)
 *   14  {} init → narrowing pakdo        = se chupchaap conversion
 *   15  override / final                 virtual bina override
 *   16  Rule of 0                        bina wajah destructor likhna
 *   17  std::optional / variant          magic values (-1, nullptr)
 *   18  Chhote functions, ek kaam        200 line ka function
 *   19  Meaningful naam                  a, b, temp2, data1
 *   20  Warnings = errors samjho         warnings ignore karna
 *
 *  ✔ Official guide → C++ Core Guidelines (isocpp.github.io)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART B :  NAMING CONVENTIONS  (ek chuno, consistent raho)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CHEEZ              COMMON STYLE           EXAMPLE
 *   ─────────────────  ─────────────────────  ──────────────────
 *   Class / struct     PascalCase             BankAccount
 *   Function           camelCase / snake      getBalance()
 *   Variable           camelCase / snake      totalMarks
 *   Constant           kPascal / UPPER        kMaxSize, MAX_SIZE
 *   Member variable    m_ / trailing _        m_balance, balance_
 *   Namespace          lowercase              mylib::net
 *   Macro              UPPER_CASE             DEBUG_MODE
 *   File               snake / Pascal         bank_account.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART C :  TOOLS  (professional developer ke liye)                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CATEGORY        TOOLS
 *   ──────────────  ──────────────────────────────────────────────
 *   Compiler        g++ (GCC), clang++, MSVC (cl.exe)
 *   Build system    CMake ✔, Make, Ninja, Meson
 *   Package mgr     vcpkg, Conan
 *   Debugger        gdb, lldb, VS Code debugger, Visual Studio
 *   Sanitizers      ASan, UBSan, TSan  (52 file)
 *   Static analysis clang-tidy, cppcheck, SonarLint
 *   Formatter       clang-format (.clang-format file)
 *   Testing         GoogleTest, Catch2, doctest
 *   Benchmark       Google Benchmark, quick-bench.com
 *   Profiling       perf, Valgrind (callgrind), VTune
 *   Online          godbolt.org (assembly dekho), cppinsights.io
 *   Version ctrl    git + GitHub
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART D :  CMAKE  BASICS                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Project structure:
 *        my_app/
 *        ├── CMakeLists.txt
 *        ├── include/
 *        │   └── math_utils.h
 *        ├── src/
 *        │   ├── main.cpp
 *        │   └── math_utils.cpp
 *        └── tests/
 *            └── test_math.cpp
 *
 *  CMakeLists.txt:
 *        cmake_minimum_required(VERSION 3.20)
 *        project(MyApp VERSION 1.0 LANGUAGES CXX)
 *
 *        set(CMAKE_CXX_STANDARD 20)
 *        set(CMAKE_CXX_STANDARD_REQUIRED ON)
 *
 *        add_library(mathlib src/math_utils.cpp)
 *        target_include_directories(mathlib PUBLIC include)
 *
 *        add_executable(app src/main.cpp)
 *        target_link_libraries(app PRIVATE mathlib)
 *
 *        if (MSVC)
 *            target_compile_options(app PRIVATE /W4)
 *        else()
 *            target_compile_options(app PRIVATE -Wall -Wextra)
 *        endif()
 *
 *  Build commands:
 *        cmake -S . -B build                   # configure
 *        cmake --build build                   # compile
 *        ./build/app                           # run
 *        cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART E :  DEBUGGING  (gdb quick reference)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        g++ -g -O0 file.cpp -o app     # debug info ke saath
 *        gdb ./app
 *
 *   COMMAND         KAAM
 *   ──────────────  ────────────────────────────────────────────
 *   break main      main par ruko (b file.cpp:25 → line par)
 *   run             program chalao
 *   next (n)        agli line (function ke andar mat jao)
 *   step (s)        function ke andar jao
 *   print x (p)     variable dekho
 *   bt              call stack (crash kahan hua)
 *   continue (c)    agle breakpoint tak
 *   watch x         x badle toh ruko
 *   quit            bahar
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART F :  INTERVIEW QUESTIONS  (Core C++)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Q1.  C aur C++ mein main farak?
 *  A1.  C++ multi-paradigm hai: OOP, generic (templates), RAII,
 *       exceptions, namespaces, references, STL. C procedural hai.
 *
 *  Q2.  Pointer vs reference?
 *  A2.  Reference alias hai: null nahi, rebind nahi, init zaroori.
 *       Pointer address rakhta hai: null ho sakta, badal sakta,
 *       arithmetic ho sakti. (27 file)
 *
 *  Q3.  Stack vs heap?
 *  A3.  Stack: automatic, fast, chhota, scope tak. Heap: new se,
 *       bada, delete tak zinda, slow. (28 file)
 *
 *  Q4.  new/delete vs malloc/free?
 *  A4.  new constructor chalata hai, type-safe, fail par throw.
 *       malloc sirf bytes deta hai, void*, fail par NULL.
 *
 *  Q5.  Virtual function / vtable kaise kaam karta hai?
 *  A5.  Har polymorphic class ki ek vtable (function pointers).
 *       Har object mein hidden vptr us table ko point karta hai.
 *       Call runtime par vptr se resolve hoti hai. (OOP folder)
 *
 *  Q6.  Virtual destructor kab zaroori?
 *  A6.  Jab base pointer se derived object delete karoge. Warna
 *       derived ka destructor nahi chalega → leak / UB.
 *
 *  Q7.  Rule of 3 / 5 / 0?
 *  A7.  Destructor, copy ctor, copy assign (3) + move ctor, move
 *       assign (5). Resource khud manage karo toh sab likho; warna
 *       RAII members use karo aur kuch mat likho (0). (41 file)
 *
 *  Q8.  std::move kya karta hai?
 *  A8.  Kuch move nahi karta — sirf rvalue reference mein cast
 *       karta hai, taaki move constructor/assignment chune jaayein.
 *
 *  Q9.  unique_ptr vs shared_ptr vs weak_ptr?
 *  A9.  unique: akela owner, move-only, zero overhead. shared: ref
 *       count, kai owners. weak: non-owning, cycle todne ke liye.
 *
 *  Q10. RAII kya hai?
 *  A10. Resource ko object ki lifetime se baandhna: constructor mein
 *       lo, destructor mein chhodo. Exception-safe cleanup.
 *
 *  Q11. const ke kitne use?
 *  A11. const variable, const pointer / pointer to const, const
 *       reference parameter, const member function (this const),
 *       const return, constexpr (compile time).
 *
 *  Q12. static ke alag-alag matlab?
 *  A12. static local (value yaad), static global/function (internal
 *       linkage), static member variable (class ka shared),
 *       static member function (bina object). (15.0, OOP folder)
 *
 *  Q13. inline function vs macro?
 *  A13. inline type-safe hai, arguments ek baar evaluate, debug
 *       ho sakta. Macro text replace, side-effect bugs. (11.1)
 *
 *  Q14. Function overloading vs overriding?
 *  A14. Overloading: same naam, alag parameters, compile time.
 *       Overriding: derived class virtual function redefine kare,
 *       runtime. (11.2)
 *
 *  Q15. Shallow copy vs deep copy?
 *  A15. Shallow: pointer copy (dono same memory → double delete).
 *       Deep: naya memory, data copy. Raw pointer member ho toh
 *       deep copy constructor likho. (OOP folder)
 *
 *  Q16. Templates compile kaise hote hain? Header mein kyun?
 *  A16. Har use kiye type ke liye compiler code instantiate karta
 *       hai; isliye poori definition har translation unit ko dikhni
 *       chahiye → header. (19.0)
 *
 *  Q17. vector ka push_back amortized O(1) kaise?
 *  A17. Capacity khatam par ~2x badi memory, purane elements
 *       move/copy. Kabhi-kabhi O(n), average O(1). reserve() se
 *       reallocation bachao.
 *
 *  Q18. map vs unordered_map?
 *  A18. map: red-black tree, sorted, O(log n). unordered_map: hash
 *       table, unsorted, average O(1), worst O(n). (STL folder)
 *
 *  Q19. Exception safety guarantees?
 *  A19. No-throw, strong (rollback), basic (no leak, valid state),
 *       none. (17.0)
 *
 *  Q20. Race condition / deadlock kya hai, kaise bachein?
 *  A20. Race: threads shared data ko bina sync badlein → mutex /
 *       atomic. Deadlock: threads ek dusre ke lock ka intzaar →
 *       same order, scoped_lock. (23.0)
 *
 *  Q21. Undefined behaviour ke examples?
 *  A21. Out-of-bounds, null deref, signed overflow, use-after-free,
 *       uninitialized read, data race. (26.0)
 *
 *  Q22. struct vs class?
 *  A22. Sirf default access ka farak: struct public, class private
 *       (members aur inheritance dono mein).
 *
 *  Q23. explicit keyword?
 *  A23. Single-argument constructor se implicit conversion rokta
 *       hai:  explicit Meter(double);  → Meter m = 5.0; ✘
 *
 *  Q24. Lambda capture [=] vs [&]?
 *  A24. [=] copy, [&] reference (dangling ka khatra agar lambda
 *       baad mein chale). Explicit capture best: [x, &y]. (11.3)
 *
 *  Q25. constexpr vs const vs consteval?
 *  A25. const: read-only (runtime value ok). constexpr: compile time
 *       possible. consteval: compile time zaroori. (22.2)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 53.1 : Purana style vs Modern style (same kaam)                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <numeric>
using namespace std;

struct Student {
    string name;
    int    marks;
};

int main() {

    // ✘ Purana C-style:
    //   Student* arr = new Student[3];  ...  int total = 0;
    //   for (int i = 0; i < 3; i++) total += arr[i].marks;
    //   delete[] arr;

    // ✔ Modern C++:
    const vector<Student> students = {
        {"Khushi", 82}, {"Dev", 67}, {"Shivani", 94}
    };

    const int total = accumulate(students.begin(), students.end(), 0,
        [](int sum, const Student& s) { return sum + s.marks; });

    const auto topper = max_element(students.begin(), students.end(),
        [](const Student& a, const Student& b) { return a.marks < b.marks; });

    cout << "Average : " << static_cast<double>(total) / students.size()
         << endl;
    cout << "Topper  : " << topper->name << " (" << topper->marks << ")\n";

    auto report = make_unique<string>("Report ready");   // no delete
    cout << *report << endl;
    return 0;
}

/*
 *  Output:
 *        Average : 81
 *        Topper  : Shivani (94)
 *        Report ready
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 53.2 : const-correctness                                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Library {
    vector<string> books;
public:
    void add(const string& title) { books.push_back(title); }   // ref

    size_t count() const { return books.size(); }               // const fn

    const string& at(size_t i) const { return books.at(i); }   // const ref

    bool has(const string& t) const {
        for (const auto& b : books) if (b == t) return true;
        return false;
    }
};

void printInfo(const Library& lib) {        // read-only access
    cout << "books = " << lib.count() << ", first = " << lib.at(0)
         << endl;
    // lib.add("x");                        ✘ const object
}

int main() {
    Library lib;
    lib.add("Clean Code");
    lib.add("Effective Modern C++");
    printInfo(lib);
    cout << boolalpha << "has 'Clean Code'? " << lib.has("Clean Code")
         << endl;
    return 0;
}

/*
 *  Output:
 *        books = 2, first = Clean Code
 *        has 'Clean Code'? true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 53.3 : Mini project → saare concepts ek saath                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <algorithm>
#include <stdexcept>
#include <format>
using namespace std;

// ── Abstraction + polymorphism (OOP) ──
class Account {
protected:
    string owner;
    double balance;
public:
    Account(string o, double b) : owner(std::move(o)), balance(b) {}
    virtual ~Account() = default;
    virtual double interestRate() const = 0;
    virtual string type() const = 0;

    void deposit(double amt) {
        if (amt <= 0) throw invalid_argument("amount > 0 hona chahiye");
        balance += amt;
    }
    void applyInterest() { balance += balance * interestRate(); }
    const string& name() const { return owner; }
    double get() const { return balance; }
};

class Savings final : public Account {
public:
    using Account::Account;                       // ctor inherit
    double interestRate() const override { return 0.04; }
    string type() const override { return "Savings"; }
};

class Current final : public Account {
public:
    using Account::Account;
    double interestRate() const override { return 0.0; }
    string type() const override { return "Current"; }
};

// ── RAII + smart pointers + STL ──
class Bank {
    vector<unique_ptr<Account>> accounts;
public:
    template <typename T, typename... Args>       // variadic factory
    Account& open(Args&&... args) {
        accounts.push_back(make_unique<T>(std::forward<Args>(args)...));
        return *accounts.back();
    }

    optional<reference_wrapper<Account>> find(const string& n) {
        auto it = ranges::find_if(accounts,
                      [&](const auto& a) { return a->name() == n; });
        if (it == accounts.end()) return nullopt;
        return **it;
    }

    void monthEnd() {
        for (auto& a : accounts) a->applyInterest();
    }

    void report() const {
        for (const auto& a : accounts)
            cout << format("{:<8} {:<8} {:>10.2f}\n",
                           a->type(), a->name(), a->get());
    }
};

int main() {
    Bank bank;
    bank.open<Savings>("Khushi", 10000);
    bank.open<Current>("Dev", 5000);

    try {
        if (auto acc = bank.find("Khushi")) acc->get().deposit(2000);
        if (auto acc = bank.find("Dev")) acc->get().deposit(-50);
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }

    if (!bank.find("Muskan")) cout << "Muskan ka account nahi mila\n";

    bank.monthEnd();
    bank.report();
    return 0;
}

/*
 *  Output:
 *        Error: amount > 0 hona chahiye
 *        Muskan ka account nahi mila
 *        Savings  Khushi     12480.00
 *        Current  Dev         5000.00
 *
 *  ✔ Is chhote program mein: class, inheritance, virtual,
 *    override/final, RAII, unique_ptr, variadic template,
 *    perfect forwarding, optional, ranges, lambda, exception,
 *    std::format — sab ek saath. Ise samajh liya toh C++ ki
 *    neev pakki hai! 🎯
 */
