/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               TIME (<chrono>)  &  RANDOM NUMBERS (<random>)               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART A :  <chrono>                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  3 basic cheezein:
 *  ────────────────────────────────────────────────────────────────────────────
 *   CONCEPT       MATLAB                       EXAMPLE
 *   ────────────  ───────────────────────────  ──────────────────
 *   duration      kitna samay (time span)      5s, 200ms
 *   time_point    kis waqt (ek pal)            abhi ka time
 *   clock         time_point dene wala         system_clock ...
 *
 *   CLOCK              KAB USE
 *   ─────────────────  ─────────────────────────────────────────
 *   system_clock       asli date / time (wall clock), badal
 *                      sakta hai (user ne time change kiya)
 *   steady_clock       TIME MEASURE karne ke liye ✔ (kabhi
 *                      peeche nahi jaata)
 *   high_resolution    aksar steady_clock ka hi alias
 *
 *  Durations:
 *        std::chrono::nanoseconds / microseconds / milliseconds
 *        seconds / minutes / hours / days (C++20)
 *        using namespace std::chrono_literals;
 *        auto t = 2s + 500ms;          // literals ✔
 *
 *  Convert:
 *        duration_cast<milliseconds>(d).count()
 *
 *  C++20: calendar + time zones
 *        year_month_day, 2026y/11/13, zoned_time ...
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   PART B :  <random>                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ⚠ rand() % N  → purana, poor quality, bias, thread-unsafe
 *  ✔ <random> = ENGINE (random bits) + DISTRIBUTION (shape)
 *
 *        std::random_device rd;                    // seed source
 *        std::mt19937 gen(rd());                   // engine
 *        std::uniform_int_distribution<> dist(1, 6);
 *        int dice = dist(gen);                     // 1..6
 *
 *   DISTRIBUTION                      KAAM
 *   ────────────────────────────────  ─────────────────────────────
 *   uniform_int_distribution(a, b)    a..b barabar chance
 *   uniform_real_distribution(a, b)   a..b decimal
 *   normal_distribution(mean, sd)     bell curve (height, marks)
 *   bernoulli_distribution(p)         true with probability p
 *   discrete_distribution{w...}       weighted choice
 *   poisson / exponential ...         statistics
 *
 *  ✔ Engine ek baar banao, baar baar use karo (har baar naya
 *    mt19937 mat banao)
 *  ✔ Same seed → same sequence (testing / games mein replay)
 *  ✔ std::shuffle(v.begin(), v.end(), gen)  → random order
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 48.1 : Code ka time measure karna                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
using namespace std;
using namespace std::chrono;

int main() {

    vector<int> v(2'000'000);
    for (size_t i = 0; i < v.size(); ++i) v[i] = (i * 7919) % 100003;

    auto start = steady_clock::now();            // ✔ steady
    sort(v.begin(), v.end());
    auto end   = steady_clock::now();

    auto d = end - start;
    cout << "sort time: "
         << duration_cast<milliseconds>(d).count() << " ms  ("
         << duration_cast<microseconds>(d).count() << " us)\n";
    return 0;
}

/*
 *  Output (machine par depend):
 *        sort time: 95 ms  (95321 us)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 48.2 : Durations + literals + sleep                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <chrono>
#include <thread>
using namespace std;
using namespace std::chrono;
using namespace std::chrono_literals;

int main() {

    auto total = 1h + 30min + 45s;               // literals
    cout << "total seconds : " << duration_cast<seconds>(total).count()
         << endl;
    cout << "in minutes    : " << duration_cast<minutes>(total).count()
         << endl;

    duration<double> fractional = 1500ms;        // seconds (double)
    cout << "1500ms        = " << fractional.count() << " s\n";

    auto t0 = steady_clock::now();
    this_thread::sleep_for(50ms);
    auto slept = duration_cast<milliseconds>(steady_clock::now() - t0);
    cout << "slept ~50ms ? " << (slept >= 50ms ? "haan" : "nahi") << endl;
    return 0;
}

/*
 *  Output:
 *        total seconds : 5445
 *        in minutes    : 90
 *        1500ms        = 1.5 s
 *        slept ~50ms ? haan
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 48.3 : Current date / time (system_clock)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
using namespace std;
using namespace std::chrono;

int main() {

    auto now = system_clock::now();
    time_t t = system_clock::to_time_t(now);

    cout << "Now      : " << put_time(localtime(&t), "%d-%m-%Y %H:%M:%S")
         << endl;

    // C++20 calendar
    auto today = floor<days>(now);
    year_month_day ymd{today};
    cout << "Year     : " << static_cast<int>(ymd.year()) << endl;
    cout << "Month    : " << static_cast<unsigned>(ymd.month()) << endl;
    cout << "Day      : " << static_cast<unsigned>(ymd.day()) << endl;

    auto epochSec = duration_cast<seconds>(now.time_since_epoch()).count();
    cout << "Epoch s  : " << epochSec << "  (1 Jan 1970 se)\n";
    return 0;
}

/*
 *  Output (aaj ke hisaab se):
 *        Now      : 13-11-2026 23:55:10
 *        Year     : 2026
 *        Month    : 11
 *        Day      : 13
 *        Epoch s  : 1794600910  (1 Jan 1970 se)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 48.4 : Random integers (dice) + rand() ka farak                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <random>
using namespace std;

int main() {

    random_device rd;                         // hardware seed
    mt19937 gen(rd());                        // Mersenne Twister
    uniform_int_distribution<int> dice(1, 6);

    cout << "10 dice rolls: ";
    for (int i = 0; i < 10; ++i) cout << dice(gen) << " ";
    cout << endl;

    // Frequency check → roughly barabar
    int count[7] = {};
    for (int i = 0; i < 60000; ++i) count[dice(gen)]++;
    for (int f = 1; f <= 6; ++f)
        cout << f << " → " << count[f] << "  ";
    cout << endl;
    return 0;
}

/*
 *  Output (random):
 *        10 dice rolls: 4 1 6 6 2 3 5 1 4 2
 *        1 → 10021  2 → 9987  3 → 10012  4 → 9965  5 → 10040  6 → 9975
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 48.5 : Real, normal, bernoulli distributions                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <random>
#include <iomanip>
using namespace std;

int main() {

    mt19937 gen(42);                          // fixed seed → same output

    uniform_real_distribution<double> price(10.0, 20.0);
    cout << fixed << setprecision(2);
    cout << "price   : " << price(gen) << ", " << price(gen) << endl;

    normal_distribution<double> height(170.0, 8.0);   // mean, sd
    double sum = 0;
    for (int i = 0; i < 10000; ++i) sum += height(gen);
    cout << "avg height (10k) ≈ " << sum / 10000 << " cm\n";

    bernoulli_distribution coin(0.5);
    int heads = 0;
    for (int i = 0; i < 1000; ++i) heads += coin(gen);
    cout << "heads in 1000 flips ≈ " << heads << endl;
    return 0;
}

/*
 *  Output (seed 42 → is compiler par har baar same):
 *        price   : 17.97, 11.83
 *        avg height (10k) ≈ 170.06 cm
 *        heads in 1000 flips ≈ 486
 *
 *  ⚠ mt19937 ka sequence standard hai, lekin distributions ka
 *    algorithm compiler-specific → MSVC par numbers alag aa
 *    sakte hain
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 48.6 : shuffle, weighted choice, random string                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <random>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    mt19937 gen(random_device{}());

    vector<int> cards = {1, 2, 3, 4, 5, 6, 7, 8};
    shuffle(cards.begin(), cards.end(), gen);
    cout << "shuffled : ";
    for (int c : cards) cout << c << " ";
    cout << endl;

    // Weighted: common 70%, rare 25%, legendary 5%
    discrete_distribution<int> loot({70, 25, 5});
    const char* names[] = {"common", "rare", "legendary"};
    int got[3] = {};
    for (int i = 0; i < 10000; ++i) got[loot(gen)]++;
    for (int i = 0; i < 3; ++i) cout << names[i] << "=" << got[i] << " ";
    cout << endl;

    // Random password
    const string chars = "abcdefghijkmnpqrstuvwxyz23456789";
    uniform_int_distribution<size_t> pick(0, chars.size() - 1);
    string pass;
    for (int i = 0; i < 10; ++i) pass += chars[pick(gen)];
    cout << "password : " << pass << endl;
    return 0;
}

/*
 *  Output (random):
 *        shuffled : 5 2 8 1 7 3 6 4
 *        common=6988 rare=2513 legendary=499
 *        password : k7mqz2xr9a
 */
