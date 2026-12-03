/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║         CONCURRENCY  (condition_variable, atomic, future, async)          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is concurrency?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: CONCURRENCY means several tasks are in progress at the
 *    same time and they have to WORK TOGETHER safely (share data, wait
 *    for each other, send results).
 *  ✔ File 46 me threads banaye aur mutex se data bachaya. Is file me
 *    seekhenge threads aapas me BAAT kaise karte hain:
 *        - "ruko, jab data aaye tab jagaunga"  → condition_variable
 *        - "chhota number, bina lock ke"       → atomic
 *        - "kaam karke result wapas do"        → future / async
 *
 *   TOOL                   EASY MEANING
 *   ─────────────────────  ──────────────────────────────────────────────
 *   condition_variable     put a thread to SLEEP until another thread
 *                          wakes it with a signal
 *   atomic<T>              a variable that is safe to change from many
 *                          threads WITHOUT a mutex
 *   future / promise       a "box" that will hold a result LATER
 *   async                  run a function in the background, get a
 *                          future for its result
 *   latch / barrier        all threads wait at one point (C++20)
 *   counting_semaphore     allow at most N threads in at once (C++20)
 *   stop_token             politely ask a jthread to stop (C++20)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  condition_variable  —  sleep until a signal                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a condition_variable lets a thread SLEEP (using no
 *    CPU) until another thread says "wake up, your condition is true".
 *
 *  ✔ Without it: while (!ready) {}  → "busy wait": the thread keeps
 *    checking millions of times per second and burns CPU for nothing.
 *  ✔ Jaise doctor ke clinic me: baar baar andar jhaankne ke bajaye
 *    baith jao — naam pukaara jaayega (notify) tab uthna.
 *
 *        CONSUMER (waits)                    PRODUCER (signals)
 *        ─────────────────────────           ──────────────────────────
 *        lock m
 *        cv.wait(lock, ready?) ── sleeps ─┐
 *          (m is released while           │   lock m, ready = true,
 *           sleeping)                     │   unlock m
 *                                         └── cv.notify_one()
 *        wakes up, m locked again ◄─────────
 *        uses the data
 *
 *  Syntax:
 *        std::mutex m;
 *        std::condition_variable cv;
 *        bool ready = false;
 *
 *        // waiting thread
 *        std::unique_lock<std::mutex> lk(m);
 *        cv.wait(lk, [] { return ready; });   // sleep until ready
 *
 *        // signalling thread
 *        { std::lock_guard<std::mutex> g(m); ready = true; }
 *        cv.notify_one();                     // or notify_all()
 *
 *  ⚠ ALWAYS wait WITH a condition (the lambda). A thread can sometimes
 *    wake up without any notify ("spurious wakeup") — the condition
 *    makes it check again and go back to sleep.
 *  ✔ wait() needs unique_lock (not lock_guard), because it must
 *    unlock and lock again by itself.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  std::atomic<T>  —  safe without a lock                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: an ATOMIC operation happens in ONE unbreakable step —
 *    no other thread can see it "half done".
 *  ✔ Yaad hai counter++ ke 3 steps (read, add, write) beech me toot
 *    jaate the? atomic<int> me CPU teeno ek hi jhatke me karta hai.
 *
 *  Syntax:
 *        #include <atomic>
 *        std::atomic<int> count{0};
 *
 *        count++;                    // safe ++
 *        count.fetch_add(5);         // += 5, returns the OLD value
 *        int v = count.load();       // read
 *        count.store(10);            // write
 *        count.compare_exchange_strong(expected, desired);
 *            // "if count == expected, set it to desired" (one step)
 *
 *   atomic                              mutex
 *   ──────────────────────────────────  ──────────────────────────────
 *   ONE small variable (int, bool, ptr)  any amount of data / code
 *   very fast (one CPU instruction)      slower (threads may sleep)
 *   counters, flags                      updating several things
 *                                        together
 *
 *  ✔ Memory order (advanced): relaxed, acquire, release, seq_cst.
 *    The default seq_cst is the safest → use it unless you are sure.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  future / promise / async  —  get a RESULT back                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition — FUTURE: an object that will hold a value LATER.
 *    future.get() waits until the value is ready, then gives it.
 *  ✔ Definition — PROMISE: the other end — the thread that computes
 *    the value puts it in with set_value().
 *  ✔ Jaise online order: promise = dukaan (maal bhejegi), future =
 *    tumhari tracking receipt. get() = darwaaze par ruk kar parcel lena.
 *
 *        PROMISE (producer)                FUTURE (consumer)
 *        ┌──────────────────┐              ┌──────────────────┐
 *        │ set_value(42)    │ ════════════►│ get()  → 42      │
 *        │ set_exception(e) │  shared box  │ (waits if empty) │
 *        └──────────────────┘              └──────────────────┘
 *
 *  ✔ std::async = the easy way: it starts the function AND gives you
 *    its future. No thread, no promise to manage by hand.
 *
 *  Syntax:
 *        #include <future>
 *        std::future<int> f = std::async(std::launch::async, compute, 10);
 *        // ... do other work meanwhile ...
 *        int r = f.get();            // wait for and take the result
 *
 *  ✔ If the function THROWS, f.get() re-throws that exception in the
 *    waiting thread (PROGRAM 47.5) ✔
 *  ⚠ get() can be called only ONCE. Need it in many places →
 *    std::shared_future
 *
 *   LAUNCH POLICY          EASY MEANING
 *   ─────────────────────  ──────────────────────────────────────────
 *   launch::async          start NOW on a new thread
 *   launch::deferred       don't start; run it inside get() (lazy)
 *   (nothing given)        the library chooses
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  C++20 HELPERS  —  latch, barrier, semaphore, stop_token             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TOOL                  EASY MEANING                     PICTURE
 *   ────────────────────  ───────────────────────────────  ──────────────
 *   latch(n)              a countdown; threads wait until  3 → 2 → 1 → 0
 *                         it reaches 0. Used ONCE.         → all go!
 *   barrier(n)            like latch, but REUSABLE for     meet, go,
 *                         every round                      meet, go ...
 *   counting_semaphore    N "tokens"; acquire() takes one, parking with
 *                         release() gives it back          N spaces
 *   stop_token            a "please stop" flag a jthread   cancel button
 *                         can check
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  QUICK TABLE  —  what to use when                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                              USE
 *   ─────────────────────────────────────  ─────────────────────────────
 *   a simple counter / flag                atomic
 *   several variables changed together     mutex + lock_guard (file 46)
 *   "wait until data arrives"              condition_variable
 *   result of a background calculation     async + future
 *   N threads must meet at one point       latch / barrier
 *   at most N users of a resource          counting_semaphore
 *   cancel a running thread                jthread + stop_token
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.1 : condition_variable -> wait for a signal                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
using namespace std;

mutex m;
condition_variable cv;
bool dataReady  = false;
int  sharedData = 0;

void consumer() {
    unique_lock<mutex> lk(m);
    cout << "consumer: waiting for data..." << endl;
    cv.wait(lk, [] { return dataReady; });     // sleep until true
    cout << "consumer: got data = " << sharedData << endl;
}

void producer() {
    this_thread::sleep_for(chrono::milliseconds(100));   // some work
    {
        lock_guard<mutex> g(m);
        sharedData = 42;
        dataReady  = true;
    }
    cout << "producer: data ready, notify!" << endl;
    cv.notify_one();                           // wake the consumer
}

int main() {
    thread c(consumer), p(producer);
    c.join(); p.join();
    return 0;
}
// Output:
//   consumer: waiting for data...
//   producer: data ready, notify!
//   consumer: got data = 42


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.2 : a thread-safe producer-consumer queue                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <utility>
using namespace std;

template <typename T>
class SafeQueue {
    queue<T> q;
    mutex m;
    condition_variable cv;
    bool closed = false;
public:
    void push(T v) {
        { lock_guard g(m); q.push(move(v)); }
        cv.notify_one();                       // "a job is here"
    }
    void close() {
        { lock_guard g(m); closed = true; }
        cv.notify_all();                       // "no more jobs"
    }
    optional<T> pop() {                        // empty + closed → nullopt
        unique_lock lk(m);
        cv.wait(lk, [this] { return !q.empty() || closed; });
        if (q.empty()) return nullopt;
        T v = move(q.front()); q.pop();
        return v;
    }
};

int main() {
    SafeQueue<int> jobs;
    int processed = 0;

    thread worker([&] {
        while (auto job = jobs.pop())          // stops on nullopt
            processed += *job;
    });

    for (int i = 1; i <= 10; ++i) jobs.push(i);
    jobs.close();
    worker.join();

    cout << "processed sum = " << processed << endl;   // 55
    return 0;
}
/*
 *        main (producer)      SafeQueue          worker (consumer)
 *        push(1..10) ───►  [1][2][3]...[10]  ───► pop() → add
 *        close()     ───►  closed = true     ───► pop() → nullopt → stop
 *
 *  ✔ Yahi pattern real life me: web server (requests), logger, game
 *    engine (tasks) — sab ek "job queue" use karte hain
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.3 : std::atomic -> a counter without a lock                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <atomic>
#include <iostream>
#include <thread>
#include <vector>
using namespace std;

atomic<int> counter{0};

int main() {

    vector<thread> ts;
    for (int i = 0; i < 4; ++i)
        ts.emplace_back([] {
            for (int j = 0; j < 100000; ++j) counter++;     // safe ✔
        });
    for (auto& t : ts) t.join();
    cout << "counter      = " << counter.load() << endl;   // 400000

    counter.fetch_add(10);
    cout << "fetch_add 10 = " << counter << endl;          // 400010

    int expected = 400010;           // "if it is 400010, make it 0"
    bool ok = counter.compare_exchange_strong(expected, 0);
    cout << boolalpha << "CAS success  = " << ok
         << ", now = " << counter << endl;     // CAS success = true, now = 0

    cout << "lock free?   = " << counter.is_lock_free() << endl;   // true
    return 0;
}
// ✔ File 46 ka race program yahan atomic se bina mutex ke sahi ho gaya


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.4 : std::async + future -> work in the background             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <chrono>
#include <future>
#include <iostream>
#include <thread>
using namespace std;

long long slowSum(int n) {
    this_thread::sleep_for(chrono::milliseconds(200));   // heavy work
    long long s = 0;
    for (int i = 1; i <= n; ++i) s += i;
    return s;
}

int main() {

    auto start = chrono::steady_clock::now();

    future<long long> f1 = async(launch::async, slowSum, 1000);  // both
    future<long long> f2 = async(launch::async, slowSum, 2000);  // start

    cout << "main: doing other work..." << endl;

    long long total = f1.get() + f2.get();       // wait for the results
    auto ms = chrono::duration_cast<chrono::milliseconds>(
                  chrono::steady_clock::now() - start).count();

    cout << "total = " << total << endl;
    cout << "time  = about " << (ms < 350 ? "200" : "400")
         << " ms (they ran in parallel)" << endl;
    return 0;
}
// Output:
//   main: doing other work...
//   total = 2501500
//   time  = about 200 ms (they ran in parallel)
// ✔ 200 + 200 = 400 ms lagne the, par dono SAATH chale → sirf ~200 ms


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.5 : promise / future + passing an exception                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <exception>
#include <future>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>
using namespace std;

void divideTask(promise<double> p, double a, double b) {
    try {
        if (b == 0) throw runtime_error("divide by zero");
        p.set_value(a / b);                      // put the result in
    } catch (...) {
        p.set_exception(current_exception());    // or put the error in
    }
}

int main() {
    for (double b : {4.0, 0.0}) {
        promise<double> p;
        future<double>  f = p.get_future();      // the "receipt"
        thread t(divideTask, move(p), 10.0, b);

        try {
            cout << "10 / " << b << " = " << f.get() << endl;
        } catch (const exception& e) {
            cout << "exception from thread: " << e.what() << endl;
        }
        t.join();
    }
    return 0;
}
// Output:
//   10 / 4 = 2.5
//   10 / 0 = exception from thread: divide by zero
// ✔ Normally ek thread ka exception doosre thread tak nahi pahunchta.
//   promise / future usse safely main thread tak le aate hain.


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.6 : latch + counting_semaphore (C++20)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <atomic>
#include <chrono>
#include <iostream>
#include <latch>
#include <semaphore>
#include <thread>
#include <vector>
using namespace std;

int main() {

    // latch: main waits until all 3 workers say "ready"
    latch ready(3);
    vector<jthread> ws;
    for (int i = 0; i < 3; ++i)
        ws.emplace_back([&ready] { ready.count_down(); });   // 3 → 2 → 1 → 0
    ready.wait();
    cout << "latch: all three workers ready" << endl;

    // semaphore: at most 2 threads "inside" at the same time
    counting_semaphore<2> slots(2);
    atomic<int> inside{0}, maxInside{0};
    vector<jthread> users;
    for (int i = 0; i < 6; ++i)
        users.emplace_back([&] {
            slots.acquire();                     // take a token (or wait)
            int now  = ++inside;
            int prev = maxInside.load();
            while (now > prev &&
                   !maxInside.compare_exchange_weak(prev, now)) {}
            this_thread::sleep_for(chrono::milliseconds(20));
            --inside;
            slots.release();                     // give the token back
        });
    users.clear();                               // jthreads join here
    cout << "semaphore: max inside together = " << maxInside << endl;
    return 0;
}
// Output:
//   latch: all three workers ready
//   semaphore: max inside together = 2
// ✔ Semaphore = parking with 2 spaces: 6 cars aayi, par andar ek time
//   par sirf 2. Ek nikli tab agli andar gayi.


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.7 : jthread + stop_token -> cancel a thread                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <chrono>
#include <iostream>
#include <stop_token>
#include <thread>
using namespace std;

int main() {

    jthread worker([](stop_token st) {           // jthread passes it in
        int ticks = 0;
        while (!st.stop_requested()) {           // "should I stop?"
            ++ticks;
            this_thread::sleep_for(chrono::milliseconds(10));
        }
        cout << "worker: got stop, ticks > 0 ? "
             << (ticks > 0 ? "yes" : "no") << endl;
    });

    this_thread::sleep_for(chrono::milliseconds(60));
    worker.request_stop();                       // press "cancel"
    worker.join();
    cout << "main: done" << endl;
    return 0;
}
// Output:
//   worker: got stop, ticks > 0 ? yes
//   main: done
// ✔ Thread ko zabardasti maarna safe nahi — stop_token se "please ruk
//   jao" bolo, thread khud apna kaam saaf karke rukta hai
