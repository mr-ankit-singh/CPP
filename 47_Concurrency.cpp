/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   CONCURRENCY  (condition_variable, atomic, future, async)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  46 mein threads + mutex dekhe. Ab:
 *  ────────────────────────────────────────────────────────────────────────────
 *   TOOL                   KAAM
 *   ─────────────────────  ──────────────────────────────────────
 *   condition_variable     thread ko "signal" tak sulaao
 *   atomic<T>              lock ke bina safe chhote operations
 *   future / promise       thread se RESULT wapas lao
 *   async                  function background mein, future do
 *   packaged_task          function + future ka jod
 *   latch / barrier        sab threads ek point par milein (C++20)
 *   counting_semaphore     N threads ko ek saath allow (C++20)
 *   stop_token             jthread ko rukne ko bolo (C++20)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  condition_variable  (<condition_variable>)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Busy-wait (while (!ready) {}) CPU jalata hai
 *  ✔ CV → thread so jaata hai jab tak koi notify na kare
 *
 *        std::unique_lock lk(m);
 *        cv.wait(lk, [] { return ready; });   // condition ke saath
 *        ...
 *        { std::lock_guard g(m); ready = true; }
 *        cv.notify_one();    // ya notify_all()
 *
 *  ⚠ Hamesha PREDICATE ke saath wait karo → "spurious wakeup"
 *    (bina notify ke jaag jaana) se bachaav
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  std::atomic<T>  (<atomic>)                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::atomic<int> count{0};
 *        count++;  count.fetch_add(5);  count.load();  count.store(1);
 *        count.compare_exchange_strong(expected, desired);
 *
 *  ✔ CPU ka special instruction → lock se TEZ
 *  ✔ Sirf ek variable ke liye. Kai variables saath badalne hain
 *    → mutex
 *  ✔ Memory order (advanced): relaxed, acquire, release, seq_cst
 *    (default seq_cst = sabse safe)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  future / promise / async  (<future>)                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        promise ──── set_value(42) ────► future.get() → 42
 *        (producer)                       (consumer, wait karta)
 *
 *        auto f = std::async(std::launch::async, compute, 10);
 *        int r = f.get();          // result (wait karke)
 *
 *  ✔ Thread ke andar EXCEPTION → future.get() par rethrow ✔
 *  ✔ get() sirf EK baar. Kai jagah chahiye → shared_future
 *
 *   LAUNCH POLICY          MATLAB
 *   ─────────────────────  ──────────────────────────────────
 *   launch::async          naye thread mein turant
 *   launch::deferred       get() par usi thread mein (lazy)
 *   (default)              implementation decide kare
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  kab kya use karein                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SITUATION                            USE
 *   ───────────────────────────────────  ─────────────────────────
 *   simple counter / flag                atomic
 *   kai variables ek saath badalne       mutex + lock_guard
 *   "data aaya, ab kaam karo"            condition_variable
 *   background calculation ka result     async + future
 *   N threads ek point par sync          latch / barrier
 *   resource pool (max N users)          counting_semaphore
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.1 : condition_variable → signal ka intzaar                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
using namespace std;

mutex m;
condition_variable cv;
bool dataReady = false;
int  sharedData = 0;           // "data" naam std:: mein hai

void consumer() {
    unique_lock<mutex> lk(m);
    cout << "consumer: data ka intzaar...\n";
    cv.wait(lk, [] { return dataReady; });    // so jao jab tak true
    cout << "consumer: data mila = " << sharedData << endl;
}

void producer() {
    this_thread::sleep_for(chrono::milliseconds(100));   // kaam
    {
        lock_guard<mutex> g(m);
        sharedData = 42;
        dataReady = true;
    }
    cout << "producer: data ready, notify!\n";
    cv.notify_one();
}

int main() {
    thread c(consumer), p(producer);
    c.join(); p.join();
    return 0;
}

/*
 *  Output:
 *        consumer: data ka intzaar...
 *        producer: data ready, notify!
 *        consumer: data mila = 42
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.2 : Producer-Consumer queue (thread-safe)                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <optional>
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
        cv.notify_one();
    }
    void close() {
        { lock_guard g(m); closed = true; }
        cv.notify_all();
    }
    optional<T> pop() {                       // khaali + closed → nullopt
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
        while (auto job = jobs.pop()) {
            processed += *job;
        }
    });

    for (int i = 1; i <= 10; ++i) jobs.push(i);
    jobs.close();
    worker.join();

    cout << "processed sum = " << processed << endl;
    return 0;
}

/*
 *  Output:
 *        processed sum = 55
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.3 : std::atomic → lock-free counter                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
using namespace std;

atomic<int> counter{0};
atomic<bool> stopFlag{false};

int main() {

    vector<thread> ts;
    for (int i = 0; i < 4; ++i)
        ts.emplace_back([] {
            for (int j = 0; j < 100000; ++j) counter++;     // safe
        });
    for (auto& t : ts) t.join();
    cout << "counter      = " << counter.load() << endl;

    counter.fetch_add(10);
    cout << "fetch_add 10 = " << counter << endl;

    // compare_exchange: "agar value X hai toh Y bana do"
    int expected = 400010;
    bool ok = counter.compare_exchange_strong(expected, 0);
    cout << boolalpha << "CAS success  = " << ok
         << ", now = " << counter << endl;

    cout << "lock free?   = " << counter.is_lock_free() << endl;
    return 0;
}

/*
 *  Output:
 *        counter      = 400000
 *        fetch_add 10 = 400010
 *        CAS success  = true, now = 0
 *        lock free?   = true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.4 : std::async + future                                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <future>
#include <chrono>
#include <thread>
using namespace std;

long long slowSum(int n) {
    this_thread::sleep_for(chrono::milliseconds(200));   // heavy kaam
    long long s = 0;
    for (int i = 1; i <= n; ++i) s += i;
    return s;
}

int main() {

    auto start = chrono::steady_clock::now();

    // Dono background mein ek saath
    future<long long> f1 = async(launch::async, slowSum, 1000);
    future<long long> f2 = async(launch::async, slowSum, 2000);

    cout << "main: dusra kaam kar raha hoon...\n";

    long long total = f1.get() + f2.get();       // result ka wait
    auto ms = chrono::duration_cast<chrono::milliseconds>(
                  chrono::steady_clock::now() - start).count();

    cout << "total = " << total << endl;
    cout << "time  ≈ " << (ms < 350 ? "200" : "400")
         << " ms (parallel chala)\n";
    return 0;
}

/*
 *  Output:
 *        main: dusra kaam kar raha hoon...
 *        total = 2501500
 *        time  ≈ 200 ms (parallel chala)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.5 : promise / future + exception transfer                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <future>
#include <thread>
#include <stdexcept>
using namespace std;

void divideTask(promise<double> p, double a, double b) {
    try {
        if (b == 0) throw runtime_error("divide by zero");
        p.set_value(a / b);
    } catch (...) {
        p.set_exception(current_exception());   // exception bhejo
    }
}

int main() {
    for (double b : {4.0, 0.0}) {
        promise<double> p;
        future<double>  f = p.get_future();
        thread t(divideTask, move(p), 10.0, b);

        try {
            cout << "10 / " << b << " = " << f.get() << endl;
        } catch (const exception& e) {
            cout << "thread se exception aaya: " << e.what() << endl;
        }
        t.join();
    }
    return 0;
}

/*
 *  Output:
 *        10 / 4 = 2.5
 *        10 / 0 = thread se exception aaya: divide by zero
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.6 : latch, barrier, semaphore (C++20)                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <vector>
#include <latch>
#include <semaphore>
#include <atomic>
#include <chrono>
using namespace std;

int main() {

    // latch: sab workers ready hon tab main aage badhe
    latch ready(3);
    vector<jthread> ws;
    for (int i = 0; i < 3; ++i)
        ws.emplace_back([&ready] { ready.count_down(); });
    ready.wait();
    cout << "latch: teeno workers ready ✔\n";

    // semaphore: ek time par sirf 2 threads "andar"
    counting_semaphore<2> slots(2);
    atomic<int> inside{0}, maxInside{0};
    vector<jthread> users;
    for (int i = 0; i < 6; ++i)
        users.emplace_back([&] {
            slots.acquire();
            int now = ++inside;
            int prev = maxInside.load();
            while (now > prev && !maxInside.compare_exchange_weak(prev, now)) {}
            this_thread::sleep_for(chrono::milliseconds(20));
            --inside;
            slots.release();
        });
    users.clear();                               // sab join
    cout << "semaphore: max ek saath = " << maxInside << endl;
    return 0;
}

/*
 *  Output:
 *        latch: teeno workers ready ✔
 *        semaphore: max ek saath = 2
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 47.7 : jthread + stop_token (cancel karna)                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

int main() {

    jthread worker([](stop_token st) {
        int ticks = 0;
        while (!st.stop_requested()) {             // rukne ka signal?
            ++ticks;
            this_thread::sleep_for(chrono::milliseconds(10));
        }
        cout << "worker: stop mila, ticks > 0 ? "
             << (ticks > 0 ? "haan" : "nahi") << endl;
    });

    this_thread::sleep_for(chrono::milliseconds(60));
    worker.request_stop();                         // cancel
    worker.join();
    cout << "main: done\n";
    return 0;
}

/*
 *  Output:
 *        worker: stop mila, ticks > 0 ? haan
 *        main: done
 */
