/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║             JUMP STATEMENTS  (break, continue, goto, return)              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Jump statement kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Program ke control ko SEEDHA kisi aur jagah bhej dete hain
 *
 *   STATEMENT   KAAM
 *   ──────────  ──────────────────────────────────────────────
 *   break       loop / switch se TURANT bahar
 *   continue    is iteration ka baaki hissa SKIP, agla shuru
 *   goto        kisi label par jump (avoid karo)
 *   return      function se bahar (value ke saath ya bina)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  break                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Sabse ANDAR wale loop / switch se hi bahar nikalta hai
 *  ⚠ Nested loop mein outer loop chalta rehta hai
 *        → flag variable, function + return, ya goto use karo
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  continue                                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Loop band NAHI hota, sirf current round skip
 *  ✔ for mein → seedha UPDATE part par jaata hai
 *  ⚠ while mein → update continue se PEHLE karo,
 *    warna infinite loop
 *  ⚠ switch mein continue ka matlab nahi (loop ke andar ho
 *    tabhi chalega)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  goto                                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        goto label;
 *        ...
 *        label:  statement;
 *
 *  ⚠ "Spaghetti code" banata hai → padhna mushkil
 *  ✔ Sirf ek jagah theek maana jaata hai: deeply nested loops
 *    se ek saath bahar nikalna
 *  ⚠ Variable ke initialization ke upar se jump NAHI kar sakte
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  return                                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Function turant khatam, caller ke paas wapas
 *  ✔ void function →  return;   (value nahi)
 *  ✔ Early return → "guard clause", nesting kam hoti hai
 *  ✔ main() mein  return 0  → program successful
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 16.1 : break  →  pehla match milte hi ruko                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int arr[] = {4, 8, 15, 16, 23, 42};
    int target = 16;
    int foundAt = -1;

    for (int i = 0; i < 6; ++i) {
        cout << "checking index " << i << endl;
        if (arr[i] == target) {
            foundAt = i;
            break;                     // aage check karna bekaar
        }
    }

    cout << target << " mila index " << foundAt << " par\n";
    return 0;
}

/*
 *  Output:
 *        checking index 0
 *        checking index 1
 *        checking index 2
 *        checking index 3
 *        16 mila index 3 par
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 16.2 : continue  →  odd numbers skip                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    cout << "Even (for)   : ";
    for (int i = 1; i <= 10; ++i) {
        if (i % 2 != 0) continue;     // odd → skip
        cout << i << " ";
    }
    cout << endl;

    // while mein update PEHLE karo
    cout << "Even (while) : ";
    int i = 0;
    while (i < 10) {
        ++i;                          // ✔ continue se pehle
        if (i % 2 != 0) continue;
        cout << i << " ";
    }
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        Even (for)   : 2 4 6 8 10
 *        Even (while) : 2 4 6 8 10
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 16.3 : Nested loop se bahar → 3 tarike                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// Tarika 3: function + return (sabse saaf)
bool findPair(int target, int& x, int& y) {
    for (x = 1; x <= 9; ++x)
        for (y = 1; y <= 9; ++y)
            if (x * y == target) return true;
    return false;
}

int main() {

    int target = 42;

    // Tarika 1: flag variable
    bool found = false;
    for (int i = 1; i <= 9 && !found; ++i)
        for (int j = 1; j <= 9; ++j)
            if (i * j == target) {
                cout << "flag   : " << i << " x " << j << endl;
                found = true;
                break;
            }

    // Tarika 2: goto (yahi ek jagah acceptable hai)
    for (int i = 1; i <= 9; ++i)
        for (int j = 1; j <= 9; ++j)
            if (i * j == target) {
                cout << "goto   : " << i << " x " << j << endl;
                goto done;
            }
done:

    int x, y;
    if (findPair(target, x, y))
        cout << "return : " << x << " x " << y << endl;

    return 0;
}

/*
 *  Output:
 *        flag   : 6 x 7
 *        goto   : 6 x 7
 *        return : 6 x 7
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 16.4 : goto  →  basic (sirf samajhne ke liye)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int n = 1;

start:                               // label
    cout << n << " ";
    ++n;
    if (n <= 5) goto start;          // loop jaisa (but avoid!)
    cout << endl;

    cout << "✔ Same kaam for loop se zyada saaf hota hai\n";
    return 0;
}

/*
 *  Output:
 *        1 2 3 4 5
 *        ✔ Same kaam for loop se zyada saaf hota hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 16.5 : return  →  early return (guard clause)                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

// ✘ Bina early return → gehri nesting
// ✔ Early return → galat cases pehle hi bahar
string checkAge(int age) {
    if (age < 0)   return "Invalid age";
    if (age < 18)  return "Minor";
    if (age < 60)  return "Adult";
    return "Senior citizen";
}

void printPositive(int n) {
    if (n <= 0) return;              // void function → return;
    cout << "Positive: " << n << endl;
}

int main() {

    for (int a : {-3, 10, 30, 70})
        cout << a << " → " << checkAge(a) << endl;

    printPositive(-5);               // kuch print nahi
    printPositive(8);

    return 0;
}

/*
 *  Output:
 *        -3 → Invalid age
 *        10 → Minor
 *        30 → Adult
 *        70 → Senior citizen
 *        Positive: 8
 */
