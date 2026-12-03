/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  MULTITHREADING  (thread, mutex, locks)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Process vs Thread
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition — PROCESS: a running program. It has its own memory.
 *  ✔ Definition — THREAD: one line of work INSIDE a process. A process
 *    can have many threads running at the same time.
 *  ✔ Socho ek restaurant: restaurant = process, har chef = thread.
 *    Saare chef ek hi kitchen (memory) share karte hain → kaam tez,
 *    par do chef ek hi bartan pakdein to jhagda (race condition).
 *
 *        PROCESS (one running program)
 *        ┌────────────────────────────────────────────────┐
 *        │  SHARED by all threads: heap, globals, code    │
 *        │                                                │
 *        │  ┌──────────┐  ┌──────────┐  ┌──────────┐      │
 *        │  │ thread 1 │  │ thread 2 │  │ thread 3 │      │
 *        │  │ own stack│  │ own stack│  │ own stack│      │
 *        │  └──────────┘  └──────────┘  └──────────┘      │
 *        └────────────────────────────────────────────────┘
 *
 *        1 thread :  A A A A B B B B C C C C     (one after another)
 *        3 threads:  A A A A                     (at the same time,
 *                    B B B B                      on a multi-core CPU)
 *                    C C C C
 *
 *  ✔ Why threads? use all CPU cores, keep a UI responsive while work
 *    happens, do many slow things (network, files) together
 *
 *  Compile:   g++ -std=c++20 -pthread file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  std::thread  —  start a new thread  (<thread>)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: std::thread starts running a function in a NEW
 *    thread, side by side with the current one.
 *
 *  Syntax:
 *        std::thread t(function, arg1, arg2);   // starts RIGHT NOW
 *        std::thread t2([] { ... });            // a lambda works too
 *
 *        t.join();      // WAIT here until t has finished
 *        t.detach();    // let it run alone in the background (rare)
 *
 *        main thread ──────┬──────────────── t.join() ──── continues
 *                          │ start t              ▲
 *        thread t          └──── work ... work ───┘ finished
 *
 *  ⚠ Every std::thread MUST be joined or detached before it is
 *    destroyed — otherwise std::terminate() → the program crashes.
 *  ✔ std::jthread (C++20) joins by itself in its destructor ✔ (46.8)
 *  ✔ Arguments are COPIED into the thread. For a reference use
 *    std::ref(x) (PROGRAM 46.2)
 *
 *   USEFUL FUNCTION                         EASY MEANING
 *   ──────────────────────────────────────  ──────────────────────────
 *   std::this_thread::get_id()              ID of the current thread
 *   std::this_thread::sleep_for(100ms)      pause this thread
 *   std::this_thread::yield()               let another thread run
 *   std::thread::hardware_concurrency()     number of CPU cores
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  RACE CONDITION  —  the biggest danger                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a DATA RACE happens when 2+ threads use the same
 *    variable at the same time, at least one of them WRITES, and
 *    nothing keeps them in order. Result = UNDEFINED BEHAVIOUR.
 *
 *  ✔ Why? counter++ looks like one step, but it is actually THREE:
 *        1. read the value from memory
 *        2. add 1
 *        3. write it back
 *
 *        counter = 5
 *        Thread A                     Thread B
 *        ─────────────────────        ─────────────────────
 *        read 5
 *                                     read 5      ← A ne abhi likha nahi
 *        add 1 → 6
 *                                     add 1 → 6
 *        write 6
 *                                     write 6
 *        counter = 6        ✘ two increments, but it should be 7!
 *
 *  ✔ Isliye 4 threads × 100000 baar ++ karo to 400000 nahi aata,
 *    har run me alag kam number aata hai (PROGRAM 46.3)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  MUTEX  &  LOCKS  —  one at a time  (<mutex>)                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a MUTEX ("mutual exclusion") is a lock that only ONE
 *    thread can hold at a time. Others who want it must WAIT.
 *  ✔ Socho bathroom ki chaabi: jiske paas chaabi hai wahi andar jaayega,
 *    baaki bahar line me rukenge. Kaam khatam → chaabi wapas.
 *
 *        Thread A ──► [ lock ] ── ++counter ── [ unlock ] ──►
 *        Thread B ──► waits.......................► [ lock ] ── ++ ──►
 *                     ▲ the "critical section" runs by ONE thread only
 *
 *  Syntax:
 *        std::mutex m;
 *
 *        {
 *            std::lock_guard<std::mutex> lock(m);   // lock here
 *            ++counter;                             // safe zone
 *        }                                          // auto unlock here
 *
 *   TOOL                    EASY MEANING
 *   ──────────────────────  ──────────────────────────────────────────
 *   std::mutex              the lock itself
 *   std::lock_guard         locks now, unlocks at the end of the scope
 *                           (RAII — simplest, use this by default ✔)
 *   std::unique_lock        like lock_guard, but you can unlock / lock
 *                           again by hand; needed for condition_variable
 *   std::scoped_lock        locks SEVERAL mutexes together, without
 *                           deadlock (C++17) ✔
 *   std::shared_mutex       many READERS together, OR one WRITER (C++17)
 *   std::recursive_mutex    the same thread may lock it again
 *
 *  ⚠ Don't call m.lock() ... m.unlock() by hand: if an exception is
 *    thrown in between, unlock never happens → everyone waits forever.
 *    Always use an RAII lock (lock_guard / unique_lock / scoped_lock).
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  DEADLOCK  —  everyone waits forever                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a DEADLOCK is when two (or more) threads each hold a
 *    lock the other one needs, so both wait forever.
 *
 *        Thread A                         Thread B
 *        holds m1 ──── wants m2 ───►  ◄─── wants m1 ──── holds m2
 *                   (waits for B)        (waits for A)
 *                       → nobody can move → program hangs
 *
 *  ✔ Jaise do log ek patli gali me aamne-saamne — dono kehte "pehle tum
 *    hato", koi nahi hatta.
 *
 *  How to avoid:
 *  ✔ always lock mutexes in the SAME ORDER everywhere
 *  ✔ std::scoped_lock lock(m1, m2); → it picks a safe way by itself
 *  ✔ hold a lock for as SHORT a time as possible
 *  ✔ don't call unknown functions while holding a lock
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  WHICH TOOL WHEN?                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Threads share data?
 *          ├─ no (each writes its own slot) ........ no lock needed (46.8)
 *          ├─ a single number / flag ............... std::atomic (file 47)
 *          ├─ a bigger object ...................... mutex + lock_guard
 *          ├─ two objects at once .................. scoped_lock
 *          ├─ many reads, few writes ............... shared_mutex
 *          └─ "wait until something happens" ....... condition_variable
 *                                                    (file 47)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.1 : create threads + join                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
using namespace std;

void task(const string& name, int times) {
    for (int i = 1; i <= times; ++i) {
        cout << name + " step " + to_string(i) + "\n";   // ONE << so lines
        this_thread::sleep_for(chrono::milliseconds(10)); // don't mix
    }
}

int main() {

    cout << "cores = " << thread::hardware_concurrency() << endl;

    thread t1(task, "A", 3);               // function + its arguments
    thread t2([] { task("B", 2); });       // or a lambda

    t1.join();                             // wait for t1
    t2.join();                             // wait for t2

    cout << "both threads finished" << endl;
    return 0;
}
// Output (the order of A / B lines can change on every run):
//   cores = 8
//   A step 1
//   B step 1
//   A step 2
//   B step 2
//   A step 3
//   both threads finished
// ✔ Threads kab chalenge yeh OS decide karta hai → order fix nahi


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.2 : arguments -> copy vs std::ref                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <functional>
#include <iostream>
#include <thread>
using namespace std;

void addTen(int& x) { x += 10; }

int main() {

    int value = 5;
    // thread t(addTen, value);        ✘ compile error: thread COPIES
    //                                    value, a copy can't bind to int&
    thread t(addTen, ref(value));      // ✔ std::ref → pass a reference
    t.join();
    cout << "value = " << value << endl;     // value = 15

    int total = 0;                     // a lambda can capture by reference
    thread t2([&total] { for (int i = 1; i <= 100; ++i) total += i; });
    t2.join();
    cout << "total = " << total << endl;     // total = 5050
    return 0;
}
// ⚠ With references, make sure the variable LIVES longer than the
//   thread (here: join() before main ends ✔)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.3 : a race condition (wrong on purpose)                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <vector>
using namespace std;

int counter = 0;                        // shared, NOT protected

void increment() {
    for (int i = 0; i < 100000; ++i) ++counter;     // ✘ data race
}

int main() {
    vector<thread> threads;
    for (int i = 0; i < 4; ++i) threads.emplace_back(increment);
    for (auto& t : threads) t.join();

    cout << "Expected : 400000" << endl;
    cout << "Got      : " << counter << endl;
    return 0;
}
// Output (random — different on every run):
//   Expected : 400000
//   Got      : 213457
// ✔ This is UNDEFINED BEHAVIOUR. Kabhi kabhi 400000 bhi aa sakta hai —
//   isliye race bugs pakadna mushkil hai. Fix → next program


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.4 : fix it with mutex + lock_guard                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

int   counter = 0;
mutex m;                                // the "key" for counter

void increment() {
    for (int i = 0; i < 100000; ++i) {
        lock_guard<mutex> lock(m);      // locked from here ...
        ++counter;
    }                                   // ... unlocked here (automatic)
}

int main() {
    vector<thread> threads;
    for (int i = 0; i < 4; ++i) threads.emplace_back(increment);
    for (auto& t : threads) t.join();

    cout << "counter = " << counter << endl;     // counter = 400000
    return 0;
}
// ✔ Ab hamesha sahi answer. Par lock lena-chhodna ka bhi cost hai.
//   Ek simple number ke liye std::atomic<int> aur tez hai (file 47)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.5 : unique_lock -> unlock early, lock again                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <mutex>
#include <string>
#include <thread>
using namespace std;

mutex  m;
string sharedLog;

void worker(int id) {
    unique_lock<mutex> lock(m);              // locked
    sharedLog += "[" + to_string(id) + "]";
    lock.unlock();                           // free it early

    volatile long long x = 0;                // slow work OUTSIDE the lock
    for (int i = 0; i < 1000; ++i) x = x + i;   // → others don't wait

    lock.lock();                             // lock again
    sharedLog += "(" + to_string(id) + ")";
}                                            // auto unlock

int main() {
    thread a(worker, 1), b(worker, 2);
    a.join(); b.join();
    cout << sharedLog << endl;
    return 0;
}
// Output (order can change):
//   [1](1)[2](2)        or e.g.  [1][2](1)(2)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.6 : avoid deadlock -> scoped_lock                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <mutex>
#include <thread>
using namespace std;

struct Account {
    int   balance;
    mutex m;
};

// ✘ If each thread first locked its own "from" and then "to":
//     thread 1: transfer(a, b)  → holds a.m, wants b.m
//     thread 2: transfer(b, a)  → holds b.m, wants a.m   → DEADLOCK
// ✔ scoped_lock locks BOTH together in a safe way
void transfer(Account& from, Account& to, int amount) {
    scoped_lock lock(from.m, to.m);
    from.balance -= amount;
    to.balance   += amount;
}

int main() {
    Account a{1000, {}}, b{1000, {}};

    thread t1([&] { for (int i = 0; i < 1000; ++i) transfer(a, b, 1); });
    thread t2([&] { for (int i = 0; i < 1000; ++i) transfer(b, a, 1); });
    t1.join(); t2.join();

    cout << "a = " << a.balance << ", b = " << b.balance
         << ", total = " << a.balance + b.balance << endl;
    return 0;
}
// a = 1000, b = 1000, total = 2000


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.7 : shared_mutex -> many readers, one writer                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>
using namespace std;

class Cache {
    map<string, int>     data;
    mutable shared_mutex m;
public:
    int get(const string& k) const {
        shared_lock lock(m);                 // readers: many together
        auto it = data.find(k);
        return it == data.end() ? -1 : it->second;
    }
    void set(const string& k, int v) {
        unique_lock lock(m);                 // writer: alone
        data[k] = v;
    }
};

int main() {
    Cache c;
    c.set("x", 1);

    vector<thread> readers;
    for (int i = 0; i < 4; ++i)
        readers.emplace_back([&c] {
            for (int j = 0; j < 1000; ++j) (void)c.get("x");
        });
    thread writer([&c] { for (int j = 0; j < 100; ++j) c.set("x", j); });

    for (auto& t : readers) t.join();
    writer.join();
    cout << "final x = " << c.get("x") << endl;     // final x = 99
    return 0;
}
// ✔ Library jaisa: padhne wale bahut log ek saath andar, par jab koi
//   kitaab badal raha ho (writer) tab sirf woh akela


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.8 : jthread (C++20) + parallel sum                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstddef>
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>
using namespace std;

int main() {

    vector<long long> data(1'000'000);
    iota(data.begin(), data.end(), 1);           // 1, 2, ..., 1000000

    const int N = 4;
    vector<long long> partial(N, 0);             // one slot per thread
    size_t chunk = data.size() / N;
    {
        vector<jthread> workers;                 // jthread: joins itself
        for (int i = 0; i < N; ++i) {
            workers.emplace_back([&, i] {
                auto begin = data.begin() + i * chunk;
                auto end   = (i == N - 1) ? data.end() : begin + chunk;
                partial[i] = accumulate(begin, end, 0LL);  // OWN slot
            });
        }
    }                                            // all joined here

    long long total = accumulate(partial.begin(), partial.end(), 0LL);
    cout << "parallel sum = " << total << endl;  // 500000500000
    return 0;
}
/*
 *        data:   [ 1 ... 250000 | ... 500000 | ... 750000 | ... 1000000 ]
 *                   thread 0      thread 1     thread 2     thread 3
 *                      ▼             ▼            ▼            ▼
 *        partial: [   p0     ,      p1     ,     p2     ,     p3     ]
 *                                     ▼
 *                         total = p0 + p1 + p2 + p3
 *
 *  ✔ Each thread writes ONLY its own slot → nothing shared is written
 *    → no lock needed. Best multithreading = kam se kam sharing.
 */
