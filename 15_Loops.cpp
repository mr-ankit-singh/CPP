/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               LOOPS IN C++                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Loop kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek hi code ko BAAR BAAR chalana jab tak condition true ho
 *  ✔ 100 baar cout likhne ki jagah ek loop
 *
 *   LOOP          TYPE              KAB USE KAREIN
 *   ────────────  ────────────────  ─────────────────────────────
 *   for           entry-controlled  pata hai kitni baar chalana
 *   while         entry-controlled  pata nahi kitni baar
 *   do-while      exit-controlled   kam se kam EK baar chalana
 *   range-for     C++11             container ke har element par
 *
 *  ✔ Entry-controlled → pehle condition check, phir body
 *  ✔ Exit-controlled  → pehle body, phir condition check
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  for LOOP                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        for (initialization; condition; update) {
 *            // body
 *        }
 *
 *  Flow:
 *        init ──► condition? ──true──► body ──► update ──┐
 *                    │  ▲                                 │
 *                  false└─────────────────────────────────┘
 *                    ▼
 *                 loop khatam
 *
 *  ✔ Teeno parts optional:  for (;;) → infinite loop
 *  ✔ Comma se kai variables:  for (int i = 0, j = 10; i < j;
 *                                  ++i, --j)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  while LOOP                                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        while (condition) {
 *            // body
 *            // update yahin karna padta hai!
 *        }
 *
 *  ⚠ Update bhool gaye → INFINITE loop
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  do-while LOOP                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        do {
 *            // body
 *        } while (condition);      ← semicolon zaroori!
 *
 *  ✔ Body KAM SE KAM EK BAAR chalti hai (condition false ho tab bhi)
 *  ✔ Menu-driven programs ke liye best
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  RANGE-BASED for  (C++11)                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        for (type var : container) { ... }
 *
 *   TARIKA                    MATLAB
 *   ────────────────────────  ───────────────────────────────────
 *   for (int x : v)           COPY → badlav original par nahi
 *   for (int& x : v)          REFERENCE → original badlega
 *   for (const int& x : v)    sirf padhna, copy nahi (bade
 *                             objects ke liye best)
 *   for (auto& x : v)         type compiler khud nikale
 *
 *  ✔ Array, vector, string, map ... sab par chalta hai
 *  ✔ C++20: for (int i = 0; auto x : v)  → initializer bhi
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  NESTED LOOPS                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Loop ke andar loop → 2D data, patterns, matrix
 *  ✔ Outer 1 baar chale → inner POORA chalta hai
 *  ⚠ n × n iterations → O(n²) time, bade n par slow
 *  ✔ Patterns ke liye  ../Pattern Printing/  folder dekho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT                for          while        do-while
 *   ───────────────────  ───────────  ───────────  ──────────────
 *   Condition check      pehle        pehle        BAAD mein
 *   Min. iterations      0            0            1
 *   Init / update        ek line mein alag         alag
 *   Semicolon end mein   nahi         nahi         HAAN  ;
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.1 : for loop  →  basics                                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    // 1 se 5 tak
    for (int i = 1; i <= 5; i++)
        cout << i << " ";
    cout << endl;

    // Ulta: 10 se 0 tak, 2 ka step
    for (int i = 10; i >= 0; i -= 2)
        cout << i << " ";
    cout << endl;

    // Do variables ek saath
    for (int i = 0, j = 5; i < j; ++i, --j)
        cout << "(" << i << "," << j << ") ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        1 2 3 4 5
 *        10 8 6 4 2 0
 *        (0,5) (1,4) (2,3)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.2 : for loop  →  sum, factorial, table                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int n = 5;

    int sum = 0;
    for (int i = 1; i <= n; ++i) sum += i;
    cout << "Sum 1.." << n << "   = " << sum << endl;

    long long fact = 1;
    for (int i = 2; i <= n; ++i) fact *= i;
    cout << "Factorial " << n << " = " << fact << endl;

    cout << "Table of " << n << ":\n";
    for (int i = 1; i <= 10; ++i)
        cout << "   " << n << " x " << i << " = " << n * i << endl;

    return 0;
}

/*
 *  Output:
 *        Sum 1..5   = 15
 *        Factorial 5 = 120
 *        Table of 5:
 *           5 x 1 = 5
 *           ...
 *           5 x 10 = 50
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.3 : while loop  →  digits ulta karna                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    // Kitni baar chalega pehle se pata nahi → while
    int num = 12345, reversed = 0, digits = 0;

    int temp = num;
    while (temp > 0) {
        int last = temp % 10;          // aakhri digit
        reversed = reversed * 10 + last;
        temp /= 10;                    // update (zaroori!)
        ++digits;
    }

    cout << "Number   : " << num      << endl;
    cout << "Reversed : " << reversed << endl;
    cout << "Digits   : " << digits   << endl;

    return 0;
}

/*
 *  Output:
 *        Number   : 12345
 *        Reversed : 54321
 *        Digits   : 5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.4 : do-while  →  kam se kam ek baar                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int i = 100;

    // Condition shuru se false, phir bhi EK baar chala
    do {
        cout << "do-while body chali, i = " << i << endl;
    } while (i < 10);

    // while mein ek baar bhi nahi chalega
    while (i < 10) {
        cout << "ye kabhi print nahi hoga\n";
    }

    return 0;
}

/*
 *  Output:
 *        do-while body chali, i = 100
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.5 : do-while  →  Menu driven program                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int choice;
    int balance = 1000;

    do {
        cout << "\n1. Balance  2. Deposit 500  0. Exit\nChoice: ";
        if (!(cin >> choice)) break;       // input khatam → bahar

        switch (choice) {
            case 1:  cout << "Balance: " << balance << endl; break;
            case 2:  balance += 500; cout << "Done\n";        break;
            case 0:  cout << "Bye!\n";                        break;
            default: cout << "Galat choice\n";
        }
    } while (choice != 0);

    return 0;
}

/*
 *  Output (input: 1 2 1 0):
 *        Choice: Balance: 1000
 *        Choice: Done
 *        Choice: Balance: 1500
 *        Choice: Bye!
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.6 : Range-based for  (copy vs reference)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<int> v = {1, 2, 3, 4};

    // Copy → original nahi badla
    for (int x : v) x *= 10;
    cout << "copy ke baad      : ";
    for (int x : v) cout << x << " ";
    cout << endl;

    // Reference → original badal gaya
    for (int& x : v) x *= 10;
    cout << "reference ke baad : ";
    for (const int& x : v) cout << x << " ";
    cout << endl;

    // String ke har character par
    string word = "hello";
    for (char& ch : word) ch = toupper(ch);
    cout << "uppercase         : " << word << endl;

    // Array par bhi
    int arr[] = {5, 10, 15};
    int total = 0;
    for (auto a : arr) total += a;
    cout << "array total       : " << total << endl;

    return 0;
}

/*
 *  Output:
 *        copy ke baad      : 1 2 3 4
 *        reference ke baad : 10 20 30 40
 *        uppercase         : HELLO
 *        array total       : 30
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.7 : Nested loops  →  multiplication grid                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iomanip>
using namespace std;

int main() {

    for (int row = 1; row <= 5; ++row) {          // outer
        for (int col = 1; col <= 5; ++col) {      // inner
            cout << setw(4) << row * col;
        }
        cout << endl;                             // har row ke baad
    }

    return 0;
}

/*
 *  Output:
 *           1   2   3   4   5
 *           2   4   6   8  10
 *           3   6   9  12  15
 *           4   8  12  16  20
 *           5  10  15  20  25
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.8 : Nested loop  →  prime numbers 1-50                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    cout << "Primes: ";
    for (int n = 2; n <= 50; ++n) {
        bool isPrime = true;

        // sirf sqrt(n) tak check karna kaafi hai → i * i <= n
        for (int i = 2; i * i <= n; ++i) {
            if (n % i == 0) { isPrime = false; break; }
        }

        if (isPrime) cout << n << " ";
    }
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        Primes: 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 15.9 : Infinite loop + common galtiyan                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

int main() {

    // 1. Infinite loop → andar break se rokna padta hai
    int count = 0;
    for (;;) {                       // while (true) bhi same
        if (++count == 3) break;
    }
    cout << "for(;;) " << count << " baar chala\n";

    // 2. ⚠ Semicolon galti:  for (int i = 0; i < 3; i++);
    //    → khaali body, neeche ka block sirf ek baar chalega

    // 3. ⚠ Off-by-one: i <= size  → array ke bahar!
    vector<int> v = {1, 2, 3};
    for (size_t i = 0; i < v.size(); ++i)     // <  sahi hai
        cout << v[i] << " ";
    cout << endl;

    // 4. ⚠ unsigned ulta loop: for (size_t i = n-1; i >= 0; --i)
    //    → size_t kabhi negative nahi → INFINITE. Aise likho:
    for (size_t i = v.size(); i-- > 0; )
        cout << v[i] << " ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        for(;;) 3 baar chala
 *        1 2 3
 *        3 2 1
 */
