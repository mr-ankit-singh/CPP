/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            COROUTINES  (C++20)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Coroutine kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Normal function: shuru → khatam (beech mein ruk nahi sakta)
 *  ✔ Coroutine: beech mein RUK (suspend) sakta hai, value de
 *    sakta hai, aur baad mein WAHIN se aage chal (resume) sakta
 *    hai. Local variables yaad rehte hain.
 *
 *        Normal fn :   ───────────────────────►  return
 *
 *        Coroutine :   ──► yield 1 ⏸  ──► yield 2 ⏸  ──► done
 *                          ▲ resume       ▲ resume
 *
 *  ✔ Use: generators (lazy sequences), async I/O (network,
 *    files) bina callbacks ke, game scripting, state machines
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  3 KEYWORDS                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD     KAAM
 *   ──────────  ───────────────────────────────────────────────
 *   co_yield x  value do aur RUK jao (generator)
 *   co_await e  kisi kaam ka intzaar karo (async), tab tak ruko
 *   co_return x coroutine khatam, final value
 *
 *  ✔ In teeno mein se koi bhi function mein ho → wo coroutine hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ANDAR KA SETUP  (thoda complex hai)                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ C++20 sirf LOW-LEVEL machinery deta hai. Return type khud
 *    banana padta hai jisme ek  promise_type  ho:
 *
 *        struct Generator {
 *            struct promise_type {
 *                Generator get_return_object();
 *                std::suspend_always initial_suspend();
 *                std::suspend_always final_suspend() noexcept;
 *                std::suspend_always yield_value(int v);
 *                void return_void();
 *                void unhandled_exception();
 *            };
 *            std::coroutine_handle<promise_type> handle;
 *        };
 *
 *   PART                     KAAM
 *   ───────────────────────  ─────────────────────────────────
 *   promise_type             coroutine ka "control panel"
 *   coroutine_handle<>       coroutine ko resume / destroy karo
 *   suspend_always           hamesha ruko
 *   suspend_never            kabhi mat ruko
 *   initial_suspend()        shuru mein rukna hai?
 *   final_suspend()          end mein rukna hai?
 *   yield_value(v)           co_yield v par chalta hai
 *
 *  ✔ C++23:  std::generator<T>  (<generator>) → ready-made,
 *    ye sab likhne ki zaroorat nahi
 *  ✔ Real projects: cppcoro, Boost.Asio, folly libraries
 *
 *  Compile:  g++ -std=c++20 file.cpp
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.1 : Simple generator → co_yield                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <coroutine>
#include <exception>
using namespace std;

struct Generator {
    struct promise_type {
        int current = 0;
        Generator get_return_object() {
            return Generator{
                coroutine_handle<promise_type>::from_promise(*this)};
        }
        suspend_always initial_suspend() { return {}; }   // lazy start
        suspend_always final_suspend() noexcept { return {}; }
        suspend_always yield_value(int v) { current = v; return {}; }
        void return_void() {}
        void unhandled_exception() { terminate(); }
    };

    coroutine_handle<promise_type> h;
    explicit Generator(coroutine_handle<promise_type> handle) : h(handle) {}
    ~Generator() { if (h) h.destroy(); }
    Generator(const Generator&) = delete;

    bool next() { h.resume(); return !h.done(); }   // aage chalao
    int  value() const { return h.promise().current; }
};

Generator countTo(int n) {
    for (int i = 1; i <= n; ++i) {
        cout << "  [coroutine] yield " << i << endl;
        co_yield i;                               // ruko + value do
    }
    cout << "  [coroutine] khatam\n";
}

int main() {
    Generator g = countTo(3);
    cout << "main: generator bana (abhi kuch nahi chala)\n";
    while (g.next())
        cout << "main: mila " << g.value() << endl;
    return 0;
}

/*
 *  Output:
 *        main: generator bana (abhi kuch nahi chala)
 *          [coroutine] yield 1
 *        main: mila 1
 *          [coroutine] yield 2
 *        main: mila 2
 *          [coroutine] yield 3
 *        main: mila 3
 *          [coroutine] khatam
 *
 *  ✔ Dhyan do: main aur coroutine baari-baari chal rahe hain
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.2 : Infinite lazy Fibonacci generator                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <coroutine>
#include <exception>
using namespace std;

template <typename T>
struct Gen {
    struct promise_type {
        T value{};
        Gen get_return_object() {
            return Gen{coroutine_handle<promise_type>::from_promise(*this)};
        }
        suspend_always initial_suspend() { return {}; }
        suspend_always final_suspend() noexcept { return {}; }
        suspend_always yield_value(T v) { value = v; return {}; }
        void return_void() {}
        void unhandled_exception() { terminate(); }
    };
    coroutine_handle<promise_type> h;
    explicit Gen(coroutine_handle<promise_type> handle) : h(handle) {}
    Gen(Gen&& o) noexcept : h(o.h) { o.h = nullptr; }
    ~Gen() { if (h) h.destroy(); }
    T operator()() { h.resume(); return h.promise().value; }
};

Gen<long long> fibonacci() {
    long long a = 0, b = 1;
    while (true) {                       // infinite → lazy hai, safe
        co_yield a;
        long long next = a + b;
        a = b;
        b = next;
    }
}

int main() {
    auto fib = fibonacci();
    cout << "Pehle 15 Fibonacci: ";
    for (int i = 0; i < 15; ++i) cout << fib() << " ";
    cout << endl;
    return 0;
}

/*
 *  Output:
 *        Pehle 15 Fibonacci: 0 1 1 2 3 5 8 13 21 34 55 89 144 233 377
 *
 *  ✔ Infinite loop hai lekin sirf utna calculate hota hai jitna
 *    maanga (lazy evaluation)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.3 : co_await → custom awaitable (basic idea)                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <coroutine>
#include <exception>
#include <queue>
using namespace std;

// Simple "event loop" → suspended coroutines ki queue
queue<coroutine_handle<>> readyQueue;

// Awaitable: "mujhe queue mein daal do, baad mein resume karna"
struct Yield {
    bool await_ready() const noexcept { return false; }   // ruko
    void await_suspend(coroutine_handle<> h) { readyQueue.push(h); }
    void await_resume() const noexcept {}
};

struct Task {
    struct promise_type {
        Task get_return_object() { return {}; }
        suspend_never initial_suspend() { return {}; }    // turant start
        suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { terminate(); }
    };
};

Task worker(const char* name, int steps) {
    for (int i = 1; i <= steps; ++i) {
        cout << name << " step " << i << endl;
        co_await Yield{};                 // baari dusre ko do
    }
    cout << name << " done\n";
}

int main() {
    worker("A", 2);
    worker("B", 3);
    while (!readyQueue.empty()) {         // event loop
        auto h = readyQueue.front();
        readyQueue.pop();
        h.resume();
    }
    return 0;
}

/*
 *  Output:
 *        A step 1
 *        B step 1
 *        A step 2
 *        B step 2
 *        A done
 *        B step 3
 *        B done
 *
 *  ✔ Ek hi thread, phir bhi A aur B "saath" chal rahe hain →
 *    cooperative multitasking (async frameworks isi par bane)
 */
