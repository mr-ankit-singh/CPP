/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                      INPUT / OUTPUT OPERATORS IN C++                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                    OUTPUT  →  cout                                       │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Syntax:
 *        cout << statement(s) ;
 *
 *  ✔ <<  : Insertion Operator (Output/Put Operator)
 *  ✔ cout : Console Output Object  (c = console, out = output)
 *  ✔ Screen pe text/value print karne ke liye use hota hai
 *  ✔ <iostream> header file mein defined hai
 *
 *  Special Characters:
 *  ┌─────────────┬────────────────────────────────────┐
 *  │  Symbol     │  Kaam                              │
 *  ├─────────────┼────────────────────────────────────┤
 *  │  \n         │  New line (neeche jaao)            │
 *  │  \t         │  Tab space                         │
 *  │  \b         │  Backspace                         │
 *  │  \r         │  Line ke shuru par wapas           │
 *  │  \\         │  Backslash print                   │
 *  │  \"  \'     │  Quotes print                      │
 *  │  \a         │  Beep (alert)                      │
 *  │  endl       │  New line + buffer flush karta hai │
 *  └─────────────┴────────────────────────────────────┘
 *
 *  ✔ endl vs \n:
 *        endl → har baar buffer FLUSH (disk/screen par likhna)
 *             → loop mein slow
 *        \n   → sirf new line → FAST ✔ (zyada output ho tab)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │              4 STANDARD STREAMS                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   STREAM   KAAM                          BUFFERED?
 *   ───────  ────────────────────────────  ─────────────────────
 *   cin      keyboard input                 HAAN
 *   cout     normal output                  HAAN
 *   cerr     error messages                 NAHI (turant dikhe)
 *   clog     log messages                   HAAN
 *
 *  ✔ cerr / clog bhi screen par hi aate hain, lekin alag
 *    "channel" par → file mein redirect karte waqt alag kar sakte
 *        prog.exe > out.txt 2> err.txt
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                     INPUT  →  cin                                        │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Syntax:
 *        cin >> variable ;
 *
 *  ✔ >>  : Extraction Operator (Input/Get Operator)
 *  ✔ cin : Console Input Object  (c = console, in = input)
 *  ✔ Keyboard se data read karne ke liye use hota hai
 *  ✔ cin whitespace (space/tab/enter) pe ruk jaata hai ← important!
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                        STRING INPUT  →  getline()                        │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Syntax:
 *        getline(cin, variableName) ;
 *
 *  ✔ cin >> sirf ek word leta hai (space pe ruk jaata hai)
 *  ✔ getline() poori line leta hai (spaces ke saath) ← best for strings
 *  ✔ Jab bhi pura naam ya sentence lena ho → getline() use karo
 *
 *  Example:
 *        string name;
 *        getline(cin, name);   // "Ankit Singh" → poora lega
 *        cin >> name;          // "Ankit Singh" → sirf "Ankit" lega
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │            CASCADING OF I/O OPERATORS                                    │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Ek hi statement mein multiple >> ya << ka use → Cascading kehte hain
 *
 *  Output Cascading:
 *        cout << "Name: " << name << " Age: " << age;
 *
 *  Input Cascading:
 *        cin >> a >> b >> c;
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │          OUTPUT FORMATTING  →  <iomanip>                                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   MANIPULATOR          KAAM                          CHALTA HAI
 *   ───────────────────  ────────────────────────────  ──────────
 *   setw(n)              agle item ki width n          sirf AGLE
 *   setfill('c')         khaali jagah c se bharo       hamesha
 *   left / right         alignment                     hamesha
 *   setprecision(n)      n significant digits          hamesha
 *   fixed                decimal ke baad n digits      hamesha
 *   scientific           1.23e+05 format               hamesha
 *   boolalpha            true/false (1/0 nahi)         hamesha
 *   hex / oct / dec      number base                   hamesha
 *   showpos              + sign dikhao                 hamesha
 *   showpoint            .0 bhi dikhao                 hamesha
 *
 *  ✔ "hamesha" wale manipulators stream par CHIPAK jaate hain →
 *    wapas normal karne ke liye: dec, noboolalpha, defaultfloat
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │          GALAT INPUT  &  cin KI STATE                                    │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ int maanga aur user ne "abc" diya → cin FAIL ho jaata hai
 *    → variable 0 ho jaata hai, aage ka saara input ruk jaata hai
 *
 *        if (!(cin >> n)) {               // fail check
 *            cin.clear();                 // error flag hatao
 *            cin.ignore(1000, '\n');      // kharab input phenko
 *        }
 *
 *   FUNCTION                 KAAM
 *   ───────────────────────  ──────────────────────────────────
 *   cin.fail()               pichla input fail hua?
 *   cin.clear()              error flags reset
 *   cin.ignore(n, '\n')      n chars ya newline tak skip
 *   cin.get(ch)              ek char (space bhi)
 *   cin.peek()               agla char dekho (nikaalo mat)
 *   while (cin >> x)         EOF (Ctrl+Z / Ctrl+D) tak padho
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │          FAST I/O  (competitive programming)                             │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        ios::sync_with_stdio(false);   // C stdio se sync band
 *        cin.tie(nullptr);              // cin se pehle cout flush band
 *                                       
 *  ⚠ Iske baad printf/scanf aur cout/cin MIX mat karo
 *
 *  ✔ C-style I/O bhi chalta hai:  printf("%d", x);  scanf("%d", &x);
 *  ✔ C++23:  std::print("x = {}\n", x);   (44 file ka format)
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Basic Input / Output
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int lang;

    // Output → screen pe print karna
    cout << "I am learning C++" << endl;

    // Input → user se value lena
    cout << "How many languages have you learned? : ";
    cin >> lang;
    cout << "You have learned: " << lang << " languages" << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Cascading of I/O Operators
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int sum, avg;

    // Input Cascading → ek line mein 2 values lo
    cout << "Enter the value of Sum and Average: " << endl;
    cin >> sum >> avg;

    // Output Cascading → ek line mein sab print karo
    cout << "Sum: " << sum << " | " << "Average: " << avg << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : cin vs getline() → Difference
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

int main() {

    string firstName, fullName;

    // cin → sirf pehla word lega (space pe rukta hai)
    cout << "Enter first name only: ";
    cin >> firstName;
    cout << "First Name: " << firstName << endl;

    cin.ignore(); // ← buffer clear karna zaroori hai getline se pehle

    // getline() → poori line lega (spaces ke saath)
    cout << "Enter your full name: ";
    getline(cin, fullName);
    cout << "Full Name: " << fullName << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Multiple Inputs with getline()
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>
using namespace std;

int main() {

    string name, city;
    int age;

    cout << "Enter your name: ";
    getline(cin, name);

    cout << "Enter your age: ";
    cin >> age;

    cin.ignore(); // ← int ke baad getline use karne se pehle ignore karo

    cout << "Enter your city: ";
    getline(cin, city);

    // Output
    cout << "\n── Your Details ──" << endl;
    cout << "Name : " << name << endl;
    cout << "Age  : " << age  << endl;
    cout << "City : " << city << endl;

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Output formatting → <iomanip>
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <iomanip>
using namespace std;

int main() {

    // Table → setw + left/right
    cout << left  << setw(10) << "Item"
         << right << setw(8)  << "Price" << endl;
    cout << setfill('-') << setw(18) << "" << setfill(' ') << endl;
    cout << left  << setw(10) << "Pen"
         << right << setw(8)  << 10 << endl;
    cout << left  << setw(10) << "Notebook"
         << right << setw(8)  << 120 << endl;

    // Decimal control
    double pi = 3.14159265;
    cout << "\ndefault         : " << pi << endl;
    cout << "setprecision(3) : " << setprecision(3) << pi << endl;
    cout << "fixed + 2       : " << fixed << setprecision(2) << pi
         << endl;
    cout << "scientific      : " << scientific << 123456.789 << endl;
    cout << defaultfloat;                      // wapas normal

    // Other flags
    cout << "boolalpha       : " << boolalpha << true << endl;
    cout << "hex / oct       : " << hex << 255 << " / " << oct << 8
         << dec << endl;
    cout << "showpos         : " << showpos << 42 << noshowpos << endl;
    cout << "zero pad        : " << setfill('0') << setw(5) << 42
         << setfill(' ') << endl;

    return 0;
}

/*
 *  Output:
 *        Item         Price
 *        ------------------
 *        Pen             10
 *        Notebook       120
 *
 *        default         : 3.14159
 *        setprecision(3) : 3.14
 *        fixed + 2       : 3.14
 *        scientific      : 1.23e+05
 *        boolalpha       : true
 *        hex / oct       : ff / 10
 *        showpos         : +42
 *        zero pad        : 00042
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : cerr, clog aur endl vs \n
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    cout << "Normal output (cout)" << endl;
    cerr << "Error message (cerr) → turant dikhta hai" << endl;
    clog << "Log message (clog)" << endl;

    // \n fast hai, endl har baar flush karta hai
    for (int i = 1; i <= 3; ++i) cout << "line " << i << '\n';
    cout << flush;                       // manually flush bhi kar sakte

    return 0;
}

/*
 *  Output (screen par teeno dikhte hain):
 *        Normal output (cout)
 *        Error message (cerr) → turant dikhta hai
 *        Log message (clog)
 *        line 1
 *        line 2
 *        line 3
 *
 *  ✔ Terminal mein:  prog.exe 2> errors.txt  → cerr / clog
 *    file mein chale jaayenge, cout screen par rahega
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Input validation (galat input handle karna)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <limits>
using namespace std;

int main() {

    int age;
    while (true) {
        cout << "Age daalo (number): ";
        if (cin >> age && age > 0 && age < 150) break;   // sahi input

        if (cin.eof()) { cout << "\ninput khatam\n"; return 1; }
        cout << "\n✘ Galat input, dobara try karo\n";
        cin.clear();                                       // flag hatao
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // phenko
    }
    cout << "\nAge = " << age << endl;
    return 0;
}

/*
 *  Output (input: abc  -5  25):
 *        Age daalo (number):
 *        ✘ Galat input, dobara try karo
 *        Age daalo (number):
 *        ✘ Galat input, dobara try karo
 *        Age daalo (number):
 *        Age = 25
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : EOF tak input padhna + fast I/O
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    ios::sync_with_stdio(false);        // fast I/O
    cin.tie(nullptr);

    // Jab tak number milte rahein (Ctrl+Z Enter → Windows,
    // Ctrl+D → Linux se input band karo)
    int x, count = 0;
    long long sum = 0;
    cout << "Numbers daalo (khatam karne ke liye Ctrl+Z):\n";
    while (cin >> x) {
        sum += x;
        ++count;
    }
    cout << "Count = " << count << ", Sum = " << sum << '\n';
    return 0;
}

/*
 *  Output (input: 10 20 30 ^Z):
 *        Numbers daalo (khatam karne ke liye Ctrl+Z):
 *        Count = 3, Sum = 60
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : C-style printf / scanf (jaankari ke liye)
// ─────────────────────────────────────────────────────────────────────────────

#include <cstdio>

int main() {

    int    n = 42;
    double d = 3.14159;
    char   name[] = "Ankit";

    printf("int    : %d\n", n);
    printf("double : %.2f\n", d);           // 2 decimal
    printf("string : %s\n", name);
    printf("char   : %c\n", 'A');
    printf("hex    : %x\n", 255);
    printf("width  : [%5d] [%-5d]\n", n, n);  // right / left align

    // scanf("%d", &n);   ← & zaroori (address chahiye)
    return 0;
}

/*
 *  Output:
 *        int    : 42
 *        double : 3.14
 *        string : Ankit
 *        char   : A
 *        hex    : ff
 *        width  : [   42] [42   ]
 *
 *   FORMAT   TYPE
 *   ───────  ─────────────────
 *   %d       int
 *   %lld     long long
 *   %f/%lf   double (printf / scanf)
 *   %c       char
 *   %s       C-string
 *   %x       hex
 */
