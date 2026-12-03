/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               DYNAMIC MEMORY  (new, delete, stack vs heap)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The memory of a running program
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        HIGH ADDRESS
 *        ┌──────────────────────┐
 *        │        STACK         │ ← local variables, function calls
 *        │          ↓           │   (created / destroyed AUTOMATICALLY)
 *        │                      │
 *        │          ↑           │
 *        │         HEAP         │ ← memory you ASK for with new
 *        ├──────────────────────┤   (YOU must give it back with delete)
 *        │   BSS                │ ← globals / statics without a value (0)
 *        │   DATA               │ ← globals / statics with a value
 *        │   TEXT (code)        │ ← the compiled machine instructions
 *        └──────────────────────┘
 *        LOW ADDRESS
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  STACK vs HEAP                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition — STACK: memory for local variables. It is given and
 *    taken back automatically when a function / block starts and ends.
 *  ✔ Definition — HEAP (free store): a big pool of memory you request
 *    at run time with new, and must return yourself with delete.
 *
 *  ✔ Simple words me: stack = hotel ka room, checkout pe apne aap
 *    saaf ho jaata hai. Heap = kiraye ka godown — jab tak tum khud
 *    chaabi wapas nahi karoge (delete), woh tumhare naam par rahega.
 *
 *   POINT               STACK                    HEAP
 *   ──────────────────  ───────────────────────  ──────────────────────────
 *   who manages it      the compiler (automatic) YOU (new / delete)
 *   size                small (~1-8 MB)          large (as big as RAM)
 *   speed               very fast                slower (allocator work)
 *   lifetime            ends with the scope      until you delete it
 *   size known when?    at compile time          can be decided at RUN time
 *   typical mistake     stack overflow           memory leak, dangling ptr
 *
 *  Why do we need the heap?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ size known only at run time ("user decides how many students")
 *  ✔ the object must OUTLIVE the function that created it
 *  ✔ the object is too big for the stack (40 MB array)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  new  —  ask for heap memory                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: new creates an object on the heap and returns its
 *    ADDRESS (a pointer). It also runs the constructor.
 *
 *  Syntax (single object):
 *        type* p = new type;            // uninitialized (garbage for int)
 *        type* p = new type(value);     // initialized with value
 *        type* p = new type{value};     // same, C++11 braces
 *
 *        int* p = new int(42);
 *
 *        STACK                          HEAP
 *        ┌────────────┐                 ┌────────┐
 *        │ p = 0x7A10 │ ──────────────► │   42   │  address 0x7A10
 *        └────────────┘                 └────────┘
 *        (p itself is a normal          (this lives until
 *         local variable)                you call delete)
 *
 *  Syntax (array):
 *        type* a = new type[n];         // n can be a run-time value!
 *        type* a = new type[n]();       // all elements zero / default
 *        type* a = new type[n]{1, 2};   // first ones given, rest zero
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  delete  —  give the memory back                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: delete runs the destructor and returns the memory to
 *    the heap. After delete, the pointer still holds the OLD address,
 *    but that memory is no longer yours.
 *
 *  Syntax:
 *        delete p;          // for memory from  new type
 *        delete[] a;        // for memory from  new type[n]   ⚠ [] needed
 *        p = nullptr;       // good habit: mark the pointer as empty
 *
 *   ALLOCATED WITH     FREE WITH        MISMATCH →
 *   ─────────────────  ───────────────  ─────────────────────────────────
 *   new T              delete p         undefined behaviour (crash / leak)
 *   new T[n]           delete[] p       undefined behaviour
 *   malloc(...)        free(p)          never mix new/delete with
 *                                       malloc/free
 *
 *  ✔ delete nullptr;  → completely safe, does nothing
 *  ✔ Why delete[]? new[] secretly stores the element count, so delete[]
 *    knows how many destructors to run. Plain delete runs only ONE.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  THE CLASSIC BUGS  (with pictures)                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Memory LEAK — you lost the only pointer to heap memory
 *  ────────────────────────────────────────────────────────────────────────────
 *        void f() { int* p = new int[100]; }   ← no delete
 *
 *        after f() returns: p is gone (stack) HEAP ┌──────────┐
 *                                                  │ 400 bytes│ ← nobody can free
 *                                                  └──────────┘   
 *        call f() 1 million times → 400 MB wasted → program slows / dies
 *
 *  DANGLING pointer — the memory is gone, the pointer isn't
 *  ────────────────────────────────────────────────────────────────────────────
 *        int* p = new int(5);
 *        delete p;                 HEAP ┌────────┐
 *        *p = 10;  ✘              p ──► │ (freed)│  writing here corrupts
 *                                       └────────┘  someone else's data
 *
 *   BUG                WHAT HAPPENED                     PREVENTION
 *   ─────────────────  ────────────────────────────────  ────────────────────
 *   memory leak        new without delete (or an early   smart pointers,
 *                      return / exception skipped it)    RAII, vector
 *   dangling pointer   used memory after delete          p = nullptr after
 *                                                        delete
 *   double delete      deleted the same memory twice     p = nullptr / smart
 *                                                        pointers
 *   mismatch           new[] freed with delete           always delete[]
 *   uninitialized      new int → garbage value           new int() / {}
 *
 *  ✔ Catch them automatically:  g++ -fsanitize=address -g file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHEN new FAILS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ If the heap can't give the memory, new THROWS std::bad_alloc
 *  ✔ new (std::nothrow) T[n]  → returns nullptr instead of throwing
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  MODERN C++ RULE  —  avoid raw new / delete                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NEED                              USE INSTEAD OF new / delete
 *   ────────────────────────────────  ──────────────────────────────────
 *   a dynamic array                   std::vector<T>
 *   one object with ONE owner         std::unique_ptr<T> + make_unique
 *   one object with SHARED owners     std::shared_ptr<T> + make_shared
 *   a dynamic string                  std::string
 *
 *  ✔ RAII: the resource is acquired in a CONSTRUCTOR and released in
 *    the DESTRUCTOR → destructors always run, so leaks become
 *    impossible (PROGRAM 28.5)
 *  ✔ Phir bhi new / delete samajhna zaroori hai: interviews, purana
 *    code, aur smart pointers andar se yahi karte hain (file 42)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  C-STYLE  malloc / free  (for knowledge only)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        int* p = (int*)malloc(n * sizeof(int));   // bytes, not elements
 *        free(p);
 *
 *   POINT           new / delete              malloc / free
 *   ──────────────  ────────────────────────  ─────────────────────────
 *   constructor     called                    NOT called
 *   type            correct pointer type      void* → must cast
 *   on failure      throws bad_alloc          returns NULL
 *   size            compiler computes it      you give BYTES yourself
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.1 : new / delete (single value)                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int* p = new int(42);              // one int on the heap
    cout << "*p = " << *p << endl;     // *p = 42
    cout << "p  = " << p << endl;      // p  = 0x1e6b2e115d0  (varies)

    *p += 8;
    cout << "*p = " << *p << endl;     // *p = 50

    delete p;                          // give the memory back
    p = nullptr;                       // avoid a dangling pointer

    delete p;                          // deleting nullptr is safe
    cout << "cleanup done" << endl;    // cleanup done
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.2 : dynamic array -> size decided at run time                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int n = 7;                         // could come from cin at run time
    int* arr = new int[n]();           // () → every element starts at 0

    for (int i = 0; i < n; ++i) arr[i] = (i + 1) * 10;
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;                      // 10 20 30 40 50 60 70

    delete[] arr;                      // ⚠ [] because it was new[]
    arr = nullptr;
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.3 : dynamic 2D array (and the modern way)                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int rows = 3, cols = 4;

    // way 1: an array of row pointers
    //   m ──► [ row0* | row1* | row2* ]
    //            │       │       │
    //            ▼       ▼       ▼
    //          [....]  [....]  [....]   (each row allocated separately)
    int** m = new int*[rows];
    for (int i = 0; i < rows; ++i) m[i] = new int[cols]();

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j) m[i][j] = i * cols + j;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) cout << m[i][j] << "\t";
        cout << endl;
    }
    // 0   1   2   3
    // 4   5   6   7
    // 8   9   10  11

    for (int i = 0; i < rows; ++i) delete[] m[i];   // free rows first
    delete[] m;                                     // then the row table

    // ✔ way 2 (modern): vector of vectors — no delete at all
    vector<vector<int>> v(rows, vector<int>(cols, 7));
    cout << "v[2][3] = " << v[2][3] << endl;       // v[2][3] = 7
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.4 : new object -> constructor, delete -> destructor           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Box {
    string name;
public:
    Box(string n) : name(n) { cout << "  constructor: " << name << endl; }
    ~Box()                  { cout << "  destructor : " << name << endl; }
};

int main() {

    cout << "stack object:" << endl;
    {
        Box s("stackBox");           // destroyed automatically at }
    }

    cout << "heap object:" << endl;
    Box* h = new Box("heapBox");
    cout << "  (still alive after its scope)" << endl;
    delete h;                        // destructor runs HERE

    cout << "heap array:" << endl;
    Box* many = new Box[2]{string("arr0"), string("arr1")};
    delete[] many;                   // destructor for EVERY element
    return 0;
}
// Output:
// stack object:
//   constructor: stackBox
//   destructor : stackBox
// heap object:
//   constructor: heapBox
//   (still alive after its scope)
//   destructor : heapBox
// heap array:
//   constructor: arr0
//   constructor: arr1
//   destructor : arr1      ← reverse order
//   destructor : arr0


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.5 : a memory leak, and the RAII fix                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int liveAllocations = 0;

void leaky(bool fail) {              // ✘ early return skips delete
    int* data = new int[100];
    ++liveAllocations;
    if (fail) return;                // ← delete never happens!
    delete[] data;
    --liveAllocations;
}

class IntBuffer {                    // ✔ RAII wrapper
    int* p;
public:
    explicit IntBuffer(int n) : p(new int[n]) { ++liveAllocations; }
    ~IntBuffer() { delete[] p; --liveAllocations; }  // ALWAYS runs
    IntBuffer(const IntBuffer&) = delete;            // no copies
    IntBuffer& operator=(const IntBuffer&) = delete;
    int& operator[](int i) { return p[i]; }
};

void safe(bool fail) {
    IntBuffer buf(100);
    buf[0] = 1;
    if (fail) return;                // the destructor still runs
}

int main() {
    leaky(true);
    cout << "after leaky: live = " << liveAllocations << endl;  // 1  ← LEAK
    liveAllocations = 0;
    safe(true);
    cout << "after safe:  live = " << liveAllocations << endl;  // 0  ✔
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.6 : bad_alloc and nothrow                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstddef>
#include <iostream>
#include <new>
using namespace std;

int main() {

    size_t huge = static_cast<size_t>(-1) / 2;      // impossible size

    try {
        char* p = new char[huge];
        delete[] p;
    } catch (const bad_alloc& e) {
        cout << "caught: " << e.what() << endl;     // caught: std::bad_alloc
    }

    char* q = new (nothrow) char[huge];             // no exception
    if (!q) cout << "nothrow gave nullptr" << endl; // nothrow gave nullptr
    delete[] q;                                     // safe on nullptr
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.7 : stack vs heap lifetime + big arrays                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int* makeOnHeap() {
    int* p = new int(7);             // lives after the function returns
    return p;
}

int depth = 0;
void recurse() {                     // every call uses a stack frame
    ++depth;
    if (depth < 10000) recurse();    // limited so it doesn't crash
}

int main() {

    int* p = makeOnHeap();
    cout << "heap value after function: " << *p << endl;   // 7
    delete p;

    recurse();
    cout << "recursion depth: " << depth << endl;          // 10000

    // ⚠ a huge LOCAL array can overflow the stack:
    //   int big[10'000'000];    ✘ 40 MB on a ~1-8 MB stack
    int* big = new int[10'000'000];  // ✔ on the heap it's fine
    big[0] = 1;
    cout << "40 MB allocated on the heap" << endl;
    delete[] big;
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.8 : the same job with modern tools (no delete anywhere)       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

struct Player {
    string name;
    Player(string n) : name(move(n)) { cout << "  + " << name << endl; }
    ~Player() { cout << "  - " << name << endl; }
};

int main() {
    {
        vector<int> scores(5, 0);                  // instead of new int[5]
        auto boss = make_unique<Player>("boss");   // instead of new Player
        auto shared = make_shared<Player>("team"); // shared ownership
        auto copy = shared;                        // 2 owners now
        scores[0] = 99;
        cout << "scores[0] = " << scores[0] << ", owners of team = "
             << shared.use_count() << endl;
    }                                              // everything freed HERE
    cout << "scope ended, nothing leaked" << endl;
    return 0;
}
// Output:
//   + boss
//   + team
// scores[0] = 99, owners of team = 2
//   - team
//   - boss
// scope ended, nothing leaked
