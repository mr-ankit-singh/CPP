/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   CONTROL STATEMENTS  (Decision Making)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Control statement kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Normally code UPAR se NEECHE line-by-line chalta hai
 *  ✔ Control statements is flow ko badalte hain
 *  ✔ Condition ke hisaab se decide karte hain kaunsa code chale
 *
 *   TYPE                 STATEMENTS
 *   ───────────────────  ───────────────────────────────────────
 *   Decision (is file)   if, if-else, else-if ladder, nested if,
 *                        switch, ternary ( ? : )
 *   Loops (10.1)         for, while, do-while, range-for
 *   Jump  (10.2)         break, continue, goto, return
 *
 *  ✔ Condition ka result  bool  hota hai
 *        0          →  false
 *        non-zero   →  true   ( -5 bhi true hai! )
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  if STATEMENT                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        if (condition) {
 *            // condition true ho toh chalega
 *        }
 *
 *  ✔ Ek hi statement ho toh { } optional hai
 *  ⚠ Lekin hamesha { } lagao → bugs se bachoge
 *
 *        if (x > 0)
 *            cout << "A";
 *            cout << "B";     ← ye if ka hissa NAHI hai!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  if - else                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        if (condition) {
 *            // true
 *        } else {
 *            // false
 *        }
 *
 *  ✔ Dono mein se EK block zaroor chalega
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  else-if LADDER                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        if (c1)       { ... }
 *        else if (c2)  { ... }
 *        else if (c3)  { ... }
 *        else          { ... }   // koi bhi true nahi
 *
 *  ✔ Upar se check hota hai, PEHLA true block chalta hai,
 *    baaki sab skip
 *  ✔ Isliye order matter karta hai (bada range pehle mat likho)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  NESTED if                                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ if ke andar if
 *  ⚠ "Dangling else" → else hamesha SABSE PAAS wale if ka hota
 *    hai. { } lagao toh confusion nahi hogi
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  switch STATEMENT                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        switch (expression) {
 *            case value1:  ...;  break;
 *            case value2:  ...;  break;
 *            default:      ...;
 *        }
 *
 *  ✔ expression → sirf INTEGRAL type: int, char, enum, bool
 *  ⚠ float, double, string NAHI chalte
 *  ✔ case value → compile-time CONSTANT hona chahiye
 *  ⚠ break bhool gaye → agla case bhi chalega (FALL-THROUGH)
 *  ✔ Jaan-boojh kar fall-through → [[fallthrough]]; likho
 *  ✔ case ke andar variable banana ho → { } lagao
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  TERNARY OPERATOR  ( ? : )                                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        result = (condition) ? value_if_true : value_if_false;
 *
 *  ✔ Chhote if-else ka short form
 *  ✔ Ye EXPRESSION hai → value return karta hai
 *  ⚠ Zyada nested ternary → padhna mushkil, if-else use karo
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   7)  if / switch WITH INITIALIZER  (C++17)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        if (int x = getValue(); x > 10) { ... }
 *        switch (char c = read(); c) { ... }
 *
 *  ✔ Variable sirf if/else ke andar hi exist karta hai
 *  ✔ Scope chhota → bugs kam
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  if-else vs switch                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT              if-else                switch
 *   ─────────────────  ─────────────────────  ────────────────────
 *   Condition type     koi bhi bool           sirf ==, integral
 *   Range check        HAAN ( x > 10 )        NAHI
 *   string / float     HAAN                   NAHI
 *   Bahut saare cases  lamba ho jaata hai     saaf + tez (jump
 *                                             table ban sakti hai)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.1 : if statement                                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int age = 20;

    if (age >= 18) {
        cout << "Aap vote de sakte ho" << endl;
    }

    // non-zero = true
    int x = -5;
    if (x) {
        cout << "-5 bhi true hai" << endl;
    }

    if (0) {
        cout << "Ye kabhi print nahi hoga" << endl;
    }

    return 0;
}

/*
 *  Output:
 *        Aap vote de sakte ho
 *        -5 bhi true hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.2 : if-else  →  Even / Odd                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int n;
    cout << "Number daalo: ";
    cin >> n;

    if (n % 2 == 0) {
        cout << n << " EVEN hai" << endl;
    } else {
        cout << n << " ODD hai" << endl;
    }

    return 0;
}

/*
 *  Output:
 *        Number daalo: 7
 *        7 ODD hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.3 : else-if ladder  →  Grade calculator                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int marks;
    cout << "Marks (0-100): ";
    cin >> marks;

    // ⚠ Order: bada pehle. Agar  >= 40  pehle likhte toh
    //   95 marks wale ko bhi 'D' mil jaata
    if (marks < 0 || marks > 100)  cout << "Galat marks\n";
    else if (marks >= 90)          cout << "Grade A+\n";
    else if (marks >= 75)          cout << "Grade A\n";
    else if (marks >= 60)          cout << "Grade B\n";
    else if (marks >= 40)          cout << "Grade C\n";
    else                           cout << "Fail\n";

    return 0;
}

/*
 *  Output:
 *        Marks (0-100): 7
 *        Fail
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.4 : Nested if + dangling else                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int a = 15, b = 25, c = 10;

    // Teen numbers mein sabse bada (nested if)
    if (a > b) {
        if (a > c) cout << "Largest: " << a << endl;
        else       cout << "Largest: " << c << endl;
    } else {
        if (b > c) cout << "Largest: " << b << endl;
        else       cout << "Largest: " << c << endl;
    }

    // Dangling else → else PAAS wale if (y > 0) ka hai
    int x = -1, y = 5;
    if (x > 0)
        if (y > 0) cout << "dono positive\n";
        else       cout << "ye kabhi nahi chalega\n";
    cout << "(x > 0 false tha, isliye kuch print nahi hua)\n";

    return 0;
}

/*
 *  Output:
 *        Largest: 25
 *        (x > 0 false tha, isliye kuch print nahi hua)
 *
 *  ✔ -Wall ke saath compiler khud warning deta hai:
 *        "suggest explicit braces to avoid ambiguous 'else'"
 *    Yahi sabak hai → hamesha { } lagao
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.5 : switch  →  Calculator                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    double a = 10, b = 4;
    char op = '*';

    switch (op) {
        case '+':
            cout << a + b << endl;
            break;
        case '-':
            cout << a - b << endl;
            break;
        case '*':
            cout << a * b << endl;
            break;
        case '/':
            if (b != 0) cout << a / b << endl;
            else        cout << "Zero se divide nahi\n";
            break;
        default:
            cout << "Unknown operator\n";
    }

    return 0;
}

/*
 *  Output:
 *        40
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.6 : switch fall-through + grouped cases                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    // 1. Grouped cases → ek hi code kai values ke liye
    char ch = 'e';
    switch (ch) {
        case 'a': case 'e': case 'i': case 'o': case 'u':
            cout << ch << " vowel hai\n";
            break;
        default:
            cout << ch << " consonant hai\n";
    }

    // 2. Fall-through → break nahi hai toh neeche wale bhi chalte
    int level = 2;
    cout << "Level " << level << " ke rewards: ";
    switch (level) {
        case 3:  cout << "Gold ";    [[fallthrough]];
        case 2:  cout << "Silver ";  [[fallthrough]];
        case 1:  cout << "Bronze ";  break;
        default: cout << "kuch nahi";
    }
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        e vowel hai
 *        Level 2 ke rewards: Silver Bronze
 *
 *  ✔ [[fallthrough]] compiler ko batata hai ki break jaan-boojh
 *    kar nahi lagaya (warning nahi aayegi)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.7 : switch ke andar variable + enum                           │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

enum class Color { Red, Green, Blue };

int main() {

    Color c = Color::Green;

    switch (c) {
        case Color::Red: {
            // { } ke bina yahan variable banane par error aata
            int wavelength = 700;
            cout << "Red, " << wavelength << " nm\n";
            break;
        }
        case Color::Green: {
            int wavelength = 530;
            cout << "Green, " << wavelength << " nm\n";
            break;
        }
        case Color::Blue:
            cout << "Blue\n";
            break;
    }

    return 0;
}

/*
 *  Output:
 *        Green, 530 nm
 *
 *  ✔ enum ke saare cases likhe, default nahi → compiler warning
 *    deta hai agar koi naya enum value case mein na ho
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.8 : Ternary operator                                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

int main() {

    int a = 12, b = 30;

    int bigger = (a > b) ? a : b;
    cout << "Bada number : " << bigger << endl;

    // Expression hai → seedha cout mein bhi use
    int n = 7;
    cout << n << " is " << (n % 2 == 0 ? "even" : "odd") << endl;

    // Nested (sirf chhote cases mein)
    int marks = 55;
    string result = marks >= 75 ? "Distinction"
                  : marks >= 40 ? "Pass"
                  :               "Fail";
    cout << "Result      : " << result << endl;

    return 0;
}

/*
 *  Output:
 *        Bada number : 30
 *        7 is odd
 *        Result      : Pass
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.9 : if / switch with initializer (C++17)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {

    map<string, int> stock = {{"apple", 5}, {"mango", 0}};

    // it sirf is if-else ke andar exist karta hai
    if (auto it = stock.find("apple"); it != stock.end()) {
        cout << "apple stock : " << it->second << endl;
    } else {
        cout << "apple nahi mila\n";
    }
    // yahan 'it' use nahi kar sakte → scope khatam

    switch (int qty = stock["mango"]; qty) {
        case 0:  cout << "mango khatam\n"; break;
        default: cout << "mango: " << qty << endl;
    }

    return 0;
}

/*
 *  Output:
 *        apple stock : 5
 *        mango khatam
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 14.10 : Common galti →  =  vs  ==                                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int x = 5;

    // ✘ GALAT: if (x = 10)  → x ko 10 ASSIGN karta hai,
    //   result 10 (true) → hamesha chalega!
    // ✔ SAHI : if (x == 10)
    if (x == 10) cout << "x 10 hai\n";
    else         cout << "x 10 nahi hai, x = " << x << endl;

    // Floating point ko == se compare mat karo
    double d = 0.1 + 0.2;
    cout << boolalpha;
    cout << "0.1 + 0.2 == 0.3 ?  " << (d == 0.3) << endl;
    cout << "fark < 1e-9 ?       " << (d - 0.3 < 1e-9 && 0.3 - d < 1e-9)
         << endl;

    return 0;
}

/*
 *  Output:
 *        x 10 nahi hai, x = 5
 *        0.1 + 0.2 == 0.3 ?  false
 *        fark < 1e-9 ?       true
 */
