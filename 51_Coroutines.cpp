/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            COROUTINES  (C++20)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  What is a coroutine?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a coroutine is a function that can PAUSE in the
 *    middle, give control back to the caller, and later CONTINUE from
 *    exactly the same place. Its local variables are remembered.
 *  ✔ Normal function = movie theatre: shuru hui to end tak chalegi.
 *    Coroutine = Netflix: beech me PAUSE karo, kuch aur karo, phir
 *    wahin se RESUME — kahani (local variables) yaad rehti hai.
 *
 *        NORMAL FUNCTION
 *        call ─────────────────────────────────────────► return (gone)
 *
 *        COROUTINE
 *        call ──► work ──⏸ pause        ──► work ──⏸ pause    ──► done
 *                       (gives value 1)  ▲          (value 2) ▲
 *                                        │                    │
 *        caller ......... uses 1 ── resume ...... uses 2 ── resume
 *
 *   WORD        EASY MEANING
 *   ──────────  ────────────────────────────────────────────────────
 *   suspend     pause the coroutine (it keeps its state)
 *   resume      continue it from where it paused
 *   frame       the memory where the coroutine keeps its local
 *               variables while it is paused (on the heap)
 *   lazy        compute a value only when someone asks for it
 *
 *  ✔ Uses:
 *        - generators: produce values one by one (even infinite lists)
 *        - async I/O: wait for network / files without callbacks
 *        - games, state machines, parsers
 *
 *  Compile:   g++ -std=c++20 file.cpp
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  THE THREE KEYWORDS                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KEYWORD       EASY MEANING                          USED FOR
 *   ────────────  ────────────────────────────────────  ──────────────
 *   co_yield x    give value x to the caller and PAUSE  generators
 *   co_await e    PAUSE until e (some work) is ready    async code
 *   co_return x   FINISH the coroutine (with value x)   result / end
 *
 *  ✔ If a function body uses ANY of these three → it is a coroutine.
 *    Uske return type se compiler ko pata chalta hai pause / resume
 *    kaise handle karna hai.
 *
 *  Syntax (what you write):
 *        Generator countTo(int n) {          // return type = your class
 *            for (int i = 1; i <= n; ++i)
 *                co_yield i;                 // give i, pause
 *        }
 *
 *        Generator g = countTo(3);           // nothing runs yet (lazy)
 *        while (g.next()) use(g.value());    // resume → get 1, 2, 3
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE MACHINERY INSIDE  (thoda complex — dhyan se)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ C++20 gives only the LOW-LEVEL parts. You must write the return
 *    type (Generator / Task) yourself, and it must contain a nested
 *    struct called  promise_type .
 *  ✔ promise_type = coroutine ka "remote control settings": shuru me
 *    rukna hai? end me rukna hai? co_yield par kya karna hai?
 *
 *  Syntax (the minimum skeleton):
 *        struct Generator {
 *            struct promise_type {
 *                int current;                              // the value
 *                Generator get_return_object();            // make obj
 *                std::suspend_always initial_suspend();    // start?
 *                std::suspend_always final_suspend() noexcept; // end?
 *                std::suspend_always yield_value(int v);   // co_yield
 *                void return_void();                       // co_return
 *                void unhandled_exception();               // throw
 *            };
 *            std::coroutine_handle<promise_type> h;   // the "remote"
 *        };
 *
 *   PART                   EASY MEANING
 *   ─────────────────────  ──────────────────────────────────────────
 *   promise_type           settings + storage for one coroutine
 *   coroutine_handle<P>    a "remote control": resume(), done(),
 *                          destroy(), promise()
 *   suspend_always         "yes, pause here"
 *   suspend_never          "no, don't pause, keep going"
 *   initial_suspend()      pause BEFORE the first line? (always = lazy)
 *   final_suspend()        pause AFTER the last line? (so we can still
 *                          read done() / the result)
 *   yield_value(v)         called by  co_yield v
 *   return_void()          called at the end / by co_return;
 *   return_value(v)        called by  co_return v;
 *
 *  What happens step by step
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        Generator g = countTo(3);
 *          1. frame created on the heap, promise_type inside it
 *          2. get_return_object() → g (holds the handle)
 *          3. initial_suspend() = suspend_always → PAUSED before line 1
 *
 *        g.next()  → h.resume()
 *          4. runs until  co_yield 1  → yield_value(1) stores 1, PAUSE
 *          5. caller reads h.promise().current → 1
 *
 *        ... same for 2, 3 ...
 *
 *        last g.next() → loop ends → final_suspend() → done() == true
 *          6. ~Generator() calls h.destroy() → frame freed
 *
 *  ✔ C++23:  std::generator<T>  (<generator>) is ready-made — no need
 *    to write all this by hand
 *  ✔ Real projects use libraries: cppcoro, Boost.Asio, folly
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  co_await  —  "pause until it is ready"                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: co_await expr asks an AWAITABLE object three
 *    questions to decide whether to pause:
 *
 *   FUNCTION                       QUESTION                  ANSWER
 *   ─────────────────────────────  ────────────────────────  ──────────
 *   await_ready()                  "is the result ready      true → no
 *                                   already?"                pause
 *   await_suspend(handle)          "I am pausing — what to   save the
 *                                   do with my handle?"      handle
 *   await_resume()                 "I'm back — what is the   the value
 *                                   result?"                 of co_await
 *
 *  ✔ Async libraries: await_suspend starts a network read and gives
 *    the handle to the OS; when the data arrives the handle is resumed.
 *    Code looks normal (line by line) but never blocks a thread.
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.1 : a simple generator -> co_yield                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <coroutine>
#include <exception>
#include <iostream>
using namespace std;

struct Generator {
    struct promise_type {
        int current = 0;
        Generator get_return_object() {
            return Generator{
                coroutine_handle<promise_type>::from_promise(*this)};
        }
        suspend_always initial_suspend() { return {}; }  // lazy start
        suspend_always final_suspend() noexcept { return {}; }
        suspend_always yield_value(int v) { current = v; return {}; }
        void return_void() {}
        void unhandled_exception() { terminate(); }
    };

    coroutine_handle<promise_type> h;
    explicit Generator(coroutine_handle<promise_type> handle)
        : h(handle) {}
    ~Generator() { if (h) h.destroy(); }             // free the frame
    Generator(const Generator&) = delete;

    bool next() { h.resume(); return !h.done(); }    // run to next pause
    int  value() const { return h.promise().current; }
};

Generator countTo(int n) {
    for (int i = 1; i <= n; ++i) {
        cout << "  [coroutine] yield " << i << endl;
        co_yield i;                                  // give i + PAUSE
    }
    cout << "  [coroutine] finished" << endl;
}

int main() {
    Generator g = countTo(3);
    cout << "main: generator made (nothing ran yet)" << endl;
    while (g.next())
        cout << "main: got " << g.value() << endl;
    return 0;
}
// Output:
//   main: generator made (nothing ran yet)
//     [coroutine] yield 1
//   main: got 1
//     [coroutine] yield 2
//   main: got 2
//     [coroutine] yield 3
//   main: got 3
//     [coroutine] finished
// ✔ Dhyan do: main aur coroutine BAARI-BAARI chal rahe hain, aur loop
//   variable i har pause ke baad bhi yaad hai


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.2 : an infinite, lazy Fibonacci generator                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <coroutine>
#include <exception>
#include <iostream>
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
    while (true) {                 // infinite — safe, because it's lazy
        co_yield a;
        long long next = a + b;
        a = b;
        b = next;
    }
}

int main() {
    auto fib = fibonacci();
    cout << "First 15 Fibonacci: ";
    for (int i = 0; i < 15; ++i) cout << fib() << " ";
    cout << endl;
    // First 15 Fibonacci: 0 1 1 2 3 5 8 13 21 34 55 89 144 233 377
    return 0;
}
// ✔ while(true) hai phir bhi program atakta nahi — coroutine utna hi
//   calculate karta hai jitna maanga (lazy evaluation)


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.3 : co_return with a value -> a lazy Task<int>                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <coroutine>
#include <exception>
#include <iostream>
using namespace std;

struct Task {
    struct promise_type {
        int result = 0;
        Task get_return_object() {
            return Task{coroutine_handle<promise_type>::from_promise(*this)};
        }
        suspend_always initial_suspend() { return {}; }   // don't start
        suspend_always final_suspend() noexcept { return {}; }
        void return_value(int v) { result = v; }          // co_return v
        void unhandled_exception() { terminate(); }
    };
    coroutine_handle<promise_type> h;
    explicit Task(coroutine_handle<promise_type> handle) : h(handle) {}
    ~Task() { if (h) h.destroy(); }
    Task(const Task&) = delete;

    int get() {                                  // run it, take result
        if (!h.done()) h.resume();
        return h.promise().result;
    }
};

Task heavySquare(int x) {
    cout << "  [task] computing " << x << " * " << x << endl;
    co_return x * x;                             // finish with a value
}

int main() {
    Task t = heavySquare(12);
    cout << "main: task created, not started" << endl;
    int r = t.get();                             // NOW it runs
    cout << "main: result = " << r << endl;
    return 0;
}
// Output:
//   main: task created, not started
//     [task] computing 12 * 12
//   main: result = 144
// ✔ Kaam tabhi hua jab result MAANGA gaya (get) — yahi "lazy task" hai


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 51.4 : co_await -> two tasks taking turns on ONE thread          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <coroutine>
#include <exception>
#include <iostream>
#include <queue>
using namespace std;

queue<coroutine_handle<>> readyQueue;     // a tiny "event loop" queue

struct Yield {                            // an awaitable
    bool await_ready() const noexcept { return false; }      // pause!
    void await_suspend(coroutine_handle<> h) { readyQueue.push(h); }
    void await_resume() const noexcept {}                    // no value
};

struct Task {
    struct promise_type {
        Task get_return_object() { return {}; }
        suspend_never initial_suspend() { return {}; }   // start NOW
        suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { terminate(); }
    };
};

Task worker(const char* name, int steps) {
    for (int i = 1; i <= steps; ++i) {
        cout << name << " step " << i << endl;
        co_await Yield{};                 // "let someone else run"
    }
    cout << name << " done" << endl;
}

int main() {
    worker("A", 2);                       // runs till its first pause
    worker("B", 3);
    while (!readyQueue.empty()) {         // the event loop
        auto h = readyQueue.front();
        readyQueue.pop();
        h.resume();                       // continue a paused worker
    }
    return 0;
}
// Output:
//   A step 1
//   B step 1
//   A step 2
//   B step 2
//   A done
//   B step 3
//   B done
/*
 *        readyQueue over time:
 *        [A]  → [A, B]  → resume A → [B, A] → resume B → [A, B]
 *        → resume A (A done) → [B] → resume B → [B] → resume B (done)
 *
 *  ✔ Sirf EK thread, phir bhi A aur B "saath" chal rahe hain →
 *    cooperative multitasking. Async frameworks isi idea par bane hain.
 */
