/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                STORAGE CLASSES  (Scope, Lifetime, Linkage)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a storage class?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ A storage class is a keyword written BEFORE a variable's type.
 *    It decides 4 things about the variable:
 *
 *   PROPERTY   QUESTION IT ANSWERS                      EXAMPLE
 *   ─────────  ───────────────────────────────────────  ───────────────
 *   SCOPE      WHERE in the code can I use its name?    inside { } only
 *   LIFETIME   WHEN is it created and destroyed?        till the } ends
 *   LINKAGE    Can OTHER .cpp files use it?             yes / no
 *   STORAGE    WHERE in memory does it live?            stack / data
 *
 *  General syntax:
 *
 *        storage_class  type  name  =  value;
 *        ─────────────  ────  ────     ─────
 *            static      int  count  =   0;
 *            extern      int  total;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE 3 WORDS THAT CONFUSE EVERYONE                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ SCOPE = visibility of the NAME (a compile-time idea)
 *  ✔ LIFETIME = existence of the MEMORY (a run-time idea)
 *    They are NOT the same thing:
 *
 *        void f() {
 *            static int n = 0;   // SCOPE    : only inside f()
 *        }                       // LIFETIME : whole program
 *
 *        → outside f() you can't write n (scope over),
 *          but its memory is still alive and keeps its value
 *
 *  ✔ Asaan tareeke se: SCOPE = "naam kahan se BULA sakte ho",
 *    LIFETIME = "cheez memory me KAB TAK zinda hai". Jaise ghar ke andar
 *    rakha locker: bahar se dikhta nahi (scope), par andar saamaan
 *    saalon tak pada rehta hai (lifetime).
 *
 *  ✔ LINKAGE = can another FILE refer to the same variable?
 *        no linkage       → local variables (only that block)
 *        internal linkage → only THIS .cpp file   (static global)
 *        external linkage → ALL .cpp files        (normal global)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  WHERE VARIABLES LIVE IN MEMORY                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        high address
 *        ┌──────────────────────────────┐
 *        │  STACK                       │ ← local variables, function
 *        │  (grows down ↓)              │   parameters. Created on a
 *        │                              │   call, removed on return
 *        ├──────────────────────────────┤
 *        │                              │
 *        │  (free space)                │
 *        │                              │
 *        ├──────────────────────────────┤
 *        │  HEAP  (grows up ↑)          │ ← new / malloc (file 28)
 *        ├──────────────────────────────┤
 *        │  DATA / BSS                  │ ← globals, static globals,
 *        │                              │   static locals. Created
 *        │                              │   ONCE, live till the end.
 *        │                              │   BSS = not initialized →
 *        │                              │   filled with 0
 *        ├──────────────────────────────┤
 *        │  CODE (text)                 │ ← the compiled functions
 *        └──────────────────────────────┘
 *        low address
 *
 *  ✔ That is why a global / static gets 0 by default (BSS is zeroed)
 *    and a local gets GARBAGE (the stack slot has old data)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ALL STORAGE CLASSES AT A GLANCE                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD        SCOPE        LIFETIME      LINKAGE    DEFAULT  MEMORY
 *   ─────────────  ───────────  ────────────  ─────────  ───────  ──────
 *   (none) local   block        block         none       garbage  stack
 *   static local   block        whole prog.   none       0        data
 *   (none) global  whole file   whole prog.   external   0        data
 *   static global  this file    whole prog.   internal   0        data
 *   extern         where        whole prog.   external   (from    data
 *                  declared                              defn.)
 *   thread_local   block/file   one thread    as above   0        TLS
 *   mutable        class member: can change even inside a const object
 *   register       removed in C++17 (don't use)
 *   auto           in C++11+ it means "deduce the type" (file 07),
 *                  NOT a storage class any more
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  LOCAL (AUTOMATIC) VARIABLE                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a variable declared inside a function or a { }
 *    block, with no storage keyword. It is created when the line runs
 *    and destroyed when the block ends.
 *
 *  Syntax:
 *        type name = value;          // inside a block
 *        int  count = 0;
 *
 *        (old C++98 style "auto int count = 0;" is an ERROR today)
 *
 *  ✔ Scope    : from its line to the closing }
 *  ✔ Lifetime : same block — a NEW copy on every call
 *  ✔ Memory   : stack       ✔ Default : garbage → always initialize!
 *
 *        call 1:  f() { int x = 0; x++; }   x created → 1 → destroyed
 *        call 2:  f() { int x = 0; x++; }   NEW x     → 1 → destroyed
 *                 (nothing is remembered between calls)
 *
 *  ✔ Jaise whiteboard: har class (call) me naya likho, class khatam →
 *    board saaf. Agli baar kuch yaad nahi rehta.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  static LOCAL VARIABLE                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a local variable with the keyword static. Its NAME is
 *    still local, but its MEMORY lives for the whole program, so the
 *    value is REMEMBERED between function calls.
 *
 *  Syntax:
 *        static type name = value;   // inside a function
 *        static int  calls = 0;
 *
 *  ✔ Initialized only ONCE — the first time the line runs. Later calls
 *    SKIP the initialization line.
 *  ✔ Scope : the block        ✔ Lifetime : whole program
 *  ✔ Memory: data segment     ✔ Default  : 0
 *  ✔ Since C++11 the first initialization is thread-safe
 *
 *        program start ──────────────────────────────────── program end
 *        f() call 1: calls created = 0 → 1   ┐
 *        f() call 2:          (same) 1 → 2   │ one variable, alive
 *        f() call 3:          (same) 2 → 3   ┘ the whole time
 *
 *  ✔ Jaise diary: function ke andar rakhi hai (koi aur padh nahi
 *    sakta), par har call me wahi diary khulti hai — pichhla likha
 *    hua yaad rehta hai.
 *  ✔ Use: call counters, unique IDs, cache, "Meyers singleton"
 *  ⚠ Don't use it when each call needs a fresh value, and be careful
 *    with recursion (all calls share the same variable)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  GLOBAL VARIABLE  vs  static GLOBAL VARIABLE                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Global: declared OUTSIDE all functions → usable in the whole file
 *    (after the declaration) and, by default, from OTHER files too
 *    (external linkage).
 *  ✔ static global: same, but static makes it PRIVATE to this .cpp
 *    file (internal linkage). Another file can have its own variable
 *    with the same name without a clash.
 *
 *  Syntax:
 *        int        total = 0;         // global → all files can use it
 *        static int hits  = 0;         // only THIS file can use it
 *        static void helper() {}       // works for functions too
 *        namespace { int hits = 0; }   // modern way, same effect
 *                                      // (anonymous namespace, file 32)
 *
 *        a.cpp                               b.cpp
 *        ┌───────────────────────┐           ┌───────────────────────┐
 *        │ int total = 0;  ──────┼── seen ──►│ extern int total; ✔   │
 *        │ static int hits = 0;  │   ✘ ─────►│ extern int hits;  ✘   │
 *        └───────────────────────┘ (hidden)  │ (linker error)        │
 *                                            └───────────────────────┘
 *
 *  ✔ Global = public notice board (sab files padh sakti hain).
 *    static global = ghar ki diary (sirf yahi file).
 *  ⚠ Avoid too many globals: any function can change them → bugs are
 *    hard to track. Prefer static / anonymous namespace when only one
 *    file needs it.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  extern                                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: extern DECLARES a variable without creating it. It
 *    tells the compiler "this variable exists, it is DEFINED somewhere
 *    else (another file or later in this file) — the linker will
 *    connect them".
 *  ✔ Simple shabdon me: extern = "yeh variable kahin aur bana hua
 *    hai, main sirf uska naam use kar raha hoon". Memory yahan NAHI
 *    banti — sirf ek promise hai, jo linker poora karta hai.
 *
 *  Syntax:
 *        extern type name;           // declaration, no memory
 *        extern int  total;
 *
 *        int total = 0;              // definition, memory is here
 *
 *   DECLARATION                        DEFINITION
 *   ─────────────────────────────────  ─────────────────────────────
 *   extern int total;                  int total = 0;
 *   only says the name + type          creates the memory
 *   can appear MANY times              EXACTLY ONCE in the program
 *                                      (One Definition Rule)
 *
 *  The usual multi-file pattern:
 *
 *        globals.h    →  extern int total;      // declaration
 *        globals.cpp  →  int total = 0;         // the one definition
 *        main.cpp     →  #include "globals.h"   // use total freely
 *
 *        build:  g++ main.cpp globals.cpp -o app
 *
 *  ⚠ extern int x = 5;  is a DEFINITION (the = makes it one)
 *  ✔ C++17: in a header,  inline int total = 0;  is allowed — the
 *    linker keeps one copy (no separate .cpp needed)
 *  ✔ A const global has INTERNAL linkage by default; to share it:
 *        extern const int LIMIT = 100;    // in one .cpp
 *        extern const int LIMIT;          // in the others
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   8)  mutable                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: mutable is written on a CLASS DATA MEMBER. That
 *    member can be changed even inside a const object or a const
 *    member function.
 *
 *  Syntax:
 *        class Name {
 *            mutable type member;
 *        };
 *        mutable int readCount = 0;
 *
 *  ✔ Use: things that don't change the object's "real" value —
 *    counters, caches, a mutex (logical constness)
 *  ✔ Jaise library ki kitaab (const): kitaab ka content nahi badal
 *    sakte, par "kitni baar padhi gayi" wala counter badal sakta hai →
 *    woh counter mutable hai
 *  ✔ Lambda: [x]() mutable { x++; } lets the lambda change its copy
 *    of x (file 20)
 *  ⚠ Not for normal variables — only class members
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   9)  thread_local  (C++11)                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: every THREAD gets its OWN copy of the variable. It is
 *    created when the thread starts (or first uses it) and destroyed
 *    when that thread ends.
 *
 *  Syntax:
 *        thread_local type name = value;
 *        thread_local int  perThread = 0;
 *        static thread_local int x;      // can combine with static /
 *                                        // extern
 *
 *        main thread     T1              T2
 *        perThread = 0   perThread = 3   perThread = 3
 *        (each box is a SEPARATE variable — no sharing, no locking)
 *
 *  ✔ Jaise har student ki apni copy: sab ek hi naam ki notebook
 *    rakhte hain, par har ek ki notebook ALAG hai — koi jhagda nahi.
 *
 *  ✔ Use: per-thread counters, random generators, buffers
 *  ✔ More in 46_Multithreading.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   10)  register  (REMOVED IN C++17)                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax (old):
 *        register int i;     // C++17 and later: compile error
 *
 *  ✔ Meant: "please keep this variable in a CPU register for speed"
 *  ✔ Modern compilers decide this better on their own → the keyword
 *    was deprecated in C++11 and REMOVED in C++17
 *  ✔ Just write  int i;
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.1 : local variable → new on every call                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void visit() {
    int count = 0;              // created again on EVERY call
    count++;
    cout << "count = " << count << endl;
}

int main() {
    visit();                    // count = 1
    visit();                    // count = 1   (old value is gone)
    visit();                    // count = 1

    {
        int temp = 5;           // lives only inside these { }
        cout << temp << endl;   // 5
    }
    // cout << temp;            ✘ error: temp is out of scope

    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.2 : local vs static local                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

void counter() {
    int local = 0;              // new every call
    static int total = 0;       // created ONCE, remembered
    ++local;
    ++total;
    cout << "local = " << local << ", static total = " << total << endl;
}

int main() {
    counter();                  // local = 1, static total = 1
    counter();                  // local = 1, static total = 2
    counter();                  // local = 1, static total = 3
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.3 : static initialization runs only once                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int makeStart() {
    cout << "  (initializing...)" << endl;
    return 100;
}

void f() {
    static int n = makeStart(); // this line runs makeStart() ONCE
    n++;
    cout << "n = " << n << endl;
}

int main() {
    f();                        // (initializing...)   n = 101
    f();                        // n = 102              (no init)
    f();                        // n = 103
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.4 : default values (global / static = 0)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int        globalVar;           // 0 (BSS is zero-filled)
static int fileVar;             // 0

int main() {

    static int staticLocal;     // 0
    int        localVar = -1;   // without "= -1" it would be garbage

    cout << "global       = " << globalVar   << endl;   // 0
    cout << "static file  = " << fileVar     << endl;   // 0
    cout << "static local = " << staticLocal << endl;   // 0
    cout << "local (init) = " << localVar    << endl;   // -1

    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.5 : lifetime you can SEE (constructor / destructor)           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

struct Tracker {
    string name;
    Tracker(string n) : name(n) { cout << "  create  " << name << endl; }
    ~Tracker() { cout << "  destroy " << name << endl; }
};

Tracker g("global");            // created BEFORE main starts

void f() {
    Tracker loc("local");       // created and destroyed every call
    static Tracker st("static local");  // created on the FIRST call only
}

int main() {
    cout << "main starts" << endl;
    f();
    f();
    cout << "main ends" << endl;
    return 0;
}
// Output:
//   create  global
// main starts
//   create  local
//   create  static local
//   destroy local
//   create  local
//   destroy local
// main ends
//   destroy static local          ← static lives till the program ends
//   destroy global


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.6 : static local → unique ID + singleton                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

int nextId() {
    static int id = 1000;       // remembered between calls
    return ++id;
}

// Meyers singleton → object created on the first call, thread-safe
class Config {
    Config() { cout << "  [Config created - only once]" << endl; }
public:
    string appName = "MyApp";
    static Config& instance() {
        static Config c;        // ONE object for the whole program
        return c;
    }
};

int main() {
    cout << nextId() << " ";    // 1001
    cout << nextId() << " ";    // 1002
    cout << nextId() << endl;   // 1003

    Config::instance().appName = "LearnCpp";  // [Config created - only once]
    cout << Config::instance().appName << endl;   // LearnCpp
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.7 : static global, static function, anonymous namespace       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

static int hits = 0;            // internal linkage: this file only

static void addHit() {          // static function: this file only
    hits++;
}

namespace {                     // modern way to say "this file only"
    int misses = 0;
    void addMiss() { misses++; }
}

int main() {
    addHit();
    addHit();
    addMiss();
    cout << "hits = " << hits << ", misses = " << misses << endl;
    // hits = 2, misses = 1

    // In another .cpp file:
    //   extern int hits;   → linker error: hits is not visible there
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.8 : extern → use before the definition                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

extern int sharedCount;         // DECLARATION: "defined somewhere else"
void increment();               // a function declaration is extern
                                // by default

int main() {
    increment();
    increment();
    cout << "sharedCount = " << sharedCount << endl;   // sharedCount = 12
    return 0;
}

// DEFINITION (in a real project this would be in another .cpp file)
int sharedCount = 10;
void increment() { ++sharedCount; }

// Real two-file version:
//   counter.cpp :  int sharedCount = 10;
//   main.cpp    :  extern int sharedCount;  ... use it ...
//   build       :  g++ main.cpp counter.cpp -o app
// More in 34_CompilationAndLinking.cpp


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.9 : C++17 inline variable (header-friendly global)            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// This line could sit in a header included by many .cpp files.
// "inline" tells the linker: all copies are the SAME variable.
inline int appVersion = 3;

int main() {
    appVersion++;
    cout << "version = " << appVersion << endl;   // version = 4
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.10 : mutable → change a member inside a const object          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Document {
    string text;
    mutable int readCount = 0;          // allowed to change in const
public:
    Document(string t) : text(t) {}

    const string& read() const {        // const function
        ++readCount;                    // ✔ only because of mutable
        return text;
    }
    int reads() const { return readCount; }
};

int main() {
    const Document doc("Hello");        // const object
    doc.read();
    doc.read();
    cout << "text  = " << doc.read() << endl;   // text  = Hello
    cout << "reads = " << doc.reads() << endl;  // reads = 3
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.11 : thread_local → every thread has its own copy             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

thread_local int perThread = 0;     // separate copy per thread
int shared = 0;                     // ONE copy for everybody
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
    t1.join();                      // T1 : perThread = 3
    t2.join();                      // T2 : perThread = 3   (order may vary)
    cout << "main : perThread = " << perThread
         << ", shared = " << shared << endl;   // main : perThread = 0,
    return 0;                                  //        shared = 2
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 31.12 : scope + shadowing (same name in nested blocks)           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int x = 1;                               // global

int main() {

    int x = 2;                           // hides the global x
    {
        int x = 3;                       // hides main's x
        cout << "inner x  = " << x   << endl;   // inner x  = 3
        cout << "global x = " << ::x << endl;   // global x = 1  (:: = global)
    }
    cout << "main x   = " << x << endl;  // main x   = 2

    for (int i = 0; i < 1; ++i) { /* i exists only here */ }
    // cout << i;   ✘ error: i is out of scope

    return 0;
}
// ⚠ Shadowing is confusing → use different names
//   (g++ -Wshadow warns about it)
