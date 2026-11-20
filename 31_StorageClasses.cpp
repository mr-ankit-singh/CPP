/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                STORAGE CLASSES  (Scope, Lifetime, Linkage)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Storage class kya batati hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SCOPE     → variable kahan se dikhta hai
 *  ✔ LIFETIME  → kab banta hai, kab khatam hota hai
 *  ✔ LINKAGE   → dusri .cpp files se dikhta hai ya nahi
 *  ✔ STORAGE   → stack, data segment, register ...
 *
 *   KEYWORD        SCOPE       LIFETIME        DEFAULT VALUE
 *   ─────────────  ──────────  ──────────────  ──────────────
 *   (local/auto)   block       block tak       garbage
 *   static local   block       POORA program   0
 *   static global  sirf file   poora program   0
 *   extern         saari files poora program   0
 *   register       block       block tak       (C++17 se hata)
 *   thread_local   block/file  thread tak      0
 *   mutable        class member → const object mein bhi badlo
 *
 *  ⚠ C++11 mein  "auto"  ka matlab badal gaya → ab type
 *    deduction (07 file). Storage class ke liye nahi.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  LOCAL (automatic)                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Function / block ke andar → stack par
 *  ✔ Har call par NAYA banta hai, block khatam → destroy
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  static LOCAL                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        void f() { static int count = 0; ++count; }
 *
 *  ✔ Sirf PEHLI baar initialize hota hai
 *  ✔ Calls ke beech value YAAD rehti hai
 *  ✔ C++11 se initialization thread-safe hai
 *    (isliye "Meyers singleton" pattern safe hai)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  static GLOBAL  /  anonymous namespace                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Global ke saath static → INTERNAL linkage
 *    (sirf isi .cpp file mein dikhega)
 *  ✔ Modern style → anonymous namespace { } (32 file)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  extern                                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        // a.cpp
 *        int counter = 0;          // DEFINITION (memory yahan)
 *        // b.cpp
 *        extern int counter;       // DECLARATION (sirf batao)
 *
 *  ✔ "Ye variable kahin aur define hai" → linker dhundhega
 *  ✔ Definition sirf EK jagah (One Definition Rule)
 *  ✔ C++17: header mein  inline int counter = 0;  bhi chalta
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  register  (DEPRECATED)                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Purane zamane mein: "is variable ko CPU register mein rakho"
 *  ✔ C++17 se REMOVED → compiler khud better decide karta hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  mutable                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ const object / const member function mein bhi us member ko
 *    badal sakte ho
 *  ✔ Use: cache, counters, mutex (logical const-ness)
 *  ✔ Lambda mein: [x]() mutable { x++; }  (20 file)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  thread_local  (C++11)                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Har thread ki apni ALAG copy
 *  ✔ Multithreading file (23.0) mein kaam aata hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.1 : local vs static local                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void counter() {
    int local = 0;              // har call par naya
    static int total = 0;       // sirf ek baar banta hai
    ++local;
    ++total;
    cout << "local = " << local << ", static total = " << total << endl;
}

int main() {
    counter();
    counter();
    counter();
    return 0;
}

/*
 *  Output:
 *        local = 1, static total = 1
 *        local = 1, static total = 2
 *        local = 1, static total = 3
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.2 : Default values (global/static = 0)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int        globalVar;           // 0
static int fileVar;             // 0

int main() {

    static int staticLocal;     // 0
    int        localVar = -1;   // init nahi karte toh garbage hota

    cout << "global       = " << globalVar   << endl;
    cout << "static file  = " << fileVar     << endl;
    cout << "static local = " << staticLocal << endl;
    cout << "local (init) = " << localVar    << endl;

    return 0;
}

/*
 *  Output:
 *        global       = 0
 *        static file  = 0
 *        static local = 0
 *        local (init) = -1
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.3 : static local se unique ID + singleton                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

int nextId() {
    static int id = 1000;
    return ++id;
}

// Meyers singleton → pehli call par banta hai, thread-safe
class Config {
    Config() { cout << "  [Config bana — sirf ek baar]\n"; }
public:
    string appName = "MyApp";
    static Config& instance() {
        static Config c;
        return c;
    }
};

int main() {
    cout << nextId() << " " << nextId() << " " << nextId() << endl;

    Config::instance().appName = "LearnCpp";
    cout << Config::instance().appName << endl;
    return 0;
}

/*
 *  Output:
 *        1001 1002 1003
 *          [Config bana — sirf ek baar]
 *        LearnCpp
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.4 : extern (ek file mein simulate)                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// Declaration → "kahin neeche / dusri file mein define hai"
extern int sharedCount;
void increment();

int main() {
    increment();
    increment();
    cout << "sharedCount = " << sharedCount << endl;
    return 0;
}

// Definition (real project mein ye alag .cpp file mein hota)
int sharedCount = 10;
void increment() { ++sharedCount; }

/*
 *  Output:
 *        sharedCount = 12
 *
 *  Real multi-file setup → 34_CompilationAndLinking.cpp
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.5 : mutable → const object mein bhi badlo                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Document {
    string text;
    mutable int readCount = 0;          // const fn mein bhi badlega
public:
    Document(string t) : text(t) {}

    const string& read() const {        // const function
        ++readCount;                    // ✔ mutable ki wajah se
        return text;
    }
    int reads() const { return readCount; }
};

int main() {
    const Document doc("Hello");        // const object
    doc.read();
    doc.read();
    cout << "text  = " << doc.read() << endl;
    cout << "reads = " << doc.reads() << endl;
    return 0;
}

/*
 *  Output:
 *        text  = Hello
 *        reads = 3
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.6 : thread_local → har thread ki apni copy                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

thread_local int perThread = 0;     // har thread ka alag
int shared = 0;                      // sab ka ek
mutex m;

void work(const char* name) {
    for (int i = 0; i < 3; ++i) { ++perThread; }
    lock_guard<mutex> lock(m);
    ++shared;
    cout << name << " : perThread = " << perThread << endl;
}

int main() {
    thread t1(work, "T1");
    thread t2(work, "T2");
    t1.join();
    t2.join();
    cout << "main : perThread = " << perThread
         << ", shared = " << shared << endl;
    return 0;
}

/*
 *  Output (T1/T2 ka order badal sakta hai):
 *        T1 : perThread = 3
 *        T2 : perThread = 3
 *        main : perThread = 0, shared = 2
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.7 : Scope + lifetime (block, shadowing)                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int x = 1;                               // global

int main() {

    int x = 2;                           // global ko chhupa diya
    {
        int x = 3;                       // phir chhupa diya
        cout << "inner x  = " << x   << endl;
        cout << "global x = " << ::x << endl;   // :: se global
    }
    cout << "main x   = " << x << endl;

    for (int i = 0; i < 1; ++i) { /* i sirf yahan */ }
    // cout << i;   ✘ error → scope khatam

    return 0;
}

/*
 *  Output:
 *        inner x  = 3
 *        global x = 1
 *        main x   = 2
 *
 *  ⚠ Shadowing confusing hai → alag naam rakho
 *    (g++ -Wshadow warning deta hai)
 */
