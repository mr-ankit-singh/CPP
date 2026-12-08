/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                            INTRODUCTION TO C++                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  C++ kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Ek popular, general-purpose programming language
 *  ✔ Bjarne Stroustrup ne banayi (Bell Labs, 1979 se kaam,
 *    1985 mein pehla release)
 *  ✔ Shuru mein naam tha "C with Classes" → 1983 mein "C++"
 *    ( ++ = increment operator → "C ka agla version" )
 *  ✔ COMPILED language → code seedha machine code ban jaata hai
 *    → bahut FAST
 *  ✔ Multi-paradigm: procedural + object-oriented + generic +
 *    functional (lambda)
 *  ✔ Windows, Linux, macOS, Android, embedded chips → sab par
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  HISTORY / EVOLUTION                                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        C (speed, low-level)      SIMULA67 (classes, OOP)
 *              \                        /
 *               \      ALGOL68         /
 *                \    (operator       /
 *                 \   overloading)   /
 *                  ▼       ▼        ▼
 *                    C with Classes  (1979)
 *                           │
 *                           ▼
 *                         C++  (1983 naam, 1985 release)
 *
 *   SAAL   EVENT
 *   ─────  ──────────────────────────────────────────────────
 *   1979   "C with Classes" par kaam shuru
 *   1983   naam C++ rakha gaya
 *   1985   "The C++ Programming Language" book + release
 *   1998   pehla ISO standard → C++98
 *   2011   Modern C++ ki shuruaat → C++11
 *   2014 / 2017 / 2020 / 2023   har 3 saal naya standard
 *
 *  ✔ Har version ke features → 00_Roadmap.cpp ki table
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  FEATURES OF C++                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FEATURE                MATLAB
 *   ─────────────────────  ──────────────────────────────────────
 *   Fast                   compiled + no garbage collector
 *   Object-Oriented        class, inheritance, polymorphism
 *   Generic                templates → ek code, kai types
 *   Low-level access       pointers, memory control
 *   Rich library (STL)     vector, map, sort, ... ready-made
 *   Portable               ek code kai OS par compile ho jaata
 *   Statically typed       type galti compile time par pakdi
 *   Zero-cost abstraction  high-level code, phir bhi C jaisa fast
 *   Backward compatible    zyada tar C code bhi chal jaata hai
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  C++ KAHAN USE HOTA HAI?                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FIELD                  EXAMPLES
 *   ─────────────────────  ──────────────────────────────────────
 *   Operating systems      Windows, macOS ke hisse, Linux tools
 *   Browsers               Chrome, Firefox, Edge
 *   Game engines           Unreal Engine, Unity (core), AAA games
 *   Databases              MySQL, MongoDB, Redis-like engines
 *   Finance / trading      high-frequency trading systems
 *   Embedded / IoT         cars, drones, medical devices
 *   AI / ML backend        TensorFlow, PyTorch (core C++ mein)
 *   Compilers              GCC, Clang/LLVM
 *   Competitive coding     Codeforces, LeetCode (STL ki wajah se)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  C++ CODE KAISE CHALTA HAI?                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   hello.cpp ──► [ Compiler (g++) ] ──► hello.exe ──► Output
 *   (source)        preprocess,          (machine
 *                   compile, link         code)
 *
 *  ✔ Python / JavaScript → interpreter line-by-line chalata hai
 *  ✔ C++ → pehle POORA compile, phir seedha CPU par chalta hai
 *  ✔ Detail → 34_CompilationAndLinking.cpp
 *
 *   POINT            C++                PYTHON          JAVA
 *   ───────────────  ─────────────────  ──────────────  ─────────────
 *   Chalta kaise     compiled → exe     interpreted     bytecode+JVM
 *   Speed            bahut tez          slow            tez
 *   Memory           khud manage        garbage coll.   garbage coll.
 *   Typing           static             dynamic         static
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  SETUP  (kya chahiye)                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   CHEEZ          OPTIONS
 *   ─────────────  ───────────────────────────────────────────────
 *   Compiler       g++ (MinGW / MSYS2 on Windows), clang, MSVC
 *   Editor / IDE   VS Code + C/C++ extension + Code Runner,
 *                  Visual Studio, CLion, Code::Blocks
 *   Online         godbolt.org, onlinegdb.com, cpp.sh
 *
 *  Check:  terminal mein  g++ --version
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   6)  WHY USE C++?                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Duniya ki top 5 languages mein hamesha
 *  ✔ Performance-critical kaam ke liye pehli choice
 *  ✔ OOP → clear structure aur code reusability
 *  ✔ Ek baar C++ aa gayi → C, Java, C#, Rust seekhna aasaan
 *  ✔ DSA / interviews ke liye best (STL)
 *  ⚠ Seekhna thoda mushkil hai (pointers, memory) → lekin isi
 *    roadmap ko step-by-step follow karo
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Pehla C++ program
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>

int main() {
    std::cout << "Hello, C++ World!" << std::endl;
    return 0;
}

/*
 *  Output:
 *        Hello, C++ World!
 *
 *  ✔ Har line ka matlab → 03_Syntax.cpp
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : C++ ki taaqat ki jhalak (ek chhota demo)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Student {                                  // OOP
public:
    string name;
    int    marks;
};

int main() {

    vector<Student> cls = {{"Khushi", 82}, {"Ankit", 91}, {"Muskan", 76}};

    sort(cls.begin(), cls.end(),                 // STL + lambda
         [](const Student& a, const Student& b) {
             return a.marks > b.marks;
         });

    cout << "Rank list:\n";
    int rank = 1;
    for (const auto& s : cls)                    // modern loop
        cout << "  " << rank++ << ". " << s.name << " (" << s.marks
             << ")\n";

    return 0;
}

/*
 *  Output:
 *        Rank list:
 *          1. Ankit (91)
 *          2. Khushi (82)
 *          3. Muskan (76)
 *
 *  ✔ Class, vector, sort, lambda → ye sab aage ki files mein
 *    detail se seekhoge
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Compiler aur C++ version check
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    cout << "C++ version (__cplusplus) : " << __cplusplus << endl;

    #if defined(__clang__)
        cout << "Compiler : Clang" << endl;
    #elif defined(__GNUC__)
        cout << "Compiler : GCC " << __GNUC__ << "." << __GNUC_MINOR__ << endl;
    #elif defined(_MSC_VER)
        cout << "Compiler : MSVC " << _MSC_VER << endl;
    #endif

    cout << "Pointer size : " << sizeof(void*) * 8 << "-bit system\n";
    return 0;
}

/*
 *  Output (g++ -std=c++20, 64-bit Windows):
 *        C++ version (__cplusplus) : 202302
 *        Compiler : GCC 16.2
 *        Pointer size : 64-bit system
 *
 *   __cplusplus   VERSION
 *   ────────────  ───────
 *   199711        C++98
 *   201103        C++11
 *   201402        C++14
 *   201703        C++17
 *   202002        C++20
 *   202302        C++23
 */
