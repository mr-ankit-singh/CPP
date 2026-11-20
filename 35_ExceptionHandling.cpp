/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         EXCEPTION HANDLING IN C++                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Exception kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Program chalte waqt (RUNTIME) aane wali galti
 *        → zero se divide, file nahi mili, memory khatam,
 *          galat input, index bahar ...
 *  ✔ Exception handling → program crash hone ki jagah galti
 *    ko pakad kar sambhaalna
 *
 *  3 keywords:
 *  ────────────────────────────────────────────────────────────────────────────
 *   try    → jis code mein galti ho sakti hai
 *   throw  → galti "phenko" (signal do)
 *   catch  → galti "pakdo" aur handle karo
 *
 *  Syntax:
 *        try {
 *            if (b == 0) throw std::runtime_error("zero!");
 *        }
 *        catch (const std::runtime_error& e) {
 *            std::cout << e.what();
 *        }
 *        catch (...) {                 // baaki sab
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FLOW  (stack unwinding)                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        main() → f() → g() → throw!
 *                              │
 *          g() ke locals destroy (destructors chalte hain)
 *          f() ke locals destroy
 *          main() ke catch mein pahuncha
 *
 *  ✔ throw ke baad us function ka baaki code NAHI chalta
 *  ✔ Beech ke saare objects ke DESTRUCTORS chalte hain
 *    → isliye RAII kaam karta hai
 *  ⚠ Koi catch nahi mila → std::terminate() → program crash
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  STANDARD EXCEPTION HIERARCHY  (<stdexcept>)                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   std::exception                    ← sabka base, what()
 *   ├── std::logic_error              ← programmer ki galti
 *   │   ├── invalid_argument
 *   │   ├── domain_error
 *   │   ├── length_error
 *   │   └── out_of_range              ← vector.at(), string.at()
 *   ├── std::runtime_error            ← runtime situation
 *   │   ├── range_error
 *   │   ├── overflow_error
 *   │   └── underflow_error
 *   ├── std::bad_alloc                ← new fail
 *   ├── std::bad_cast                 ← dynamic_cast ref fail
 *   ├── std::bad_typeid
 *   ├── std::bad_optional_access      ← optional.value() khaali
 *   ├── std::bad_variant_access
 *   └── std::filesystem::filesystem_error
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  RULES / BEST PRACTICES                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ VALUE se throw, CONST REFERENCE se catch
 *        throw MyError("x");     catch (const MyError& e)
 *  ✔ Catch blocks: SPECIFIC pehle, GENERAL baad mein
 *        (derived pehle, base baad mein, ... sabse aakhri)
 *  ✔ Re-throw:  catch (...) { cleanup; throw; }
 *  ✔ noexcept → "ye function throw nahi karega"
 *        (move constructor, destructor, swap ke liye zaroori)
 *  ⚠ Destructor se kabhi throw mat karo (default noexcept)
 *  ⚠ Normal control flow ke liye exceptions mat use karo
 *        (slow hain jab throw hote hain)
 *  ✔ Constructor fail → throw hi ek tarika hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  EXCEPTION SAFETY GUARANTEES                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   LEVEL       MATLAB
 *   ──────────  ──────────────────────────────────────────────
 *   No-throw    kabhi throw nahi (noexcept)
 *   Strong      fail hua toh state PEHLE jaisi (commit/rollback)
 *   Basic       fail par bhi koi leak nahi, object valid
 *   None        kuch guarantee nahi ✘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  error handling ke tarike                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA            KAB USE KAREIN
 *   ────────────────  ──────────────────────────────────────────
 *   exception         rare, serious galti; constructor fail
 *   error code / bool expected galti (file nahi mili)
 *   std::optional     "value ho bhi sakti, nahi bhi" (22.0)
 *   std::expected     value YA error (C++23)
 *   assert            programmer bug, sirf debug mein
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.1 : try / throw / catch basics                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
using namespace std;

double divide(double a, double b) {
    if (b == 0)
        throw runtime_error("Zero se divide nahi kar sakte");
    return a / b;
}

int main() {

    try {
        cout << "10 / 2 = " << divide(10, 2) << endl;
        cout << "10 / 0 = " << divide(10, 0) << endl;   // throw
        cout << "ye line nahi chalegi\n";
    }
    catch (const runtime_error& e) {
        cout << "Error pakda: " << e.what() << endl;
    }

    cout << "Program crash nahi hua ✔\n";
    return 0;
}

/*
 *  Output:
 *        10 / 2 = 5
 *        10 / 0 = Error pakda: Zero se divide nahi kar sakte
 *        Program crash nahi hua ✔
 *
 *  ✔ "10 / 0 = " pehle print ho chuka tha, phir throw hua
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.2 : Multiple catch + catch(...)                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
using namespace std;

void test(int choice) {
    vector<int> v = {1, 2, 3};
    switch (choice) {
        case 1: (void)v.at(10);                   break; // out_of_range
        case 2: stoi("abc");                      break; // invalid_arg
        case 3: throw 42;                                 // int
        case 4: throw string("custom string");
    }
}

int main() {
    for (int c = 1; c <= 4; ++c) {
        try {
            test(c);
        }
        catch (const out_of_range&)     { cout << c << ": out_of_range\n"; }
        catch (const invalid_argument&) { cout << c << ": invalid_arg\n"; }
        catch (const exception&)        { cout << c << ": exception\n"; }
        catch (int code)                { cout << c << ": int " << code
                                               << "\n"; }
        catch (...)                     { cout << c << ": kuch aur\n"; }
    }
    return 0;
}

/*
 *  Output:
 *        1: out_of_range
 *        2: invalid_arg
 *        3: int 42
 *        4: kuch aur
 *
 *  ⚠ Order: specific pehle. Agar  exception&  sabse upar hota
 *    toh 1 aur 2 bhi wahi pakad leta
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.3 : Stack unwinding → destructors chalte hain                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

struct Guard {
    string name;
    Guard(string n) : name(n) { cout << "  + " << name << endl; }
    ~Guard()                  { cout << "  - " << name << endl; }
};

void level3() { Guard g("level3"); throw runtime_error("boom"); }
void level2() { Guard g("level2"); level3(); cout << "skip\n"; }
void level1() { Guard g("level1"); level2(); }

int main() {
    try {
        level1();
    } catch (const exception& e) {
        cout << "caught: " << e.what() << endl;
    }
    return 0;
}

/*
 *  Output:
 *          + level1
 *          + level2
 *          + level3
 *          - level3       ← unwinding: ulte order mein destroy
 *          - level2
 *          - level1
 *        caught: boom
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.4 : Custom exception class                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// std::exception (ya runtime_error) se inherit karo
class InsufficientFunds : public runtime_error {
    double needed;
public:
    InsufficientFunds(double need)
        : runtime_error("Balance kam hai"), needed(need) {}
    double shortBy() const { return needed; }
};

class Account {
    double balance;
public:
    explicit Account(double b) : balance(b) {}
    void withdraw(double amt) {
        if (amt <= 0)       throw invalid_argument("Amount galat hai");
        if (amt > balance)  throw InsufficientFunds(amt - balance);
        balance -= amt;
    }
    double get() const { return balance; }
};

int main() {
    Account acc(1000);

    for (double amt : {300.0, -5.0, 2000.0}) {
        try {
            acc.withdraw(amt);
            cout << "Withdraw " << amt << " ✔ balance " << acc.get() << endl;
        }
        catch (const InsufficientFunds& e) {
            cout << e.what() << ", " << e.shortBy() << " aur chahiye\n";
        }
        catch (const invalid_argument& e) {
            cout << "Invalid: " << e.what() << endl;
        }
    }
    return 0;
}

/*
 *  Output:
 *        Withdraw 300 ✔ balance 700
 *        Invalid: Amount galat hai
 *        Balance kam hai, 1300 aur chahiye
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.5 : Re-throw + nested try                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
using namespace std;

void process() {
    try {
        throw runtime_error("database down");
    }
    catch (const exception& e) {
        cout << "process(): log kiya → " << e.what() << endl;
        throw;                        // ✔ wahi exception aage bhejo
        // ⚠ throw e;  → copy banti + type "slice" ho sakta
    }
}

int main() {
    try {
        process();
    }
    catch (const exception& e) {
        cout << "main(): user ko bataya → " << e.what() << endl;
    }
    return 0;
}

/*
 *  Output:
 *        process(): log kiya → database down
 *        main(): user ko bataya → database down
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.6 : noexcept                                                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

int safeAdd(int a, int b) noexcept { return a + b; }
int risky(int x) { if (x < 0) throw x; return x; }

struct Item {
    Item() = default;
    Item(Item&&) noexcept { }         // noexcept move → vector isse
    Item(const Item&)    { }          // resize par COPY ki jagah
};                                    // MOVE karega (fast)

int main() {

    cout << boolalpha;
    cout << "safeAdd noexcept? " << noexcept(safeAdd(1, 2)) << endl;
    cout << "risky   noexcept? " << noexcept(risky(1))      << endl;
    cout << "Item move noexcept? "
         << is_nothrow_move_constructible_v<Item> << endl;

    // ⚠ noexcept function throw kare → std::terminate (crash)
    return 0;
}

/*
 *  Output:
 *        safeAdd noexcept? true
 *        risky   noexcept? false
 *        Item move noexcept? true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.7 : Strong guarantee (copy-and-swap)                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

class Inventory {
    vector<int> items = {1, 2, 3};
public:
    // Saare items add karo, ya EK bhi nahi (rollback)
    void addAll(const vector<int>& more) {
        vector<int> temp = items;            // 1. copy par kaam
        for (int x : more) {
            if (x < 0) throw invalid_argument("negative item");
            temp.push_back(x);
        }
        items.swap(temp);                    // 2. commit (noexcept)
    }
    void show() const {
        for (int x : items) cout << x << " ";
        cout << endl;
    }
};

int main() {
    Inventory inv;
    try {
        inv.addAll({4, 5, -1, 6});           // beech mein fail
    } catch (const exception& e) {
        cout << "fail: " << e.what() << endl;
    }
    cout << "inventory: "; inv.show();       // pehle jaisa hi ✔
    return 0;
}

/*
 *  Output:
 *        fail: negative item
 *        inventory: 1 2 3
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 35.8 : Constructor mein exception                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

class Email {
    string value;
public:
    explicit Email(const string& v) : value(v) {
        if (v.find('@') == string::npos)
            throw invalid_argument("Invalid email: " + v);
    }
    const string& get() const { return value; }
};

int main() {
    for (string s : {"a@b.com", "wrong.com"}) {
        try {
            Email e(s);                  // fail → object bana hi nahi
            cout << "OK  : " << e.get() << endl;
        } catch (const invalid_argument& ex) {
            cout << "FAIL: " << ex.what() << endl;
        }
    }
    return 0;
}

/*
 *  Output:
 *        OK  : a@b.com
 *        FAIL: Invalid email: wrong.com
 *
 *  ✔ Constructor fail ho toh destructor NAHI chalta (object
 *    bana hi nahi), lekin already-bane members destroy hote hain
 */
