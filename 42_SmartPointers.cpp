/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    SMART POINTERS  &  RAII  (<memory>)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  The problem with raw pointers
 *  ────────────────────────────────────────────────────────────────────────────
 *
 *        int* p = new int(5);
 *        ...  an exception / an early return happens here  ...
 *        delete p;              ← never runs → memory LEAK
 *
 *  ✔ Doosri problem: "OWNERSHIP" clear nahi — kaun delete karega? Do
 *    jagah delete hua to crash (double delete), kisi ne nahi kiya to
 *    leak. Raw pointer dekh ke pata hi nahi chalta.
 *
 *  What is a smart pointer?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Definition: a smart pointer is a small class that HOLDS a pointer
 *    and automatically deletes the object when it is no longer needed.
 *  ✔ Simple words me: ek pointer jiske saath ek "watchman" hai. Scope
 *    khatam → watchman ka destructor chalta hai → memory khud free.
 *  ✔ Bonus: type dekh ke ownership samajh aa jaati hai
 *        unique_ptr → "main akela maalik hoon"
 *        shared_ptr → "hum kai log maalik hain"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RAII  —  the idea behind smart pointers                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: Resource Acquisition Is Initialization — get a
 *    resource in a CONSTRUCTOR, release it in the DESTRUCTOR.
 *  ✔ Resource = memory, file, lock, socket, DB connection …
 *  ✔ C++ GUARANTEES that destructors run when an object goes out of
 *    scope — even on return or exception. So RAII objects can't leak.
 *  ✔ Examples you already use: string, vector, fstream, lock_guard
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  THE THREE SMART POINTERS                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE           OWNERSHIP              COPY?      COST        USE
 *   ─────────────  ─────────────────────  ─────────  ──────────  ────────────
 *   unique_ptr<T>  exactly ONE owner      no (move   zero        DEFAULT ✔
 *                                         only)
 *   shared_ptr<T>  MANY owners, counted   yes        ref count   truly shared
 *                                                    (atomic)    objects
 *   weak_ptr<T>    NOT an owner, only     yes        small       break cycles,
 *                  watches a shared_ptr                          caches
 *
 *  #include <memory>   for all three
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  unique_ptr  —  one owner                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: a unique_ptr owns an object ALONE. When the unique_ptr
 *    is destroyed (or reset), the object is deleted. It can't be copied
 *    (two owners not allowed), only MOVED to a new owner.
 *
 *  Syntax:
 *        auto p = std::make_unique<T>(constructor args);   // C++14 ✔
 *        auto a = std::make_unique<int[]>(10);             // array of 10
 *        std::unique_ptr<T> p2 = std::move(p);             // transfer
 *
 *   MEMBER / USE           DOES
 *   ─────────────────────  ─────────────────────────────────────────────
 *   *p, p->member          use the object (like a raw pointer)
 *   p.get()                the raw pointer (still owned by p — don't
 *                          delete it!)
 *   if (p)                 true if it holds an object
 *   p.reset()              delete the object now, p becomes empty
 *   p.reset(new T)         delete the old object, own a new one
 *   p.release()            give up ownership, returns the raw pointer
 *                          (now YOU must delete it — rarely needed)
 *   std::move(p)           hand ownership to someone else; p → empty
 *
 *  Ownership transfer picture
 *  ────────────────────────────────────────────────────────────────────────────
 *        auto a = make_unique<Car>("Swift");
 *
 *          a ──────► [ Car Swift ]
 *
 *        auto b = std::move(a);
 *
 *          a = (empty)
 *          b ──────► [ Car Swift ]     same object, new owner
 *
 *        auto c = b;   ✘ compile error: copying would make 2 owners
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  shared_ptr  —  many owners, counted                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: shared_ptr lets several pointers own the SAME object.
 *    It keeps a COUNT of owners. When the last owner is destroyed, the
 *    count becomes 0 and the object is deleted.
 *
 *  Syntax:
 *        auto s  = std::make_shared<T>(args);   // ✔ one allocation
 *        auto s2 = s;                            // copy → count = 2
 *        s.use_count();                          // how many owners
 *
 *        s  ─┐
 *            ├──► ┌──────────────────────┐      ┌──────────┐
 *        s2 ─┘    │ CONTROL BLOCK        │ ───► │  object  │
 *                 │ strong count = 2     │      └──────────┘
 *                 │ weak count   = 0     │
 *                 └──────────────────────┘
 *
 *        s2 destroyed → strong count 1
 *        s  destroyed → strong count 0 → object DELETED
 *
 *  ✔ make_shared puts the control block and the object in ONE heap
 *    allocation (faster than shared_ptr<T>(new T))
 *
 *  ⚠ THE CYCLE PROBLEM
 *  ────────────────────────────────────────────────────────────────────────────
 *        struct Person { shared_ptr<Person> friendOf; };
 *        a->friendOf = b;   b->friendOf = a;
 *
 *          a ──► [ A | friendOf ─┐ ]
 *                 ▲               │
 *                 │               ▼
 *          b ──► [ B | friendOf ──┘ ]     A keeps B alive, B keeps A
 *                                         alive → counts never reach 0
 *                                         → LEAK (no destructor runs)
 *
 *    Fix: make ONE side a weak_ptr (PROGRAM 42.5)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  weak_ptr  —  a watcher, not an owner                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Definition: weak_ptr points to an object owned by shared_ptrs but
 *    does NOT keep it alive (doesn't increase the strong count). Before
 *    using it, you ask "is it still alive?" with lock().
 *
 *  Syntax:
 *        std::weak_ptr<T> w = s;                  // count NOT increased
 *        if (auto locked = w.lock()) { use *locked }  // alive? use it
 *        w.expired();                             // true if already gone
 *
 *  ✔ lock() returns a shared_ptr: empty if the object is gone, else a
 *    temporary owner (so the object can't die while you use it)
 *  ✔ Uses: breaking cycles (child → parent), caches, observers
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  PASSING SMART POINTERS TO FUNCTIONS                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PARAMETER                  MEANING                       USE WHEN
 *   ─────────────────────────  ────────────────────────────  ──────────────
 *   const T& / T&              "I just USE the object"       most functions
 *   T*                         "use it, may be nullptr"      optional object
 *   unique_ptr<T>  (by value)  "I TAKE ownership"            sinks, storing
 *   unique_ptr<T>&             "I may reset / replace it"    rare
 *   shared_ptr<T>  (by value)  "I become ANOTHER owner"      storing a copy
 *   const shared_ptr<T>&       "I might copy it, maybe"      rare
 *
 *  ✔ Rule of thumb: agar function ko ownership se matlab nahi, to smart
 *    pointer mat lo — bas T& (ya T*) lo:
 *        void draw(const Shape& s);              ✔
 *        void draw(shared_ptr<Shape> s);         ✘ useless count++ / --
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  RULES AND COMMON MISTAKES                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Use make_unique / make_shared instead of new
 *  ✔ Default choice: unique_ptr. shared_ptr only when ownership is
 *    REALLY shared
 *  ⚠ Never create two smart pointers from the SAME raw pointer → both
 *    will delete it → crash (PROGRAM 42.8)
 *  ⚠ Never delete p.get() yourself
 *  ⚠ Base class used through unique_ptr<Base> needs a VIRTUAL destructor
 *  ✔ Need a shared_ptr to "this" inside a class? inherit from
 *    enable_shared_from_this and call shared_from_this()
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.1 : RAII -> our own FileGuard                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstdio>
#include <iostream>
#include <stdexcept>
using namespace std;

class FileGuard {
    FILE* f;
public:
    explicit FileGuard(const char* name) : f(fopen(name, "w")) {   // acquire
        if (!f) throw runtime_error("could not open file");
        cout << "  file opened" << endl;
    }
    ~FileGuard() { fclose(f); cout << "  file closed (destructor)" << endl; }
    FileGuard(const FileGuard&) = delete;
    FileGuard& operator=(const FileGuard&) = delete;
    void write(const char* s) { fputs(s, f); }
};

void work(bool fail) {
    FileGuard g("demo_raii.txt");
    g.write("data");
    if (fail) throw runtime_error("error in the middle");
    cout << "  work finished" << endl;
}

int main() {
    try { work(true); }
    catch (const exception& e) { cout << "caught: " << e.what() << endl; }
    remove("demo_raii.txt");
    return 0;
}
// Output:
//   file opened
//   file closed (destructor)     ← runs even though an exception happened
// caught: error in the middle


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.2 : unique_ptr basics                                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Car {
    string model;
    Car(string m) : model(m) { cout << "  Car created: " << model << endl; }
    ~Car()                   { cout << "  Car deleted: " << model << endl; }
    void drive() const       { cout << "  " << model << " is driving" << endl; }
};

int main() {
    {
        auto p = make_unique<Car>("Swift");
        p->drive();                          // like a raw pointer
        (*p).drive();
    }                                        // deleted automatically HERE
    cout << "scope ended" << endl;

    auto q = make_unique<Car>("City");
    q.reset();                               // delete right now
    cout << boolalpha << "q empty? " << (q == nullptr) << endl;

    auto arr = make_unique<int[]>(5);        // array version
    arr[2] = 42;
    cout << "arr[2] = " << arr[2] << endl;
    return 0;
}
// Output:
//   Car created: Swift
//   Swift is driving
//   Swift is driving
//   Car deleted: Swift
// scope ended
//   Car created: City
//   Car deleted: City
// q empty? true
// arr[2] = 42


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.3 : unique_ptr is move-only -> passing it around              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <vector>
using namespace std;

struct Task {
    int id;
    Task(int i) : id(i) {}
    ~Task() { cout << "  Task " << id << " deleted" << endl; }
};

unique_ptr<Task> createTask(int id) {        // factory: GIVES ownership
    return make_unique<Task>(id);
}

void consume(unique_ptr<Task> t) {           // TAKES ownership
    cout << "  consuming Task " << t->id << endl;
}                                            // deleted here

void inspect(const Task& t) {                // only LOOKS → a reference
    cout << "  inspecting Task " << t.id << endl;
}

int main() {
    auto t1 = createTask(1);
    // auto t2 = t1;             ✘ copy not allowed (2 owners)
    inspect(*t1);
    consume(std::move(t1));      // hand it over
    cout << boolalpha << "t1 empty? " << (t1 == nullptr) << endl;

    vector<unique_ptr<Task>> tasks;
    tasks.push_back(createTask(2));
    tasks.push_back(make_unique<Task>(3));
    cout << "vector about to be destroyed..." << endl;
    return 0;
}
// Output:
//   inspecting Task 1
//   consuming Task 1
//   Task 1 deleted
// t1 empty? true
// vector about to be destroyed...
//   Task 2 deleted
//   Task 3 deleted


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.4 : shared_ptr -> reference counting                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Doc {
    string name;
    Doc(string n) : name(n) { cout << "  Doc created" << endl; }
    ~Doc() {
        cout << "  Doc deleted (count reached 0)" << endl;
    }
};

int main() {
    auto a = make_shared<Doc>("report");             //   Doc created
    cout << "count = " << a.use_count() << endl;     // count = 1
    {
        auto b = a;                                  // copy → count 2
        auto c = a;                                  // count 3
        cout << "count = " << a.use_count() << endl; // count = 3
    }                                                // b, c destroyed
    cout << "count = " << a.use_count() << endl;     // count = 1
    a.reset();                                       //   Doc deleted ...
    cout << "end of main" << endl;                   // end of main
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.5 : the cycle leak + the weak_ptr fix                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct PersonBad {
    string name;
    shared_ptr<PersonBad> friendOf;            // ✘ strong on both sides
    PersonBad(string n) : name(n) {}
    ~PersonBad() { cout << "  ~" << name << endl; }
};

struct PersonGood {
    string name;
    weak_ptr<PersonGood> friendOf;             // ✔ weak: doesn't own
    PersonGood(string n) : name(n) {}
    ~PersonGood() { cout << "  ~" << name << endl; }
};

int main() {
    cout << "bad (shared <-> shared):" << endl;
    {
        auto a = make_shared<PersonBad>("A");
        auto b = make_shared<PersonBad>("B");
        a->friendOf = b;
        b->friendOf = a;
    }
    cout << "  (no destructor ran -> LEAK)" << endl;

    cout << "good (weak):" << endl;
    {
        auto a = make_shared<PersonGood>("A");
        auto b = make_shared<PersonGood>("B");
        a->friendOf = b;
        b->friendOf = a;
        if (auto f = a->friendOf.lock())        // still alive? use it
            cout << "  A's friend: " << f->name << endl;
    }
    return 0;
}
// Output:
// bad (shared <-> shared):
//   (no destructor ran -> LEAK)
// good (weak):
//   A's friend: B
//   ~B
//   ~A


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.6 : weak_ptr -> expired() and lock()                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
using namespace std;

int main() {
    weak_ptr<int> watcher;
    {
        auto data = make_shared<int>(99);
        watcher = data;                     // does NOT increase the count
        cout << boolalpha;
        cout << "expired? " << watcher.expired()
             << ", count = " << data.use_count() << endl;
        // expired? false, count = 1

        if (auto p = watcher.lock())        // temporary owner while used
            cout << "value = " << *p << endl;           // value = 99
    }                                       // data destroyed here
    cout << "expired? " << watcher.expired() << endl;   // expired? true
    if (!watcher.lock()) cout << "the object is gone" << endl;
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.7 : polymorphism + custom deleter                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <cstdio>
#include <iostream>
#include <memory>
#include <vector>
using namespace std;

struct Shape {
    virtual ~Shape() = default;             // ✔ virtual destructor needed
    virtual void draw() const = 0;
};
struct Circle : Shape {
    void draw() const override { cout << "  circle" << endl; }
};
struct Square : Shape {
    void draw() const override { cout << "  square" << endl; }
};

int main() {

    vector<unique_ptr<Shape>> shapes;       // base pointers, real objects
    shapes.push_back(make_unique<Circle>());
    shapes.push_back(make_unique<Square>());
    for (const auto& s : shapes) s->draw(); //   circle / square

    // custom deleter: close a FILE* with fclose instead of delete
    auto closer = [](FILE* f) {
        if (f) { fclose(f); cout << "  fclose" << endl; }
    };
    {
        unique_ptr<FILE, decltype(closer)> file(fopen("demo_del.txt", "w"),
                                               closer);
        if (file) fputs("hi", file.get());
    }                                       //   fclose
    remove("demo_del.txt");
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.8 : enable_shared_from_this + the double-owner mistake        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
using namespace std;

class Session : public enable_shared_from_this<Session> {
public:
    shared_ptr<Session> self() { return shared_from_this(); }
};

int main() {
    auto s = make_shared<Session>();
    auto s2 = s->self();                     // ✔ shares the SAME count
    cout << "use_count = " << s.use_count() << endl;    // use_count = 2

    // ✘ WRONG: two shared_ptrs from one raw pointer
    //   int* raw = new int(5);
    //   shared_ptr<int> a(raw);
    //   shared_ptr<int> b(raw);   → two separate counts → double delete
    // ✔ RIGHT: make_shared once, then COPY the shared_ptr
    auto a = make_shared<int>(5);
    auto b = a;
    cout << "a/b count = " << a.use_count() << endl;    // a/b count = 2
    return 0;
}


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.9 : choosing the right parameter type                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

struct Song { string title; };

void play(const Song& s) { cout << "playing " << s.title << endl; }   // use

struct Playlist {
    vector<shared_ptr<Song>> songs;
    void add(shared_ptr<Song> s) { songs.push_back(move(s)); }  // becomes owner
};

struct Library {
    vector<unique_ptr<Song>> all;
    void store(unique_ptr<Song> s) { all.push_back(move(s)); }  // takes it
};

int main() {
    auto hit = make_shared<Song>(Song{"Kesariya"});
    Playlist morning, gym;
    morning.add(hit);                       // 2 owners now
    gym.add(hit);                           // 3 owners
    play(*hit);                             // playing Kesariya  (no count++)
    cout << "owners: " << hit.use_count() << endl;      // owners: 3

    Library lib;
    auto solo = make_unique<Song>(Song{"Naatu"});
    lib.store(move(solo));                  // ownership moves into lib
    cout << (solo ? "still mine" : "lib owns it now") << endl;
    // lib owns it now
    return 0;
}
