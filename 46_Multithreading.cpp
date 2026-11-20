/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  MULTITHREADING  (thread, mutex, locks)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Thread kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Process = chalta hua program (apni memory)
 *  ✔ Thread  = process ke andar ek "kaam ki line"
 *  ✔ Ek process mein KAI threads → ek saath kai kaam
 *    (multi-core CPU par sach mein parallel)
 *  ✔ Saare threads SAME memory share karte hain → fast,
 *    lekin khatarnak (race condition)
 *
 *        Process
 *        ┌──────────────────────────────────────┐
 *        │  shared: heap, globals               │
 *        │  ┌────────┐ ┌────────┐ ┌────────┐    │
 *        │  │thread 1│ │thread 2│ │thread 3│    │
 *        │  │ stack  │ │ stack  │ │ stack  │    │
 *        │  └────────┘ └────────┘ └────────┘    │
 *        └──────────────────────────────────────┘
 *
 *  Compile:  g++ -std=c++20 -pthread file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  std::thread  (<thread>)                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::thread t(function, arg1, arg2);
 *        t.join();       // khatam hone ka INTZAAR karo
 *        t.detach();     // background mein chhod do (rare)
 *
 *  ⚠ Thread destroy hone se pehle join() ya detach() ZAROORI,
 *    warna std::terminate() → crash
 *  ✔ Arguments COPY hote hain. Reference chahiye → std::ref(x)
 *  ✔ std::jthread (C++20) → destructor mein khud join ✔
 *
 *   FUNCTION                              KAAM
 *   ────────────────────────────────────  ──────────────────────
 *   std::this_thread::get_id()            current thread ki ID
 *   std::this_thread::sleep_for(100ms)    rukna
 *   std::this_thread::yield()             CPU dusre ko do
 *   std::thread::hardware_concurrency()   kitne cores
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  RACE CONDITION                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        counter++   asal mein 3 kaam hain:
 *          1. memory se padho   2. +1 karo   3. wapas likho
 *
 *        Thread A: padha 5          Thread B: padha 5
 *        Thread A: likha 6          Thread B: likha 6   ← 7 hona tha!
 *
 *  ✔ Data race = 2+ threads same data, kam se kam ek likh raha,
 *    koi sync nahi → UNDEFINED BEHAVIOUR
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  MUTEX  &  LOCKS  (<mutex>)                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Mutex = ek chaabi. Jiske paas chaabi, wahi andar jaayega
 *
 *   TOOL                    KAAM
 *   ──────────────────────  ─────────────────────────────────────
 *   std::mutex              basic lock / unlock
 *   std::lock_guard         RAII: scope mein lock, bahar unlock ✔
 *   std::unique_lock        lock_guard + manual unlock, defer,
 *                           condition_variable ke saath
 *   std::scoped_lock        kai mutex ek saath (deadlock-free)
 *                           C++17 ✔
 *   std::shared_mutex       kai readers YA ek writer (C++17)
 *   std::recursive_mutex    same thread dobara lock kar sake
 *
 *  ⚠ m.lock() ... m.unlock() manually mat karo → exception par
 *    unlock chhoot jaayega. Hamesha RAII lock use karo.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  DEADLOCK                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        Thread A: lock(m1) → lock(m2) ... wait
 *        Thread B: lock(m2) → lock(m1) ... wait   → dono atke!
 *
 *  Bachav:
 *  ✔ Hamesha SAME ORDER mein lock karo
 *  ✔ std::scoped_lock(m1, m2) → khud safe order
 *  ✔ Lock ke andar kam se kam kaam, dusre functions call mat karo
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.1 : Thread banana + join                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

void task(const string& name, int times) {
    for (int i = 1; i <= times; ++i) {
        cout << name + " step " + to_string(i) + "\n";   // ek hi <<
        this_thread::sleep_for(chrono::milliseconds(10));
    }
}

int main() {

    cout << "cores = " << thread::hardware_concurrency() << endl;

    thread t1(task, "A", 3);               // function + args
    thread t2([] { task("B", 2); });       // lambda

    t1.join();                             // intzaar
    t2.join();

    cout << "dono threads khatam ✔" << endl;
    return 0;
}

/*
 *  Output (order har baar alag ho sakta hai):
 *        cores = 8
 *        A step 1
 *        B step 1
 *        A step 2
 *        B step 2
 *        A step 3
 *        dono threads khatam ✔
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.2 : Arguments → copy vs std::ref                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <functional>
using namespace std;

void addTen(int& x) { x += 10; }

int main() {

    int value = 5;

    // thread t(addTen, value);    ✘ compile error: copy ko int& mein
    thread t(addTen, ref(value));  // ✔ reference bhejo
    t.join();
    cout << "value = " << value << endl;

    // Lambda capture by reference
    int total = 0;
    thread t2([&total] { for (int i = 1; i <= 100; ++i) total += i; });
    t2.join();
    cout << "total = " << total << endl;
    return 0;
}

/*
 *  Output:
 *        value = 15
 *        total = 5050
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.3 : Race condition dikhana                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <vector>
using namespace std;

int counter = 0;                        // shared, koi protection nahi

void increment() {
    for (int i = 0; i < 100000; ++i) ++counter;     // ✘ data race
}

int main() {
    vector<thread> threads;
    for (int i = 0; i < 4; ++i) threads.emplace_back(increment);
    for (auto& t : threads) t.join();

    cout << "Expected : 400000" << endl;
    cout << "Got      : " << counter << "  ← har run mein alag!\n";
    return 0;
}

/*
 *  Output (galat aur random):
 *        Expected : 400000
 *        Got      : 213457  ← har run mein alag!
 *
 *  ✔ Ye UNDEFINED BEHAVIOUR hai → fix agle program mein
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.4 : mutex + lock_guard se fix                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
using namespace std;

int counter = 0;
mutex m;

void increment() {
    for (int i = 0; i < 100000; ++i) {
        lock_guard<mutex> lock(m);      // scope mein locked
        ++counter;
    }                                   // yahan auto unlock
}

int main() {
    vector<thread> threads;
    for (int i = 0; i < 4; ++i) threads.emplace_back(increment);
    for (auto& t : threads) t.join();

    cout << "counter = " << counter << "  ✔ hamesha sahi\n";
    return 0;
}

/*
 *  Output:
 *        counter = 400000  ✔ hamesha sahi
 *
 *  ✔ Simple counter ke liye std::atomic<int> aur tez (23.1)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.5 : unique_lock (manual unlock, defer)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <mutex>
#include <string>
using namespace std;

mutex m;
string sharedLog;

void worker(int id) {
    unique_lock<mutex> lock(m);              // lock
    sharedLog += "[" + to_string(id) + "]";
    lock.unlock();                           // jaldi chhodo

    // lambi calculation lock ke BAHAR → dusre threads ruke nahi
    volatile long long x = 0;
    for (int i = 0; i < 1000; ++i) x = x + i;

    lock.lock();                             // phir se
    sharedLog += "(" + to_string(id) + ")";
}

int main() {
    thread a(worker, 1), b(worker, 2);
    a.join(); b.join();
    cout << sharedLog << endl;
    return 0;
}

/*
 *  Output (order alag ho sakta hai):
 *        [1](1)[2](2)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.6 : Deadlock se bachav → scoped_lock                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

struct Account {
    int balance;
    mutex m;
};

// ✘ Agar thread 1: transfer(a, b) aur thread 2: transfer(b, a)
//   dono pehle apna "from" lock karein → DEADLOCK
// ✔ scoped_lock dono ko safe order mein ek saath lock karta hai
void transfer(Account& from, Account& to, int amt) {
    scoped_lock lock(from.m, to.m);
    from.balance -= amt;
    to.balance   += amt;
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

/*
 *  Output:
 *        a = 1000, b = 1000, total = 2000
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.7 : shared_mutex → kai readers, ek writer                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <shared_mutex>
#include <mutex>
#include <vector>
#include <map>
#include <string>
using namespace std;

class Cache {
    map<string, int> data;
    mutable shared_mutex m;
public:
    int get(const string& k) const {
        shared_lock lock(m);                 // readers ek saath
        auto it = data.find(k);
        return it == data.end() ? -1 : it->second;
    }
    void set(const string& k, int v) {
        unique_lock lock(m);                 // writer akela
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
    cout << "final x = " << c.get("x") << endl;
    return 0;
}

/*
 *  Output:
 *        final x = 99
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 46.8 : jthread (C++20) + parallel sum                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <vector>
#include <numeric>
using namespace std;

int main() {

    vector<long long> data(1'000'000);
    iota(data.begin(), data.end(), 1);           // 1..1000000

    const int N = 4;
    vector<long long> partial(N, 0);
    size_t chunk = data.size() / N;
    {
        vector<jthread> workers;                 // auto join ✔
        for (int i = 0; i < N; ++i) {
            workers.emplace_back([&, i] {
                auto begin = data.begin() + i * chunk;
                auto end   = (i == N - 1) ? data.end() : begin + chunk;
                partial[i] = accumulate(begin, end, 0LL);  // apna slot
            });
        }
    }                                            // yahan sab join

    long long total = accumulate(partial.begin(), partial.end(), 0LL);
    cout << "parallel sum = " << total << endl;
    return 0;
}

/*
 *  Output:
 *        parallel sum = 500000500000
 *
 *  ✔ Har thread apne alag slot (partial[i]) mein likhta hai →
 *    koi shared write nahi → lock ki zaroorat nahi
 */
