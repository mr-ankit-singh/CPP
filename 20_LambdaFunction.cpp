/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                          LAMBDA FUNCTIONS IN C++                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Lambda Function kya hoti hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek anonymous function → koi naam nahi hota
 *  ✔ C++11 se introduce hua
 *  ✔ Jahan chahiye wahan define karo → variable mein store karo
 *  ✔ Chhote chhote kaam ke liye → alag function likhna nahi padta
 *  ✔ Function ke andar function likh sakte hain
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │              LAMBDA KA SYNTAX                                            │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   [capture] (parameters) -> return_type { body }
 *       ↑           ↑             ↑           ↑
 *   Bahar ke    Input values   Kya return   Kaam karne
 *   variables   (optional)     karega        wala code
 *   pakarna                   (optional)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │              CAPTURE LIST  [ ]  KE TYPES                                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌────────────┬─────────────────────────────────────────────────────────────┐
 *  │  Capture   │  Matlab                                                     │
 *  ├────────────┼─────────────────────────────────────────────────────────────┤
 *  │  [ ]       │  Kuch bhi capture nahi                                      │
 *  │  [=]       │  Saari local variables COPY se capture                      │
 *  │  [&]       │  Saari local variables REFERENCE se capture                 │
 *  │  [x]       │  Sirf x → copy se capture                                   │
 *  │  [&x]      │  Sirf x → reference se capture                              │
 *  │  [=, &x]   │  Sab copy, sirf x reference se                              │
 *  │  [&, x]    │  Sab reference, sirf x copy se                              │
 *  │  [this]    │  Class ka this pointer capture karo                         │
 *  └────────────┴─────────────────────────────────────────────────────────────┘
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         COPY  vs  REFERENCE  CAPTURE                                     │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌─────────────────────────┬────────────────────────────────────────────────┐
 *  │  Copy  [=]  ya  [x]     │  Reference  [&]  ya  [&x]                      │
 *  ├─────────────────────────┼────────────────────────────────────────────────┤
 *  │ Copy milti hai          │ Original milta hai                             │
 *  │ Original safe rehta     │ Original change ho sakta                       │
 *  │ Lambda ke baad change   │ Lambda ke baad bhi change                      │
 *  │ reflect nahi hoga       │ reflect hoga                                   │
 *  │ Default for [=]         │ Default for [&]                                │
 *  └─────────────────────────┴────────────────────────────────────────────────┘
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         LAMBDA KE USES                                                   │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  1) Simple calculations
 *  2) Sorting ke saath
 *  3) Filter/Find ke saath
 *  4) Callback function ki tarah
 *  5) Variable mein store karna
 *  6) Class ke saath [this] capture
 *  7) Immediately Invoked (IIFE)
 *  8) for_each ke saath
 *  9) Recursive lambda
 * 10) mutable lambda
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LAMBDA ANDAR SE KYA HAI?  (closure)                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Compiler har lambda ke liye ek CHHUPI class banata hai
 *    jisme operator() hota hai (functor):
 *
 *        int bonus = 10;
 *        auto add = [bonus](int x) { return x + bonus; };
 *
 *        // compiler ise kuch aisa bana deta hai:
 *        class __Lambda {
 *            int bonus;                       // captured copy
 *        public:
 *            int operator()(int x) const { return x + bonus; }
 *        };
 *
 *  ✔ Isliye har lambda ka TYPE unique hota hai → auto ya
 *    std::function mein hi store kar sakte ho
 *  ✔ operator() default const hota hai → mutable likhne par hi
 *    captured copy badal sakte ho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   MODERN LAMBDA FEATURES                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE                  VERSION  SYNTAX
 *   ───────────────────────  ───────  ──────────────────────────────
 *   Basic lambda             C++11    [](int x) { ... }
 *   Generic lambda           C++14    [](auto x) { ... }
 *   Init capture             C++14    [n = 5], [p = std::move(ptr)]
 *   constexpr lambda         C++17    compile time par bhi chale
 *   [*this] capture          C++17    object ki COPY capture
 *   Template lambda          C++20    []<typename T>(T x) { ... }
 *   Lambda in unevaluated    C++20    decltype([]{})
 *   Default constructible    C++20    stateless lambda
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LAMBDA STORE KARNE KE TARIKE                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA                     CAPTURE?  SPEED   KAB
 *   ─────────────────────────  ────────  ──────  ───────────────────
 *   auto f = [](){}            haan      fast    local use ✔
 *   int (*fp)(int) = [](..){}  NAHI      fast    C API callback
 *   std::function<int(int)>    haan      thoda   class member,
 *                                        slow    vector of callbacks
 *   template <class F> f(F fn) haan      fast    generic function
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   ⚠ DANGLING CAPTURE                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::function<int()> make() {
 *            int local = 42;
 *            return [&local]() { return local; };   // ✘ DANGLING
 *        }
 *  ✔ Lambda function ke BAHAR jaayega (return, thread, callback)
 *    → hamesha by VALUE capture karo  [local]  ya  [=]
 *  ⚠ [=] class ke andar → this pointer capture hota hai (copy
 *    nahi) → object mar gaya toh dangling. [*this] use karo.
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Basic Lambda
//              Simple Syntax Samjho
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // Basic lambda → variable mein store
    auto greet = []() {
        cout << "Hello from Lambda!" << endl;
    };
    greet();    // call karo jaise normal function

    // Lambda with parameters
    auto add = [](int a, int b) {
        return a + b;
    };
    cout << "add(3, 4)     = " << add(3, 4)     << endl;  // 7

    // Lambda with return type specified
    auto divide = [](double a, double b) -> double {
        return a / b;
    };
    cout << "divide(10, 3) = " << divide(10, 3) << endl;  // 3.333

    // Lambda with multiple statements
    auto showInfo = [](string name, int age) {
        cout << "Name : " << name << endl;
        cout << "Age  : " << age  << endl;
    };
    showInfo("Dev", 20);

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Capture List
//              [ ] vs [=] vs [&]
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int  x     = 10;
    int  y     = 20;
    string msg = "Hello";

    // [ ] → kuch capture nahi → x, y use nahi kar sakte
    auto noCapture = []() {
        cout << "No capture lambda" << endl;
        // cout << x;  // ❌ Error → x accessible nahi
    };
    noCapture();


    // [=] → sab copy se capture
    auto copyAll = [=]() {
        cout << "\n── [=] Copy Capture ──"    << endl;
        cout << "x   = " << x               << endl;  // 10
        cout << "y   = " << y               << endl;  // 20
        cout << "msg = " << msg             << endl;
        // x = 50;   // ❌ Copy hai → modify nahi kar sakte
    };
    copyAll();


    // [&] → sab reference se capture → original change hoga
    auto refAll = [&]() {
        cout << "\n── [&] Reference Capture ──" << endl;
        x = 100;     // ✔ Original x change ho gaya
        y = 200;     // ✔ Original y change ho gaya
        cout << "x (changed) = " << x           << endl;
        cout << "y (changed) = " << y           << endl;
    };
    refAll();
    cout << "x after lambda  = " << x           << endl;  // 100
    cout << "y after lambda  = " << y           << endl;  // 200


    // [x] → sirf x copy se
    int a = 5, b = 15;
    auto captureOne = [a]() {
        cout << "\n── [a] Single Capture ──"    << endl;
        cout << "a = " << a                    << endl;  // 5
        // cout << b;  // ❌ b capture nahi hua
    };
    captureOne();


    // [&x, y] → x reference, y copy
    int p = 30, q = 40;
    auto mixCapture = [&p, q]() {
        cout << "\n── [&p, q] Mixed ──"         << endl;
        p = 999;    // ✔ reference → change hoga
        // q = 888; // ❌ copy → change nahi kar sakte
        cout << "p = " << p << endl;
        cout << "q = " << q << endl;
    };
    mixCapture();
    cout << "p after lambda  = " << p           << endl;  // 999

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : mutable Lambda
//              Copy ko bhi modify karna
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int count = 0;

    // [=] se copy milti hai → modify nahi kar sakte
    // mutable lagao → copy ko modify kar sakte hain
    // lekin original change nahi hoga

    auto increment = [count]() mutable {
        count++;    // ✔ mutable hai → copy modify ho sakti
        cout << "Inside lambda count = " << count << endl;
    };

    increment();   // Inside: 1
    increment();   // Inside: 2
    increment();   // Inside: 3

    // Original change nahi hua!
    cout << "Original count    = " << count       << endl;  // 0

    // [&] ke saath mutable ki zaroorat nahi → directly change
    auto incrementRef = [&count]() {
        count++;
        cout << "Ref lambda count  = " << count   << endl;
    };

    incrementRef();   // 1
    incrementRef();   // 2
    cout << "Original count    = " << count       << endl;  // 2

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : IIFE
//              Immediately Invoked Lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // IIFE → define karo aur turant call karo → () lagao end mein
    []() {
        cout << "IIFE → turant call hua!" << endl;
    }();   // ← ye () hai call ka

    // IIFE with parameters
    [](int a, int b) {
        cout << "Sum = " << a + b        << endl;
    }(10, 20);   // ← 10, 20 arguments pass kiye

    // IIFE with return value
    int result = [](int x) {
        return x * x;
    }(7);   // ← 7 pass kiya
    cout << "Square of 7 = " << result  << endl;  // 49

    // Real use → ek baar kaam karo, naam ki zaroorat nahi
    int val = [&]() {
        int temp = 100;
        temp     = temp * 2 + 50;
        return temp;
    }();
    cout << "Computed val = " << val    << endl;  // 250

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Sorting ke saath Lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

int main() {

    vector<int> nums = {5, 2, 8, 1, 9, 3, 7, 4, 6};

    // Ascending sort
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return a < b;
    });
    cout << "── Ascending ──"                          << endl;
    for (auto n : nums) cout << n << " ";
    cout << endl;

    // Descending sort
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return a > b;
    });
    cout << "── Descending ──"                         << endl;
    for (auto n : nums) cout << n << " ";
    cout << endl;

    // String sort → length ke hisab se
    vector<string> words = {"Banana","Apple","Kiwi","Mango","Fig"};

    sort(words.begin(), words.end(), [](string a, string b) {
        return a.length() < b.length();   // chhota pehle
    });
    cout << "\n── String by Length ──"                 << endl;
    for (auto& w : words) cout << w << " ";
    cout << endl;

    // Struct sort → marks ke hisab se
    struct Student {
        string name;
        int    marks;
    };

    vector<Student> students = {
        {"Dev", 85}, {"Nandini", 92},
        {"Shivani",  78}, {"Muskan",  96}
    };

    // Marks descending (highest pehle)
    sort(students.begin(), students.end(),
        [](Student a, Student b) {
            return a.marks > b.marks;
        }
    );

    cout << "\n── Students by Marks ──"                << endl;
    for (auto& s : students) {
        cout << s.name << " : " << s.marks             << endl;
    }

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Filter & Find ke saath Lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // find_if → pehla element jo condition match kare
    auto it = find_if(nums.begin(), nums.end(), [](int x) {
        return x > 5;   // pehla number jo 5 se bada ho
    });
    cout << "First > 5       : " << *it              << endl;  // 6

    // count_if → kitne elements condition match karte hain
    int evenCount = count_if(nums.begin(), nums.end(), [](int x) {
        return x % 2 == 0;   // even numbers
    });
    cout << "Even count      : " << evenCount        << endl;  // 5

    // all_of → kya sab elements condition match karte hain
    bool allPositive = all_of(nums.begin(), nums.end(), [](int x) {
        return x > 0;
    });
    cout << "All positive    : " << allPositive      << endl;  // 1

    // any_of → kya koi ek element condition match karta hai
    bool anyBig = any_of(nums.begin(), nums.end(), [](int x) {
        return x > 8;
    });
    cout << "Any > 8         : " << anyBig           << endl;  // 1

    // none_of → koi bhi condition match na kare
    bool noneNeg = none_of(nums.begin(), nums.end(), [](int x) {
        return x < 0;
    });
    cout << "None negative   : " << noneNeg          << endl;  // 1

    // remove_if → condition wale elements remove karo
    vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    data.erase(
        remove_if(data.begin(), data.end(), [](int x) {
            return x % 2 == 0;   // even remove karo
        }),
        data.end()
    );
    cout << "\n── After removing evens ──"            << endl;
    for (auto n : data) cout << n << " ";             // 1 3 5 7 9
    cout << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : for_each ke saath Lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 4, 5};

    // for_each → har element pe kaam karo
    cout << "── Print each ──"                        << endl;
    for_each(nums.begin(), nums.end(), [](int x) {
        cout << x << " ";
    });
    cout << endl;

    // for_each → har element modify karo
    for_each(nums.begin(), nums.end(), [](int& x) {
        x = x * x;    // square karo
    });
    cout << "── After square ──"                      << endl;
    for_each(nums.begin(), nums.end(), [](int x) {
        cout << x << " ";                             // 1 4 9 16 25
    });
    cout << endl;

    // for_each → sum nikalo [&] se
    int sum = 0;
    for_each(nums.begin(), nums.end(), [&sum](int x) {
        sum += x;
    });
    cout << "Sum             : " << sum               << endl;

    // for_each → string vector
    vector<string> names = {"rahul", "priya", "amit"};
    cout << "\n── Names uppercase ──"                 << endl;
    for_each(names.begin(), names.end(), [](string& s) {
        s[0] = toupper(s[0]);   // pehla letter capital
        cout << s << " ";
    });
    cout << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Lambda as Callback
//              Function mein pass karna
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <functional>
using namespace std;

// function<> → lambda ya function pointer accept karta hai
void applyOperation(int a, int b, function<int(int,int)> operation) {
    cout << "Result : " << operation(a, b) << endl;
}

void doForEach(int arr[], int size, function<void(int)> action) {
    for (int i = 0; i < size; i++) {
        action(arr[i]);
    }
}

void filterPrint(int arr[], int size, function<bool(int)> condition) {
    for (int i = 0; i < size; i++) {
        if (condition(arr[i])) {
            cout << arr[i] << " ";
        }
    }
    cout << endl;
}

int main() {

    cout << "── Lambda as Callback ──"                << endl;

    // Lambda pass karo as argument
    applyOperation(10, 5, [](int a, int b) { return a + b; });
    applyOperation(10, 5, [](int a, int b) { return a - b; });
    applyOperation(10, 5, [](int a, int b) { return a * b; });
    applyOperation(10, 5, [](int a, int b) { return a / b; });

    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size  = 10;

    cout << "\n── forEach with Lambda ──"             << endl;
    doForEach(arr, size, [](int x) {
        cout << x * x << " ";   // square print karo
    });
    cout << endl;

    cout << "\n── Filter Even ──"                     << endl;
    filterPrint(arr, size, [](int x) {
        return x % 2 == 0;      // sirf even
    });

    cout << "── Filter > 5 ──"                        << endl;
    filterPrint(arr, size, [](int x) {
        return x > 5;           // 5 se bade
    });

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : Recursive Lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <functional>
using namespace std;

int main() {

    // Recursive lambda → function<> use karna padta hai
    // auto se recursive call nahi kar sakte directly

    // Factorial
    function<int(int)> factorial = [&factorial](int n) -> int {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    };

    cout << "── Recursive Lambda ──"                  << endl;
    cout << "factorial(5)  = " << factorial(5)        << endl;  // 120
    cout << "factorial(10) = " << factorial(10)       << endl;  // 3628800

    // Fibonacci
    function<int(int)> fib = [&fib](int n) -> int {
        if (n <= 0) return 0;
        if (n == 1) return 1;
        return fib(n-1) + fib(n-2);
    };

    cout << "\n── Fibonacci ──"                       << endl;
    cout << "First 8 : ";
    for (int i = 0; i < 8; i++)
        cout << fib(i) << " ";                        // 0 1 1 2 3 5 8 13
    cout << endl;

    // Sum of digits
    function<int(int)> sumDigits = [&sumDigits](int n) -> int {
        if (n == 0) return 0;
        return (n % 10) + sumDigits(n / 10);
    };

    cout << "\n── Sum of Digits ──"                   << endl;
    cout << "sumDigits(1234) = " << sumDigits(1234)   << endl;  // 10

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 10 : Lambda with Class  [this]
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Student {

    private:
        string       name;
        vector<int>  marks;

    public:

        Student(string n, vector<int> m) {
            name  = n;
            marks = m;
        }

        // Lambda inside member function → [this] capture
        float getAverage() {
            int sum = 0;
            for_each(marks.begin(), marks.end(), [&sum](int m) {
                sum += m;
            });
            return (float)sum / marks.size();
        }

        int getHighest() {
            return *max_element(marks.begin(), marks.end(),
                [](int a, int b) { return a < b; }
            );
        }

        int getLowest() {
            return *min_element(marks.begin(), marks.end(),
                [](int a, int b) { return a < b; }
            );
        }

        // Lambda [this] → class members access karo
        void showReport() {
            auto printLine = [this]() {
                cout << "── " << name << " ka Report ──" << endl;
            };

            printLine();
            cout << "Marks   : ";
            for_each(marks.begin(), marks.end(), [](int m) {
                cout << m << " ";
            });
            cout << endl;
            cout << "Average : " << getAverage()         << endl;
            cout << "Highest : " << getHighest()         << endl;
            cout << "Lowest  : " << getLowest()          << endl;
        }
};

int main() {

    Student s1("Dev", {85, 92, 78, 96, 88});
    Student s2("Nandini", {70, 65, 80, 75, 90});

    s1.showReport();
    cout << endl;
    s2.showReport();

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 11 : Generic, init capture, template lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

int main() {

    // Generic lambda (C++14) → kisi bhi type par
    auto twice = [](auto x) { return x + x; };
    cout << twice(5) << " " << twice(2.5) << " " << twice(string("ab"))
         << endl;

    // Init capture (C++14) → naya variable capture mein hi banao
    int base = 10;
    auto addBase = [b = base * 2](int x) { return x + b; };
    cout << "addBase(1) = " << addBase(1) << endl;

    // Move-only cheez capture (unique_ptr)
    auto ptr = make_unique<int>(99);
    auto owner = [p = std::move(ptr)]() { return *p; };
    cout << "owner() = " << owner() << ", ptr null? "
         << (ptr == nullptr ? "haan" : "nahi") << endl;

    // Template lambda (C++20) → type ka naam chahiye ho tab
    auto sizeOf = []<typename T>(const vector<T>& v) {
        return v.size() * sizeof(T);
    };
    cout << "bytes = " << sizeOf(vector<double>{1, 2, 3}) << endl;
    return 0;
}

/*
 *  Output:
 *        10 5 abab
 *        addBase(1) = 21
 *        owner() = 99, ptr null? haan
 *        bytes = 24
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 12 : std::function, function pointer, constexpr lambda
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <functional>
#include <vector>
#include <string>
using namespace std;

int applyTwice(int (*fn)(int), int x) { return fn(fn(x)); }

int main() {

    // Non-capturing lambda → function pointer ban sakta hai
    cout << "applyTwice = " << applyTwice([](int n) { return n * 3; }, 2)
         << endl;

    // Capturing lambdas ko vector mein → std::function
    int offset = 100;
    vector<pair<string, function<int(int)>>> ops = {
        {"square", [](int n) { return n * n; }},
        {"offset", [offset](int n) { return n + offset; }},
        {"negate", [](int n) { return -n; }}
    };
    for (auto& [name, fn] : ops)
        cout << name << "(7) = " << fn(7) << endl;

    // constexpr lambda (C++17) → compile time
    constexpr auto cube = [](int n) { return n * n * n; };
    static_assert(cube(3) == 27);
    int arr[cube(2)];                     // size 8, compile time
    cout << "array size = " << sizeof(arr) / sizeof(arr[0]) << endl;
    return 0;
}

/*
 *  Output:
 *        applyTwice = 18
 *        square(7) = 49
 *        offset(7) = 107
 *        negate(7) = -7
 *        array size = 8
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 13 : Lambda = functor (compiler kya banata hai)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

// Ye class wahi kaam karti hai jo neeche wala lambda
class AddBonus {
    int bonus;
public:
    explicit AddBonus(int b) : bonus(b) {}
    int operator()(int x) const { return x + bonus; }
};

int main() {

    int bonus = 10;

    auto lambda = [bonus](int x) { return x + bonus; };
    AddBonus functor(bonus);

    cout << "lambda(5)  = " << lambda(5)  << endl;
    cout << "functor(5) = " << functor(5) << endl;

    // Har lambda ka type alag hota hai
    auto l1 = [] { return 1; };
    auto l2 = [] { return 1; };
    cout << boolalpha << "same type? "
         << is_same_v<decltype(l1), decltype(l2)> << endl;
    cout << "sizeof(lambda) = " << sizeof(lambda)
         << " (captured int jitna)\n";
    return 0;
}

/*
 *  Output:
 *        lambda(5)  = 15
 *        functor(5) = 15
 *        same type? false
 *        sizeof(lambda) = 4 (captured int jitna)
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 14 : Dangling capture se bachna + [*this]
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <functional>
#include <string>
using namespace std;

function<int()> makeCounter() {
    int count = 0;
    // ✘ [&count] → function khatam hote hi count mar jaata
    return [count]() mutable { return ++count; };   // ✔ by value
}

class Greeter {
    string name = "Ankit";
public:
    function<void()> later() const {
        return [*this]() { cout << "Hello, " << name << endl; };  // copy
    }
};

int main() {

    auto counter = makeCounter();
    cout << counter() << " " << counter() << " " << counter() << endl;

    function<void()> task;
    {
        Greeter g;
        task = g.later();               // g yahan khatam ho jaayega
    }
    task();                             // ✔ copy capture → safe
    return 0;
}

/*
 *  Output:
 *        1 2 3
 *        Hello, Ankit
 */
