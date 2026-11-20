/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    SMART POINTERS  &  RAII  (<memory>)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Raw pointer ki problem:
 *  ────────────────────────────────────────────────────────────────────────────
 *        int* p = new int(5);
 *        ...  exception / early return  ...
 *        delete p;              ← kabhi nahi chala → LEAK
 *
 *  ✔ "Kaun delete karega?" (ownership) clear nahi hota
 *
 *  Smart pointer kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Class jo pointer ko lapet leti hai
 *  ✔ Scope khatam → destructor → memory KHUD free
 *  ✔ Ownership code mein hi likhi hoti hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  RAII  (Resource Acquisition Is Initialization)                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Constructor mein resource LO, destructor mein CHHODO
 *  ✔ Resource = memory, file, lock, socket, DB connection ...
 *  ✔ Exception aaye ya return → destructor hamesha chalega
 *  ✔ Examples: string, vector, fstream, lock_guard, unique_ptr
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TEENO SMART POINTERS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE           OWNERSHIP       COPY?   OVERHEAD    KAB
 *   ─────────────  ──────────────  ──────  ──────────  ───────────
 *   unique_ptr<T>  akela malik     NAHI    zero        DEFAULT ✔
 *                                  (move)
 *   shared_ptr<T>  kai malik       HAAN    ref count   sach mein
 *                  (ref count)             (atomic)    shared ho
 *   weak_ptr<T>    malik NAHI,     HAAN    -           cycle todna,
 *                  sirf dekhta                         cache
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  unique_ptr                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        auto p = std::make_unique<T>(args...);     // C++14 ✔
 *        auto a = std::make_unique<int[]>(10);      // array
 *        p->member;   *p;   p.get();   if (p)
 *        p.reset();         // delete karo
 *        T* raw = p.release();   // ownership chhodo (khud delete!)
 *        auto q = std::move(p);  // ownership transfer, p = null
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  shared_ptr                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        auto s = std::make_shared<T>(args...);     // ✔ 1 allocation
 *        auto s2 = s;                // count = 2
 *        s.use_count();              // kitne malik
 *        // last shared_ptr khatam → object delete
 *
 *     s  ─┐
 *         ├──► [ control block: count=2 ] ──► [ object ]
 *     s2 ─┘
 *
 *  ⚠ CYCLE: A → B aur B → A dono shared_ptr → count kabhi 0
 *    nahi → LEAK.  Ek taraf weak_ptr lagao.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  weak_ptr                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::weak_ptr<T> w = s;       // count NAHI badhta
 *        if (auto locked = w.lock()) { use locked }   // zinda?
 *        w.expired();                  // object mar gaya?
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  RULES                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ new / delete ki jagah make_unique / make_shared
 *  ✔ Default → unique_ptr. shared_ptr sirf zaroorat par
 *  ✔ Function sirf USE kare (owner na bane) → T& ya T* lo,
 *    smart pointer nahi
 *        void draw(const Shape& s);            ✔
 *        void draw(std::shared_ptr<Shape> s);  ✘ (bekaar count++)
 *  ⚠ Ek raw pointer se do smart pointers mat banao (double free)
 *  ⚠ Class ke andar se apna shared_ptr chahiye →
 *    enable_shared_from_this
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.1 : RAII → apna FileGuard                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstdio>
#include <stdexcept>
using namespace std;

class FileGuard {
    FILE* f;
public:
    explicit FileGuard(const char* name) : f(fopen(name, "w")) {
        if (!f) throw runtime_error("file nahi khuli");
        cout << "  file khuli\n";
    }
    ~FileGuard() { fclose(f); cout << "  file band (destructor)\n"; }
    FileGuard(const FileGuard&) = delete;
    FileGuard& operator=(const FileGuard&) = delete;
    void write(const char* s) { fputs(s, f); }
};

void work(bool fail) {
    FileGuard g("demo_raii.txt");
    g.write("data");
    if (fail) throw runtime_error("beech mein error");
    cout << "  kaam poora\n";
}

int main() {
    try { work(true); }
    catch (const exception& e) { cout << "caught: " << e.what() << endl; }
    remove("demo_raii.txt");
    return 0;
}

/*
 *  Output:
 *          file khuli
 *          file band (destructor)     ← exception ke baad bhi ✔
 *        caught: beech mein error
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.2 : unique_ptr basics                                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Car {
    string model;
    Car(string m) : model(m) { cout << "  Car bani: " << model << endl; }
    ~Car()                   { cout << "  Car gayi: " << model << endl; }
    void drive() const       { cout << "  " << model << " chal rahi\n"; }
};

int main() {
    {
        auto p = make_unique<Car>("Swift");
        p->drive();
        (*p).drive();
        cout << "  raw get() = " << p.get() << endl;
    }                                        // yahan auto delete
    cout << "scope khatam\n";

    auto q = make_unique<Car>("City");
    q.reset();                               // abhi delete
    cout << boolalpha << "q null? " << (q == nullptr) << endl;

    auto arr = make_unique<int[]>(5);        // array version
    arr[2] = 42;
    cout << "arr[2] = " << arr[2] << endl;
    return 0;
}

/*
 *  Output:
 *          Car bani: Swift
 *          Swift chal rahi
 *          Swift chal rahi
 *          raw get() = 0x...
 *          Car gayi: Swift
 *        scope khatam
 *          Car bani: City
 *          Car gayi: City
 *        q null? true
 *        arr[2] = 42
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.3 : unique_ptr → move only, function mein pass                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <vector>
using namespace std;

struct Task {
    int id;
    Task(int i) : id(i) {}
    ~Task() { cout << "  Task " << id << " delete\n"; }
};

unique_ptr<Task> createTask(int id) {        // factory → ownership do
    return make_unique<Task>(id);
}

void consume(unique_ptr<Task> t) {           // ownership LE LIYA
    cout << "  consume Task " << t->id << endl;
}                                            // yahan delete

void inspect(const Task& t) {                // sirf dekhna → reference
    cout << "  inspect Task " << t.id << endl;
}

int main() {
    auto t1 = createTask(1);
    // auto t2 = t1;             ✘ copy allowed nahi
    inspect(*t1);
    consume(std::move(t1));      // transfer
    cout << boolalpha << "t1 null? " << (t1 == nullptr) << endl;

    vector<unique_ptr<Task>> tasks;
    tasks.push_back(createTask(2));
    tasks.push_back(make_unique<Task>(3));
    cout << "vector khatam hone wala...\n";
    return 0;
}

/*
 *  Output:
 *          inspect Task 1
 *          consume Task 1
 *          Task 1 delete
 *        t1 null? true
 *        vector khatam hone wala...
 *          Task 2 delete
 *          Task 3 delete
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.4 : shared_ptr → reference counting                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Doc {
    string name;
    Doc(string n) : name(n) { cout << "  Doc bana\n"; }
    ~Doc()                  { cout << "  Doc delete (count 0)\n"; }
};

int main() {
    auto a = make_shared<Doc>("report");
    cout << "count = " << a.use_count() << endl;
    {
        auto b = a;                        // copy → count++
        auto c = a;
        cout << "count = " << a.use_count() << "  (a, b, c)\n";
    }                                      // b, c khatam
    cout << "count = " << a.use_count() << endl;

    a.reset();                             // aakhri owner gaya
    cout << "end of main\n";
    return 0;
}

/*
 *  Output:
 *          Doc bana
 *        count = 1
 *        count = 3  (a, b, c)
 *        count = 1
 *          Doc delete (count 0)
 *        end of main
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.5 : Cycle leak + weak_ptr fix                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct PersonBad {
    string name;
    shared_ptr<PersonBad> friendOf;            // ✘ strong dono taraf
    PersonBad(string n) : name(n) {}
    ~PersonBad() { cout << "  ~" << name << endl; }
};

struct PersonGood {
    string name;
    weak_ptr<PersonGood> friendOf;             // ✔ weak
    PersonGood(string n) : name(n) {}
    ~PersonGood() { cout << "  ~" << name << endl; }
};

int main() {
    cout << "Bad (shared ↔ shared):\n";
    {
        auto a = make_shared<PersonBad>("A");
        auto b = make_shared<PersonBad>("B");
        a->friendOf = b;
        b->friendOf = a;
    }
    cout << "  (koi destructor nahi chala → LEAK)\n";

    cout << "Good (weak):\n";
    {
        auto a = make_shared<PersonGood>("A");
        auto b = make_shared<PersonGood>("B");
        a->friendOf = b;
        b->friendOf = a;
        if (auto f = a->friendOf.lock())
            cout << "  A ka dost: " << f->name << endl;
    }
    return 0;
}

/*
 *  Output:
 *        Bad (shared ↔ shared):
 *          (koi destructor nahi chala → LEAK)
 *        Good (weak):
 *          A ka dost: B
 *          ~B
 *          ~A
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.6 : weak_ptr → expired / lock (cache)                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
using namespace std;

int main() {
    weak_ptr<int> watcher;
    {
        auto data = make_shared<int>(99);
        watcher = data;
        cout << boolalpha;
        cout << "expired? " << watcher.expired()
             << ", count = " << data.use_count() << endl;   // 1 hi

        if (auto p = watcher.lock())                        // temp owner
            cout << "value = " << *p << endl;
    }
    cout << "expired? " << watcher.expired() << endl;
    if (!watcher.lock()) cout << "object ja chuka hai\n";
    return 0;
}

/*
 *  Output:
 *        expired? false, count = 1
 *        value = 99
 *        expired? true
 *        object ja chuka hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.7 : Custom deleter + polymorphism                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <memory>
#include <vector>
#include <cstdio>
using namespace std;

struct Shape {
    virtual ~Shape() = default;                // ✔ virtual dtor zaroori
    virtual void draw() const = 0;
};
struct Circle : Shape { void draw() const override { cout << "  ○\n"; } };
struct Square : Shape { void draw() const override { cout << "  □\n"; } };

int main() {

    // Polymorphism: base pointer, derived objects
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>());
    shapes.push_back(make_unique<Square>());
    for (const auto& s : shapes) s->draw();

    // Custom deleter: FILE* ko fclose se band karo
    auto closer = [](FILE* f) { if (f) { fclose(f); cout << "  fclose\n"; } };
    {
        unique_ptr<FILE, decltype(closer)> file(fopen("demo_del.txt", "w"),
                                               closer);
        if (file) fputs("hi", file.get());
    }
    remove("demo_del.txt");
    return 0;
}

/*
 *  Output:
 *          ○
 *          □
 *          fclose
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 42.8 : enable_shared_from_this + common galtiyan                 │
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
    auto s2 = s->self();                     // ✔ same control block
    cout << "use_count = " << s.use_count() << endl;

    // ✘ GALAT: ek raw pointer se do shared_ptr
    //   int* raw = new int(5);
    //   shared_ptr<int> a(raw);
    //   shared_ptr<int> b(raw);   → dono delete karenge → CRASH
    // ✔ SAHI: make_shared, aur copy karo
    auto a = make_shared<int>(5);
    auto b = a;
    cout << "a/b count = " << a.use_count() << endl;
    return 0;
}

/*
 *  Output:
 *        use_count = 2
 *        a/b count = 2
 */
