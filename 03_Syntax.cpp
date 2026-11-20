/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                        STRUCTURE OF A C++ PROGRAM                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │            LINE BY LINE EXPLANATION                                      │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Line 1 → #include <iostream>
 *            ✔ Ek header file library hai
 *            ✔ Input/Output objects use karne deta hai (cin, cout)
 *            ✔ Header files program mein extra functionality add karti hain
 *
 *  Line 2 → using namespace std;
 *            ✔ Standard library ke objects aur variables
 *              directly use kar sakte hain bina std:: likhe
 *            ✔ Bina iske likhna padta → std::cout, std::cin
 *            ✔ Iske saath → sirf cout, cin likhna kaafi hai
 *
 *  Line 3 → int main() { }
 *            ✔ Har C++ program mein hona zaroori hai
 *            ✔ Yeh ek function hai
 *            ✔ Curly brackets { } ke andar ka code execute hota hai
 *            ✔ Program yahi se start hota hai → Entry Point
 *
 *  Line 4 → cout << "Hello World!";
 *            ✔ cout → "see-out" bola jaata hai
 *            ✔ Screen pe text/value print karta hai
 *            ✔ << → Insertion (Output) Operator
 *
 *  Line 5 → return 0;
 *            ✔ main() function ko end karta hai
 *            ✔ 0 matlab → program successfully complete hua
 *            ✔ 1 matlab → koi error aayi
 *
 *  Line 6 → }  (Closing bracket)
 *            ✔ main() function ka closing bracket
 *            ✔ Bhoolna nahi chahiye ← common mistake!
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                  IMPORTANT RULES                                         │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Compiler white spaces ignore karta hai
 *  ✔ Har C++ statement semicolon ( ; ) se end hota hai ← must!
 *  ✔ C++ case-sensitive hai → cout ≠ Cout ≠ COUT
 *  ✔ Program hamesha main() se execute hona start hota hai
 *  ✔ Ek program mein sirf EK main() hota hai
 *  ✔ main() mein return 0 na likho toh compiler khud 0 maan
 *    leta hai (sirf main ke liye ye chhoot hai)
 *  ✔ Block { } → kai statements ka group (scope bhi banata hai)
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         main() KE 2 VALID TARIKE                                         │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        int main() { ... }
 *        int main(int argc, char* argv[]) { ... }
 *
 *  ✔ argc → command line arguments ki ginti (program naam bhi)
 *  ✔ argv → arguments ka array (argv[0] = program ka naam)
 *  ✔ Detail → 29_CommandLineArguments.cpp
 *  ⚠ void main()  → standard C++ mein GALAT hai
 *
 *   RETURN VALUE   MATLAB
 *   ─────────────  ─────────────────────────────────────────────
 *   0              success  (EXIT_SUCCESS)
 *   non-zero       error    (EXIT_FAILURE = 1)
 *   ✔ Terminal mein check:  echo $?  (Linux)  /  %errorlevel%
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         COMPILE  &  RUN  (terminal se)                                   │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *        g++ hello.cpp -o hello        // compile → hello.exe
 *        ./hello                       // run (Windows: hello)
 *        g++ -std=c++20 -Wall hello.cpp -o hello   // recommended
 *
 *  ✔ Source code (.cpp) → Compiler → Machine code (.exe)
 *  ✔ Detail → 34_CompilationAndLinking.cpp
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │                 using namespace std  →  KAB AVOID KAREIN                 │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ✔ Chhote programs / practice  → theek hai
 *  ⚠ Header files / bade projects → mat likho, name clash ho
 *    sakta hai (apna "count" ya "max" std wale se takra jaata)
 *  ✔ Beech ka tarika:  using std::cout;  using std::endl;
 *  ✔ Detail → 32_Namespaces.cpp
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │         HEADER FILE  →  2 TYPES                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *   TYPE 1 → Specific Header File  (Recommended)
 *            Sirf wahi library include karo jo chahiye
 *
 *            #include <iostream>   → cin, cout ke liye
 *            #include <string>     → string ke liye
 *            #include <cmath>      → maths ke liye
 *
 *
 *   TYPE 2 → #include <bits/stdc++.h>  (Shortcut)
 *            Ek hi line mein saari libraries include ho jaati hain
 *            Competitive programming mein commonly use hota hai
 *
 *            ⚠ Note: Yeh GCC compiler pe kaam karta hai
 *                    MSVC (Visual Studio) pe nahi chalta
 *                    Production code mein avoid karo
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Basic C++ Program Structure
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>          // Header file → cin, cout ke liye
using namespace std;         // std:: likhne ki zaroorat nahi

int main() {                 // Entry point → program yahan se shuru

    cout << "Hello World!";  // Screen pe print karo
    return 0;                // Program successfully end karo

}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : bits/stdc++.h  →  Shortcut
// ─────────────────────────────────────────────────────────────────────────────

#include <bits/stdc++.h>     // Saari libraries ek saath include
using namespace std;

int main() {

    cout << "Saari libraries ek line mein!" << endl;
    // Yahan koi bhi library use kar sakte ho bina include kiye
    return 0;

}


/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              COMMENTS IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Comment kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Compiler comments ko IGNORE karta hai
 *  ✔ Sirf programmer ke padhne ke liye hota hai
 *  ✔ Code explain karne ke liye use hota hai
 *  ✔ Code ko temporarily disable karne ke liye bhi use hote hain
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │   TYPE 1  →  Single-line Comment                                         │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Syntax:   // yahan comment likho
 *
 *  ✔ Do forward slashes (//) se start hota hai
 *  ✔ Sirf usi line pe apply hota hai
 *  ✔ Line ke end tak sab ignore ho jaata hai
 *
 *  Use karo jab:
 *  → Chhoti explanation deni ho
 *  → Ek line ka code disable karna ho
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │   TYPE 2  →  Multi-line Comment                                          │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  Syntax:   /* yahan comment likho * /
 *
 *  ✔ /* se start hota hai aur * / pe end hota hai
 *  ✔ Multiple lines tak chal sakta hai
 *  ✔ Beech mein jo bhi ho sab ignore hota hai
 *
 *  Use karo jab:
 *  → Lambi explanation likhni ho
 *  → Poora function/block temporarily disable karna ho
 *  → File ke upar documentation likhni ho
 *
 *
 *  ┌──────────────────────────────────────────────────────────────────────────┐
 *  │              COMPARISON TABLE                                            │
 *  └──────────────────────────────────────────────────────────────────────────┘
 *
 *  ┌──────────────────┬──────────────────┬────────────────────────────────────┐
 *  │  Feature         │ Single-line (//) │ Multi-line (/* * /)                │
 *  ├──────────────────┼──────────────────┼────────────────────────────────────┤
 *  │ Lines cover kare │ Sirf 1 line      │ Multiple lines                     │
 *  │ Syntax           │ //               │ /* ... * /                         │
 *  │ Nesting          │ Ho sakti hai     │ Nahi ho sakti                      │
 *  │ Best use         │ Quick notes      │ Documentation/Block                │
 *  └──────────────────┴──────────────────┴────────────────────────────────────┘
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Comments ka Use
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    // Yeh single-line comment hai → sirf explanation ke liye

    cout << "Hello!";   // inline comment → line ke saath bhi likh sakte hain

    /*
        Yeh multi-line comment hai
        Yahan zyada detail likh sakte hain
        Compiler in lines ko ignore karega
    */

    // cout << "Yeh line disabled hai";  ← temporarily off kiya

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Bina "using namespace std" ke (professional style)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <string>

int main() {

    std::string name = "Developer";
    std::cout << "Hello, " << name << "!" << std::endl;

    using std::cout;                    // sirf cout laaye
    cout << "using declaration ke baad sirf cout\n";

    return 0;
}

/*
 *  Output:
 *        Hello, Developer!
 *        using declaration ke baad sirf cout
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : main(argc, argv) → command line arguments
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {

    cout << "Total arguments : " << argc << endl;
    for (int i = 0; i < argc; ++i)
        cout << "argv[" << i << "] = " << argv[i] << endl;

    if (argc < 2) {
        cout << "Tip: terminal mein chalao →  prog.exe hello 42\n";
        return 1;                       // non-zero = error
    }
    return 0;
}

/*
 *  Output ( prog.exe hello 42 ):
 *        Total arguments : 3
 *        argv[0] = prog.exe
 *        argv[1] = hello
 *        argv[2] = 42
 *
 *  Output ( bina argument, Code Runner se ):
 *        Total arguments : 1
 *        argv[0] = C:\...\prog.exe
 *        Tip: terminal mein chalao →  prog.exe hello 42
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : Statements, blocks, whitespace, case-sensitivity
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int value = 10;   int Value = 20;          // alag variables!
    cout << "value = " << value << ", Value = " << Value << endl;

    cout
        <<   "Whitespace"
        <<   " ignore hota hai"
        <<   endl;                             // ek hi statement

    {                                          // naya block / scope
        int inside = 5;
        cout << "block ke andar inside = " << inside << endl;
    }
    // cout << inside;   ✘ error → block ke bahar exist nahi

    ;                                          // khaali statement (valid)
    return 0;
}

/*
 *  Output:
 *        value = 10, Value = 20
 *        Whitespace ignore hota hai
 *        block ke andar inside = 5
 */
