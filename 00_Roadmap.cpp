/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║               C++ DEVELOPER ROADMAP  (Beginner → Advanced)                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Is folder ko kaise padhein?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Files ko NUMBER ke order mein padho (01 → 53)
 *  ✔ Har file = ek topic = ek number (PROGRAM 24.3 = file 24
 *    ka 3rd program)
 *  ✔ Har file mein kai PROGRAM blocks
 *  ✔ Ek PROGRAM select karo  →  Ctrl + Alt + N  (Code Runner)
 *  ⚠ Poori file ek saath compile nahi hogi (kai main() hain)
 *
 *  Compiler setting (advanced files ke liye zaroori):
 *        g++ -std=c++20 file.cpp -o out
 *  ✔ VS Code Code Runner → settings.json mein:
 *        "code-runner.executorMap": {
 *            "cpp": "cd $dir && g++ -std=c++20 $fileName
 *                    -o $fileNameWithoutExt && $dir$fileNameWithoutExt"
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 1  →  BASICS                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FILE                                 TOPIC
 *   ───────────────────────────────────  ─────────────────────────
 *   01_Introduction.cpp                  C++ kya hai, history
 *   02_Difference (C and C++).cpp        C vs C++, preprocessor
 *   03_Syntax.cpp                        program structure, comments
 *   04_InputOutput.cpp                   cin, cout, getline
 *   05_Tokens.cpp                        keywords, identifiers ...
 *   06_DataTypes.cpp                     built-in, derived, user
 *   07_autoAndsize_t.cpp                 auto, size_t
 *   08_TypeAlias.cpp                     typedef, using
 *   09_Variables.cpp                     declare, init, scope
 *   10_TypeCompatibility.cpp             implicit / explicit cast
 *   11_Operators.cpp                     saare operators
 *   12_ScopeResolutionOperator.cpp       ::
 *   13_MemberDereferencingOperator.cpp   ::*  .*  ->*
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 2  →  CONTROL FLOW & FUNCTIONS                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   14_ControlStatements.cpp             if, else-if, switch
 *   15_Loops.cpp                         for, while, do-while,
 *                                        range-for, nested
 *   16_JumpStatements.cpp                break, continue, goto
 *   17_Function.cpp                      function ke types
 *   18_InlineFunction.cpp                inline
 *   19_FunctionOverloading.cpp           overloading
 *   20_LambdaFunction.cpp                lambda
 *   21_Recursion.cpp                     recursion deep
 *   22_FunctionPointers.cpp              fn pointer, std::function
 *   23_MathLibrary.cpp          (NEW)    <cmath>, rounding, trig,
 *                                        gcd/lcm, numeric_limits
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 3  →  ARRAYS, STRINGS, POINTERS, MEMORY                           ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   24_Arrays.cpp                        1D, 2D, functions mein
 *   25_Strings.cpp                       C-string, std::string
 *   26_Pointers.cpp                      pointer deep
 *   27_References.cpp                    reference deep
 *   28_DynamicMemory.cpp                 new/delete, stack/heap
 *   29_CommandLineArguments.cpp (NEW)    argc, argv, flags parse
 *   30_StructUnionEnum.cpp               struct, union, enum class
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 4  →  PROGRAM ORGANIZATION                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   31_StorageClasses.cpp                static, extern, mutable
 *   32_Namespaces.cpp                    namespace deep
 *   33_Preprocessor.cpp                  #define, #if, macros
 *   34_CompilationAndLinking.cpp         .h/.cpp, linker, ODR
 *   35_ExceptionHandling.cpp             try, catch, throw
 *   36_FileHandling.cpp                  fstream text / binary
 *
 *   ➜ Iske baad padho:
 *        ../Object Oriented Programming/   (class se polymorphism)
 *        ../InstallingLibraries/FileSystem/ (std::filesystem)
 *        ../InstallingLibraries/OS/         (env, commands, signals)
 *        ../InstallingLibraries/Thread/     (46-47 ka deep version)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 5  →  GENERIC PROGRAMMING                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   37_Templates.cpp                     function / class template
 *   38_VariadicTemplates.cpp             ... , fold expressions
 *   39_TypeTraitsAndConcepts.cpp         type_traits, SFINAE,
 *                                        concepts (C++20)
 *   40_TypeCasting.cpp                   static/dynamic/const/
 *                                        reinterpret_cast, RTTI
 *
 *   ➜ Iske baad padho:
 *        ../Standard Template Library/     (containers, algos)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 6  →  MODERN C++ (11 / 14 / 17 / 20)                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   41_MoveSemantics.cpp                 lvalue/rvalue, std::move,
 *                                        rule of 0/3/5, forward
 *   42_SmartPointers.cpp                 RAII, unique/shared/weak
 *   43_ModernCpp17.cpp                   structured binding,
 *                                        optional, variant, any
 *   44_ModernCpp20.cpp                   ranges, <=>, span,
 *                                        format, designated init
 *   45_Constexpr.cpp                     constexpr, consteval,
 *                                        constinit, compile-time
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   LEVEL 7  →  ADVANCED / SYSTEMS                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   46_Multithreading.cpp                thread, mutex, lock
 *   47_Concurrency.cpp                   condition_variable,
 *                                        atomic, async, future
 *   48_ChronoAndRandom.cpp               time measure, <random>
 *   49_Regex.cpp                (NEW)    regex match, search,
 *                                        replace, split
 *   50_BitManipulation.cpp               bit tricks, bitset, <bit>
 *   51_Coroutines.cpp                    C++20 coroutines
 *   52_UndefinedBehaviour.cpp            UB, common bugs
 *   53_BestPractices.cpp                 guidelines, tools,
 *                                        CMake, interview Q&A
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   C++ VERSIONS  (kaunsa feature kab aaya)                                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   VERSION  SAAL   BADE FEATURES
 *   ───────  ─────  ──────────────────────────────────────────
 *   C++98    1998   templates, STL, exceptions, namespaces
 *   C++03    2003   bug fixes
 *   C++11    2011   auto, lambda, move, smart ptr, thread,
 *                   nullptr, range-for, constexpr, enum class
 *   C++14    2014   generic lambda, make_unique, auto return
 *   C++17    2017   structured binding, optional, variant,
 *                   if constexpr, filesystem, string_view
 *   C++20    2020   concepts, ranges, coroutines, modules,
 *                   <=>, span, format, consteval
 *   C++23    2023   print, expected, ranges++, deducing this
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   DEVELOPER BANNE KE BAAD KYA?                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ DSA practice  → LeetCode / Codeforces (STL zaroori)
 *  ✔ Projects      → CLI tool, file manager, chat server,
 *                    game (SFML / Raylib), database engine
 *  ✔ Build system  → CMake seekho (53 file)
 *  ✔ Debugging     → gdb, VS Code debugger, sanitizers
 *  ✔ Books         → "A Tour of C++" (Stroustrup),
 *                    "Effective Modern C++" (Scott Meyers)
 *  ✔ Reference     → cppreference.com
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 0.1 : Apna compiler aur C++ version check karo                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    cout << "__cplusplus = " << __cplusplus << endl;

    if      (__cplusplus >= 202302L) cout << "C++23 ya naya\n";
    else if (__cplusplus >= 202002L) cout << "C++20\n";
    else if (__cplusplus >= 201703L) cout << "C++17\n";
    else if (__cplusplus >= 201402L) cout << "C++14\n";
    else if (__cplusplus >= 201103L) cout << "C++11\n";
    else                             cout << "C++98 / 03\n";

#ifdef __GNUC__
    cout << "Compiler    = GCC " << __GNUC__ << "." << __GNUC_MINOR__
         << endl;
#endif

    return 0;
}

/*
 *  Output (g++ -std=c++20):
 *        __cplusplus = 202002
 *        C++20
 *        Compiler    = GCC 16.2
 *
 *  ⚠ Agar C++17 dikhe toh advanced files ke liye
 *    -std=c++20 flag lagao (upar settings dekho)
 */
