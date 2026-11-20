/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               DYNAMIC MEMORY  (new, delete, stack vs heap)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Program ki memory ke hisse:
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        HIGH ADDRESS
 *        ┌──────────────────────┐
 *        │        STACK         │  local variables, function
 *        │          ↓           │  calls (auto create / destroy)
 *        │                      │
 *        │          ↑           │
 *        │         HEAP         │  new se maangi memory
 *        ├──────────────────────┤  (khud delete karni padti)
 *        │   BSS (uninit data)  │  global/static = 0
 *        │   DATA (init data)   │  global/static with value
 *        │   TEXT (code)        │  machine instructions
 *        └──────────────────────┘
 *        LOW ADDRESS
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  STACK vs HEAP                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT            STACK                  HEAP
 *   ───────────────  ─────────────────────  ─────────────────────
 *   Kaun manage      compiler (automatic)   programmer (new/del)
 *   Size             chhota (~1-8 MB)       bada (RAM jitna)
 *   Speed            bahut tez              thoda slow
 *   Lifetime         scope khatam = khatam  delete tak zinda
 *   Size runtime     NAHI                   HAAN
 *   Galti            stack overflow         memory leak, dangling
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  new  &  delete                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        int* p = new int;           // ek int (garbage)
 *        int* p = new int(5);        // value 5
 *        int* p = new int{5};        // C++11
 *        delete p;                   // free
 *
 *        int* a = new int[n];        // array (n runtime!)
 *        int* a = new int[n]();      // sab 0
 *        delete[] a;                 // ⚠ array ke liye [] zaroori
 *
 *  ✔ new  → memory + constructor call
 *  ✔ delete → destructor call + memory free
 *  ⚠ new[] ke saath delete (bina []) → Undefined Behaviour
 *  ⚠ Memory khatam → std::bad_alloc exception
 *        new (nothrow) int[n] → nullptr deta hai, throw nahi
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  COMMON BUGS                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   BUG                MATLAB                       BACHAV
 *   ─────────────────  ───────────────────────────  ──────────────
 *   Memory leak        new kiya, delete bhool gaye  smart pointer
 *   Dangling pointer   delete ke baad bhi use       p = nullptr
 *   Double delete      do baar delete               p = nullptr
 *   Mismatch           new[] + delete               delete[]
 *   Use uninitialized  new int → garbage            new int()
 *
 *  ✔ delete nullptr  → safe hai, kuch nahi hota
 *  ✔ Bugs pakadna:  g++ -fsanitize=address -g file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  MODERN C++ RULE                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Raw new / delete se BACHO
 *        Array   → std::vector
 *        Object  → std::unique_ptr / std::make_unique  (21.1)
 *        Shared  → std::shared_ptr
 *  ✔ RAII: resource ko object ke constructor mein lo,
 *    destructor mein chhodo → leak impossible
 *  ✔ new/delete samajhna zaroori hai (interview + legacy code)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  C-STYLE  malloc / free  (sirf jaankari ke liye)                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT           new / delete         malloc / free
 *   ──────────────  ───────────────────  ─────────────────────
 *   Constructor     call hota hai        NAHI
 *   Type            sahi type milta      void* (cast karo)
 *   Fail par        bad_alloc throw      NULL return
 *   Size            compiler nikale      bytes khud do
 *  ⚠ new ko free() se ya malloc ko delete se kabhi mat chhodo
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.1 : new / delete  (single value)                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int* p = new int(42);              // heap par ek int
    cout << "*p = " << *p << "  (address " << p << ")\n";

    *p += 8;
    cout << "*p = " << *p << endl;

    delete p;                          // memory wapas
    p = nullptr;                       // dangling se bachao

    delete p;                          // nullptr delete → safe
    cout << "cleanup done\n";
    return 0;
}

/*
 *  Output:
 *        *p = 42  (address 0x1e6b2e115d0)
 *        *p = 50
 *        cleanup done
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.2 : Dynamic array → size runtime par                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int n;
    cout << "Kitne numbers? ";
    cin >> n;
    if (n <= 0) n = 5;

    int* arr = new int[n]();           // () → sab 0
    for (int i = 0; i < n; ++i) arr[i] = (i + 1) * 10;

    cout << "\nArray: ";
    for (int i = 0; i < n; ++i) cout << arr[i] << " ";
    cout << endl;

    delete[] arr;                      // ⚠ [] zaroori
    arr = nullptr;
    return 0;
}

/*
 *  Output:
 *        Kitne numbers? 7
 *        Array: 10 20 30 40 50 60 70
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.3 : Dynamic 2D array                                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

int main() {

    int rows = 3, cols = 4;

    // Tarika 1: pointer of pointers (har row alag)
    int** m = new int*[rows];
    for (int i = 0; i < rows; ++i)
        m[i] = new int[cols]();

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            m[i][j] = i * cols + j;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) cout << m[i][j] << "\t";
        cout << endl;
    }

    // Free bhi ulte order mein
    for (int i = 0; i < rows; ++i) delete[] m[i];
    delete[] m;

    // ✔ Tarika 2 (modern): vector of vector → koi delete nahi
    vector<vector<int>> v(rows, vector<int>(cols, 7));
    cout << "vector 2D: v[2][3] = " << v[2][3] << endl;

    return 0;
}

/*
 *  Output:
 *        0       1       2       3
 *        4       5       6       7
 *        8       9       10      11
 *        vector 2D: v[2][3] = 7
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.4 : new object → constructor / destructor                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

class Box {
    string name;
public:
    Box(string n) : name(n) { cout << "  Constructor: " << name << endl; }
    ~Box()                  { cout << "  Destructor : " << name << endl; }
};

int main() {

    cout << "Stack object:\n";
    {
        Box s("stackBox");           // scope khatam → auto destroy
    }

    cout << "Heap object:\n";
    Box* h = new Box("heapBox");
    cout << "  (scope ke baad bhi zinda)\n";
    delete h;                        // destructor yahan

    cout << "Heap array:\n";
    Box* many = new Box[2]{string("arr0"), string("arr1")};
    delete[] many;                   // har element ka destructor

    return 0;
}

/*
 *  Output:
 *        Stack object:
 *          Constructor: stackBox
 *          Destructor : stackBox
 *        Heap object:
 *          Constructor: heapBox
 *          (scope ke baad bhi zinda)
 *          Destructor : heapBox
 *        Heap array:
 *          Constructor: arr0
 *          Constructor: arr1
 *          Destructor : arr1      ← ulte order mein
 *          Destructor : arr0
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.5 : Memory leak dikhana + RAII se fix                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int liveAllocations = 0;

// ✘ Leak: early return par delete chhoot gaya
void leaky(bool fail) {
    int* data = new int[100];
    ++liveAllocations;
    if (fail) return;                // ← delete kabhi nahi hoga!
    delete[] data;
    --liveAllocations;
}

// ✔ RAII wrapper: destructor hamesha chalta hai
class IntBuffer {
    int* p;
public:
    explicit IntBuffer(int n) : p(new int[n]) { ++liveAllocations; }
    ~IntBuffer() { delete[] p; --liveAllocations; }
    IntBuffer(const IntBuffer&) = delete;            // copy band
    IntBuffer& operator=(const IntBuffer&) = delete;
    int& operator[](int i) { return p[i]; }
};

void safe(bool fail) {
    IntBuffer buf(100);
    buf[0] = 1;
    if (fail) return;                // destructor phir bhi chalega
}

int main() {
    leaky(true);
    cout << "leaky ke baad live allocations : " << liveAllocations
         << "  ← LEAK\n";

    liveAllocations = 0;
    safe(true);
    cout << "safe  ke baad live allocations : " << liveAllocations
         << "  ✔\n";
    return 0;
}

/*
 *  Output:
 *        leaky ke baad live allocations : 1  ← LEAK
 *        safe  ke baad live allocations : 0  ✔
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.6 : bad_alloc  &  nothrow                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <new>
#include <cstddef>
using namespace std;

int main() {

    // Bahut badi memory → fail
    size_t huge = static_cast<size_t>(-1) / 2;

    try {
        char* p = new char[huge];
        delete[] p;
    } catch (const bad_alloc& e) {
        cout << "bad_alloc pakda: " << e.what() << endl;
    }

    char* q = new (nothrow) char[huge];   // throw nahi karega
    if (!q) cout << "nothrow → nullptr mila" << endl;
    delete[] q;

    return 0;
}

/*
 *  Output:
 *        bad_alloc pakda: std::bad_alloc
 *        nothrow → nullptr mila
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 28.7 : Stack vs heap lifetime + stack overflow                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int* makeOnHeap() {
    int* p = new int(7);             // function ke baad bhi zinda
    return p;
}

int depth = 0;
void recurse() {                     // har call stack frame leta hai
    ++depth;
    if (depth < 10000) recurse();    // limit → crash se bachne ko
}

int main() {

    int* p = makeOnHeap();
    cout << "heap value after function : " << *p << endl;
    delete p;

    recurse();
    cout << "recursion depth           : " << depth << endl;

    // ⚠ Bahut bada local array → stack overflow ho sakta hai:
    //   int big[10'000'000];   ✘ (40 MB stack par)
    // ✔ Heap / vector use karo:
    int* big = new int[10'000'000];
    big[0] = 1;
    cout << "40 MB heap par allocate hua\n";
    delete[] big;

    return 0;
}

/*
 *  Output:
 *        heap value after function : 7
 *        recursion depth           : 10000
 *        40 MB heap par allocate hua
 */
