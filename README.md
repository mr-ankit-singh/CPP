# 💻 C++ Notes

**Core C++, beginner to advanced, with notes and programs you can run**

Notes on core C++ in easy English with some Hinglish. Each topic has its own
numbered file. A file starts with boxed notes (diagrams, syntax and quick
comparison tables), followed by small **PROGRAM** blocks. Each block compiles
and runs by itself.

---

## 📁 Folder Structure

```
C++/
│
├── 00_Roadmap.cpp                     full roadmap + C++ versions table
│
├── LEVEL 1 → BASICS
│   ├── 01_Introduction.cpp            what C++ is, history
│   ├── 02_Difference (C and C++).cpp  C vs C++, preprocessor
│   ├── 03_Syntax.cpp                  program structure, comments
│   ├── 04_InputOutput.cpp             cin, cout, getline
│   ├── 05_Tokens.cpp                  keywords, identifiers, literals
│   ├── 06_DataTypes.cpp               built-in, derived, user-defined
│   ├── 07_autoAndsize_t.cpp           auto, size_t
│   ├── 08_TypeAlias.cpp               typedef, using
│   ├── 09_Variables.cpp               declare, init, scope
│   ├── 10_TypeCompatibility.cpp       implicit / explicit cast
│   ├── 11_Operators.cpp               all operators
│   ├── 12_ScopeResolutionOperator.cpp ::
│   └── 13_MemberDereferencingOperator.cpp   ::*  .*  ->*
│
├── LEVEL 2 → CONTROL FLOW & FUNCTIONS
│   ├── 14_ControlStatements.cpp       if, else-if, switch
│   ├── 15_Loops.cpp                   for, while, do-while, range-for
│   ├── 16_JumpStatements.cpp          break, continue, goto
│   ├── 17_Function.cpp                types of functions
│   ├── 18_InlineFunction.cpp          inline
│   ├── 19_FunctionOverloading.cpp     overloading
│   ├── 20_LambdaFunction.cpp          lambda
│   ├── 21_Recursion.cpp               recursion in depth
│   ├── 22_FunctionPointers.cpp        function pointer, std::function
│   └── 23_MathLibrary.cpp             <cmath>, rounding, gcd/lcm, limits
│
├── LEVEL 3 → ARRAYS, STRINGS, POINTERS, MEMORY
│   ├── 24_Arrays.cpp                  1D, 2D, passing to functions
│   ├── 25_Strings.cpp                 C-string, std::string
│   ├── 26_Pointers.cpp                pointers in depth
│   ├── 27_References.cpp              references in depth
│   ├── 28_DynamicMemory.cpp           new/delete, stack vs heap
│   ├── 29_CommandLineArguments.cpp    argc, argv, parsing flags
│   └── 30_StructUnionEnum.cpp         struct, union, enum class
│
├── LEVEL 4 → PROGRAM ORGANIZATION
│   ├── 31_StorageClasses.cpp          static, extern, mutable
│   ├── 32_Namespaces.cpp              namespaces in depth
│   ├── 33_Preprocessor.cpp            #define, #if, macros
│   ├── 34_CompilationAndLinking.cpp   .h/.cpp, linker, ODR
│   ├── 35_ExceptionHandling.cpp       try, catch, throw
│   └── 36_FileHandling.cpp            fstream, text / binary
│
├── LEVEL 5 → GENERIC PROGRAMMING
│   ├── 37_Templates.cpp               function / class templates
│   ├── 38_VariadicTemplates.cpp       parameter packs, fold expressions
│   ├── 39_TypeTraitsAndConcepts.cpp   type_traits, SFINAE, concepts
│   └── 40_TypeCasting.cpp             static/dynamic/const/reinterpret_cast
│
├── LEVEL 6 → MODERN C++ (11 / 14 / 17 / 20)
│   ├── 41_MoveSemantics.cpp           lvalue/rvalue, std::move, rule of 0/3/5
│   ├── 42_SmartPointers.cpp           RAII, unique/shared/weak_ptr
│   ├── 43_ModernCpp17.cpp             structured binding, optional, variant
│   ├── 44_ModernCpp20.cpp             ranges, <=>, span, format
│   └── 45_Constexpr.cpp               constexpr, consteval, constinit
│
├── LEVEL 7 → ADVANCED / SYSTEMS
│   ├── 46_Multithreading.cpp          thread, mutex, lock
│   ├── 47_Concurrency.cpp             condition_variable, atomic, async
│   ├── 48_ChronoAndRandom.cpp         measuring time, <random>
│   ├── 49_Regex.cpp                   regex match, search, replace, split
│   ├── 50_BitManipulation.cpp         bit tricks, bitset, <bit>
│   ├── 51_Coroutines.cpp              C++20 coroutines
│   ├── 52_UndefinedBehaviour.cpp      UB, common bugs
│   └── 53_BestPractices.cpp           guidelines, tools, CMake, interview Q&A
│
└── README.md
```

---

## 🧭 Suggested Learning Order

1. Start with **`00_Roadmap.cpp`**. It has the full map and a C++ versions
   table.
2. Read the files **in number order (01 → 53)**. The levels build on each
   other.
3. After Level 4, study **Object Oriented Programming** (classes through
   polymorphism).
4. After Level 5, study the **Standard Template Library** (containers,
   iterators, algorithms).

---

## 📖 How Each File Is Organised

Each file starts with boxed notes:

```
 * ╔═══════════════════════════════════════════════════════════════════════╗
 * ║                            ARRAYS IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ SAME type ke kai elements ka collection
 *  ⚠ Function mein pass karne ke baad sizeof kaam NAHI karta
```

After the notes come numbered programs. `PROGRAM 24.3` is the 3rd program in
file 24:

```cpp
// ┌───────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.3 : ...                                                   │
// └───────────────────────────────────────────────────────────────────────┘

#include <iostream>
...
```

* ✔ = key point,  ⚠ = common mistake.
* Each PROGRAM block has its own `#include` and `main()`.

---

## ▶️ How to Run

A file has **many `main()` functions**, one per PROGRAM block, so you can't
compile the whole file at once.

**VS Code + Code Runner**
1. Select one PROGRAM block, from `#include` to the end of its `main()`
2. Press **Ctrl + Alt + N**

**Terminal**: copy one block into its own file, then run:

```bash
g++ -std=c++20 -Wall program.cpp -o program
./program
```

To make Code Runner use C++20, add this to `settings.json`:

```json
"code-runner.executorMap": {
    "cpp": "cd $dir && g++ -std=c++20 $fileName -o $fileNameWithoutExt && $dir$fileNameWithoutExt"
}
```

* Most files work with C++17. Files 39, 44, 45 and 51 (concepts, ranges,
  consteval, coroutines) need **C++20**.

---

## 🔗 Related Notes

* **Object Oriented Programming**: classes, inheritance, polymorphism
* **Standard Template Library**: [CPP-STL](https://github.com/mr-ankit-singh/CPP-STL)
* **Reference**: [cppreference.com](https://en.cppreference.com)
