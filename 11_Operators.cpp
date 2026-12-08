/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             OPERATORS IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Operator kya hota hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Variables aur values pe operations perform karne ke
 *    symbols → Operators kehlaate hain
 *  ✔ Operand → jis value pe operation hota hai
 *    Operator → jo operation karta hai
 *
 *    Example:  a + b
 *              ↑   ↑
 *          operand  operand
 *               ↑
 *            operator
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   A)  ARITHMETIC OPERATORS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Basic mathematical operations ke liye use hote hain
 *
 *  ┌──────────────┬─────────────┬───────────────┬─────────────────────────────┐
 *  │  Operator    │  Name       │  Example      │  Result                     │
 *  ├──────────────┼─────────────┼───────────────┼─────────────────────────────┤
 *  │     +        │  Addition   │  10 + 3       │  13                         │
 *  │     -        │  Subtract   │  10 - 3       │  7                          │
 *  │     *        │  Multiply   │  10 * 3       │  30                         │
 *  │     /        │  Divide     │  10 / 3       │  3 (int)                    │
 *  │     %        │  Modulus    │  10 % 3       │  1 (remainder               │
 *  └──────────────┴─────────────┴───────────────┴─────────────────────────────┘
 *
 *  ⚠ Important Notes:
 *  ✔ int / int   → decimal part cut ho jaata hai  → 10/3 = 3
 *  ✔ float / int → decimal milta hai              → 10.0/3 = 3.33
 *  ✔ %           → sirf integers pe kaam karta hai (float pe nahi)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   B)  RELATIONAL OPERATORS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  2 values compare karte hain → result hamesha true/false hota hai
 *
 *  ┌──────────────┬────────────────────────┬──────────────────────────────────┐
 *  │  Operator    │  Meaning               │  Example (a=5, b=10)             │
 *  ├──────────────┼────────────────────────┼──────────────────────────────────┤
 *  │     ==       │  Equal to              │  a == b  → false                 │
 *  │     !=       │  Not equal to          │  a != b  → true                  │
 *  │     >        │  Greater than          │  a >  b  → false                 │
 *  │     <        │  Less than             │  a <  b  → true                  │
 *  │     >=       │  Greater than equal    │  a >= b  → false                 │
 *  │     <=       │  Less than equal       │  a <= b  → true                  │
 *  └──────────────┴────────────────────────┴──────────────────────────────────┘
 *
 *  ⚠ Common Mistake:
 *  ✔  =   → Assignment   (value assign karna)
 *  ✔  ==  → Comparison   (compare karna)
 *  ✔  a = 5  aur  a == 5  → bahut alag hain!
 *
 *  ✔ != ko word mein  not_eq  bhi likh sakte ho  (a not_eq b)
 *    → poori list neeche section C mein (Alternative Tokens)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   C)  LOGICAL OPERATORS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Multiple conditions combine karne ke liye
 *  Result hamesha → true (1) ya false (0)
 *
 *  ┌──────────────┬───────────┬───────────────────────────────────────────────┐
 *  │  Operator    │  Name     │  Kaam                                         │
 *  ├──────────────┼───────────┼───────────────────────────────────────────────┤
 *  │     &&       │  AND      │  Dono true ho tab hi true                     │
 *  │     ||       │  OR       │  Koi ek true ho toh true                      │
 *  │     !        │  NOT      │  true → false, false → true                   │
 *  └──────────────┴───────────┴───────────────────────────────────────────────┘
 *
 *  Truth Table:
 *  ┌───────┬───────┬─────────┬──────────┬─────────┐
 *  │   A   │   B   │  A && B │  A || B  │   !A    │
 *  ├───────┼───────┼─────────┼──────────┼─────────┤
 *  │ true  │ true  │  true   │  true    │  false  │
 *  │ true  │ false │  false  │  true    │  false  │
 *  │ false │ true  │  false  │  true    │  true   │
 *  │ false │ false │  false  │  false   │  true   │
 *  └───────┴───────┴─────────┴──────────┴─────────┘
 *
 *  Example:
 *        int age = 20;
 *        bool hasID = true;
 *        if (age >= 18 && hasID)     // Dono true → enter karo
 *        if (age < 10 || hasID)      // Koi ek true → true
 *        if (!hasID)                 // hasID false ho tab
 *
 *
 *  ✔ ALTERNATIVE TOKENS → && || ! ki jagah WORDS bhi likh sakte ho
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ C++ mein  and  or  not  → asli KEYWORDS hain (koi header nahi chahiye)
 *  ✔ Bilkul same kaam, same precedence, same short-circuit
 *  ✔ Code English jaisa padhne mein aata hai → readable
 *
 *        if (age >= 18 and hasID)    // same as  &&
 *        if (age < 10 or hasID)      // same as  ||
 *        if (not hasID)              // same as  !
 *
 *  Poori list (11 alternative tokens):
 *  ┌──────────────┬──────────────┬────────────────────────────────────────────┐
 *  │  Symbol      │  Word        │  Kaam                                      │
 *  ├──────────────┼──────────────┼────────────────────────────────────────────┤
 *  │     &&       │  and         │  Logical AND                               │
 *  │     ||       │  or          │  Logical OR                                │
 *  │     !        │  not         │  Logical NOT                               │
 *  │     !=       │  not_eq      │  Not equal to  (relational)                │
 *  ├──────────────┼──────────────┼────────────────────────────────────────────┤
 *  │     &        │  bitand      │  Bitwise AND                               │
 *  │     |        │  bitor       │  Bitwise OR                                │
 *  │     ^        │  xor         │  Bitwise XOR                               │
 *  │     ~        │  compl       │  Bitwise NOT (complement)                  │
 *  ├──────────────┼──────────────┼────────────────────────────────────────────┤
 *  │     &=       │  and_eq      │  a = a & b                                 │
 *  │     |=       │  or_eq       │  a = a | b                                 │
 *  │     ^=       │  xor_eq      │  a = a ^ b                                 │
 *  └──────────────┴──────────────┴────────────────────────────────────────────┘
 *
 *  ⚠ Dhyan rakho:
 *  ✔ Relational mein sirf  !=  ka word hai (not_eq).  ==  <  >  <=  >=
 *    ke koi word NAHI hote → "equal", "less" likhoge toh ERROR
 *  ✔ xor → BITWISE hai, logical nahi! Do bool ka logical XOR chahiye
 *    toh  (a != b)  likho
 *  ✔ and / or / not → keyword hain, isliye variable ka NAAM nahi ban sakte
 *        int and = 5;      // ✘ error
 *  ✔ C language mein ye keywords nahi → wahan #include <iso646.h> chahiye
 *  ✔ Purane MSVC (Visual Studio) mein /permissive- flag lagta tha
 *    (g++ / clang mein seedha chal jaata hai)
 *  ✔ Ek project mein EK style rakho → kahin && kahin and → confusing
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   D)  ASSIGNMENT OPERATORS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Variable mein value store karne ke liye
 *
 *  ┌──────────────┬──────────────┬────────────────────────────────────────────┐
 *  │  Operator    │  Example     │  Equivalent                                │
 *  ├──────────────┼──────────────┼────────────────────────────────────────────┤
 *  │     =        │  a = 5       │  a = 5                                     │
 *  │     +=       │  a += 3      │  a = a + 3                                 │
 *  │     -=       │  a -= 3      │  a = a - 3                                 │
 *  │     *=       │  a *= 3      │  a = a * 3                                 │
 *  │     /=       │  a /= 3      │  a = a / 3                                 │
 *  │     %=       │  a %= 3      │  a = a % 3                                 │
 *  └──────────────┴──────────────┴────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   E)  INCREMENT & DECREMENT OPERATORS                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Value ko 1 se badhana ya ghatana
 *
 *  ┌──────────────┬──────────────┬────────────────────────────────────────────┐
 *  │  Operator    │  Name        │  Kaam                                      │
 *  ├──────────────┼──────────────┼────────────────────────────────────────────┤
 *  │  ++value     │  Pre-incr.   │  Pehle badhao, phir use karo               │
 *  │  value++     │  Post-incr.  │  Pehle use karo, phir badhao               │
 *  │  --value     │  Pre-decr.   │  Pehle ghatao, phir use karo               │
 *  │  value--     │  Post-decr.  │  Pehle use karo, phir ghatao               │
 *  └──────────────┴──────────────┴────────────────────────────────────────────┘
 *
 *  Example (a = 5):
 *        cout << ++a;   // pehle a=6, phir print → 6
 *        cout << a++;   // pehle print 5, phir a=6 → 5
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   F)  CONDITIONAL (TERNARY) OPERATOR                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        condition ? expression1 : expression2 ;
 *
 *  ✔ Agar condition true  → expression1 execute hoga
 *  ✔ Agar condition false → expression2 execute hoga
 *  ✔ if-else ka short form hota hai
 *  ✔ Ternary → 3 operands use karta hai
 *
 *  Example:
 *        int a = 10, b = 20;
 *        int max = (a > b) ? a : b;   // max = 20
 *
 *        // Same as:
 *        // if (a > b)  max = a;
 *        // else        max = b;
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   G)  BITWISE OPERATORS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Binary level pe (bits pe) operations karte hain
 *
 *  ┌──────────────┬──────────────┬────────────────────────────────────────────┐
 *  │  Operator    │  Name        │  Kaam                                      │
 *  ├──────────────┼──────────────┼────────────────────────────────────────────┤
 *  │     &        │  AND         │  Dono bits 1 ho tab 1                      │
 *  │     |        │  OR          │  Koi ek bit 1 ho tab 1                     │
 *  │     ^        │  XOR         │  Alag bits ho tab 1                        │
 *  │     ~        │  NOT         │  Bits ulti kar do                          │
 *  │     <<       │  Left Shift  │  Bits left shift karo (* 2)                │
 *  │     >>       │  Right Shift │  Bits right shift karo (/ 2)               │
 *  └──────────────┴──────────────┴────────────────────────────────────────────┘
 *
 *  Example (a=5 → 0101, b=3 → 0011):
 *        a & b  →  0001  =  1
 *        a | b  →  0111  =  7
 *        a ^ b  →  0110  =  6
 *        a << 1 →  1010  =  10  (5 * 2)
 *        a >> 1 →  0010  =  2   (5 / 2)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   H)  SPECIAL OPERATORS                                                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌──────────────────┬───────────────────────────────────────────────────────┐
 *  │  sizeof()        │  Operand ki memory size bytes mein deta               │
 *  │                  │  sizeof(int) → 4                                      │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  &  (address)    │  Variable ka memory address deta hai                  │
 *  │                  │  &a → a ka address                                    │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  *  (pointer)    │  Pointer ka address store karta hai                   │
 *  │                  │  *p → address pe stored value                         │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  .  (dot)        │  Structure/Class member access karna                  │
 *  │                  │  student.name                                         │
 *  ├──────────────────┼───────────────────────────────────────────────────────┤
 *  │  ->              │  Pointer se member access karna                       │
 *  │                  │  ptr->name                                            │
 *  └──────────────────┴───────────────────────────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   I)  NEW OPERATORS IN C++  (C mein nahi hote)                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ┌────────────────────────────┬──────────┬──────────────────────────────────┐
 *  │  Operator                  │  Symbol  │  Kaam                            │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Insertion Operator        │  <<      │  Output (cout <<)                │
 *  │  Extraction Operator       │  >>      │  Input  (cin >>)                 │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Scope Resolution          │  ::      │  Class/namespace ka              │
 *  │                            │          │  member access                   │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Pointer-to-member decl.   │  ::*     │  Class member ka                 │
 *  │                            │          │  pointer declare                 │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Pointer-to-member access  │  ->*     │  Pointer se class                │
 *  │                            │  .*      │  member access                   │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Memory Allocate           │  new     │  Heap pe memory                  │
 *  │                            │          │  allocate karna                  │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Memory Release            │  delete  │  new se li gayi                  │
 *  │                            │          │  memory free karna               │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Line Feed                 │  endl    │  New line + flush                │
 *  ├────────────────────────────┼──────────┼──────────────────────────────────┤
 *  │  Field Width               │  setw()  │  Output ki width set             │
 *  │                            │          │  (<iomanip> chahiye)             │
 *  └────────────────────────────┴──────────┴──────────────────────────────────┘
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   J)  OPERATOR PRECEDENCE  (Priority)                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Jab ek expression mein multiple operators hon → precedence decide
 *  karta hai ki pehle kaunsa execute hoga
 *
 *  ┌──────┬────────────────────────────────┬──────────────────────────────────┐
 *  │  #   │  Operators (upar = pehle)      │  Associativity                   │
 *  ├──────┼────────────────────────────────┼──────────────────────────────────┤
 *  │  1   │  ::                            │  Left to Right                   │
 *  │  2   │  () [] -> .  x++ x--           │  Left to Right                   │
 *  │  3   │  ++x --x ! ~ +x -x * & sizeof  │  Right to Left                   │
 *  │      │  new delete (type)             │                                  │
 *  │  4   │  .*  ->*                       │  Left to Right                   │
 *  │  5   │  * / %                         │  Left to Right                   │
 *  │  6   │  + -                           │  Left to Right                   │
 *  │  7   │  << >>                         │  Left to Right                   │
 *  │  8   │  <=>  (C++20)                  │  Left to Right                   │
 *  │  9   │  < <= > >=                     │  Left to Right                   │
 *  │  10  │  == !=                         │  Left to Right                   │
 *  │  11  │  &   (bitwise AND)             │  Left to Right                   │
 *  │  12  │  ^   (bitwise XOR)             │  Left to Right                   │
 *  │  13  │  |   (bitwise OR)              │  Left to Right                   │
 *  │  14  │  &&                            │  Left to Right                   │
 *  │  15  │  ||                            │  Left to Right                   │
 *  │  16  │  ?:  = += -= *= /= %= <<= ...  │  Right to Left                   │
 *  │  17  │  ,   (comma)                   │  Left to Right                   │
 *  └──────┴────────────────────────────────┴──────────────────────────────────┘
 *
 *  Example:
 *        int x = 2 + 3 * 4;    // * pehle → 3*4=12, phir 2+12 = 14
 *        int y = (2 + 3) * 4;  // () pehle → 5*4 = 20
 *        a = b = c = 5;        // right to left → sab 5
 *        x & 1 == 0            // ⚠ == pehle! → (x & (1 == 0))
 *                              //   sahi: (x & 1) == 0
 *
 *  ✔ Rule: confusion ho toh BRACKETS lagao ()
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   K)  SHORT-CIRCUIT EVALUATION                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ &&  → pehla FALSE mila toh doosra check hi NAHI hota
 *  ✔ ||  → pehla TRUE  mila toh doosra check hi NAHI hota
 *
 *        if (p != nullptr && p->value > 0)   // ✔ safe
 *        //  p null hai → doosra part chalega hi nahi → no crash
 *
 *  ⚠ Isliye side-effect (x++, function call) doosre part mein
 *    rakhoge toh shayad chale hi nahi
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   L)  BAAKI ZAROORI POINTS                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Unary operators:  +x  -x  !x  ~x  ++x  --x  &x  *p
 *  ✔ Compound bitwise:  &=  |=  ^=  <<=  >>=
 *        flags |= 4;     →  flags = flags | 4
 *  ✔ % negative numbers ke saath → sign PEHLE number ka:
 *        -7 % 3 = -1        7 % -3 = 1
 *  ✔ Float ka remainder → std::fmod(7.5, 2) = 1.5  (<cmath>)
 *  ✔ Integer / 0 → UNDEFINED (crash). Float / 0 → inf
 *  ✔ Comma operator:  x = (a++, b++, a + b);  → aakhri value
 *    (zyada tar for loop mein:  for (i = 0, j = n; ...; ++i, --j))
 *  ✔ typeid(x), alignof(T), noexcept(expr) → bhi operators hain
 *  ✔ Operator overloading (apni class ke liye + , == ...)
 *    → OOP folder ki 12_OperatorOverloading.cpp
 *
 * ═════════════════════════════════════════════════════════════════════════════
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 1 : Arithmetic Operators
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int a = 10, b = 3;

    cout << "── Arithmetic Operators ──"    << endl;
    cout << "a + b  = " << (a + b)          << endl;  // 13
    cout << "a - b  = " << (a - b)          << endl;  // 7
    cout << "a * b  = " << (a * b)          << endl;  // 30
    cout << "a / b  = " << (a / b)          << endl;  // 3 (int)
    cout << "a % b  = " << (a % b)          << endl;  // 1

    // float division
    float result = (float)a / b;
    cout << "a / b (float) = " << result    << endl;  // 3.333

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 2 : Relational & Logical Operators
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int a = 5, b = 10;

    cout << "── Relational Operators ──"    << endl;
    cout << "a == b : " << (a == b)         << endl;  // 0 (false)
    cout << "a != b : " << (a != b)         << endl;  // 1 (true)
    cout << "a >  b : " << (a >  b)         << endl;  // 0
    cout << "a <  b : " << (a <  b)         << endl;  // 1
    cout << "a >= b : " << (a >= b)         << endl;  // 0
    cout << "a <= b : " << (a <= b)         << endl;  // 1

    cout << "\n── Logical Operators ──"     << endl;
    cout << "(a<b && a>0) : " << (a<b && a>0) << endl; // 1
    cout << "(a>b || a>0) : " << (a>b || a>0) << endl; // 1
    cout << "!(a == b)    : " << !(a == b)    << endl; // 1

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 3 : Assignment Operators
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int a = 10;

    cout << "Initial a  = " << a   << endl;  // 10
    a += 5;
    cout << "After a += 5 : " << a << endl;  // 15
    a -= 3;
    cout << "After a -= 3 : " << a << endl;  // 12
    a *= 2;
    cout << "After a *= 2 : " << a << endl;  // 24
    a /= 4;
    cout << "After a /= 4 : " << a << endl;  // 6
    a %= 4;
    cout << "After a %= 4 : " << a << endl;  // 2

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 4 : Increment & Decrement Operators
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int a = 5;

    cout << "a        = " << a    << endl;  // 5

    // Pre-increment → pehle badhao, phir use karo
    cout << "++a      = " << ++a  << endl;  // 6

    // Post-increment → pehle use karo, phir badhao
    cout << "a++      = " << a++  << endl;  // 6 (phir a=7)
    cout << "a now    = " << a    << endl;  // 7

    // Pre-decrement
    cout << "--a      = " << --a  << endl;  // 6

    // Post-decrement
    cout << "a--      = " << a--  << endl;  // 6 (phir a=5)
    cout << "a now    = " << a    << endl;  // 5

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 5 : Ternary & sizeof Operator
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

int main() {

    int a = 10, b = 20;

    // Ternary Operator
    int max = (a > b) ? a : b;
    cout << "Max value  : " << max       << endl;  // 20

    int min = (a < b) ? a : b;
    cout << "Min value  : " << min       << endl;  // 10

    // sizeof Operator
    cout << "\n── sizeof() ──"           << endl;
    cout << "int    : " << sizeof(int)   << " bytes" << endl;
    cout << "float  : " << sizeof(float) << " bytes" << endl;
    cout << "double : " << sizeof(double)<< " bytes" << endl;
    cout << "char   : " << sizeof(char)  << " bytes" << endl;

    return 0;
}


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 6 : new & delete  +  setw()
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <iomanip>      // setw() ke liye
using namespace std;

int main() {

    // new → heap pe memory allocate karna
    int *ptr = new int;
    *ptr = 42;
    cout << "Value  : " << *ptr          << endl;  // 42
    cout << "Address: " << ptr           << endl;

    // delete → memory free karna (zaroori hai!)
    delete ptr;
    ptr = nullptr;      // dangling pointer se bachao

    // setw() → field width set karna
    cout << "\n── setw() Example ──"     << endl;
    cout << setw(10) << "Name"
         << setw(10) << "Marks"          << endl;
    cout << setw(10) << "Dev"
         << setw(10) << 95               << endl;
    cout << setw(10) << "Nandini"
         << setw(10) << 88               << endl;

    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 7 : Bitwise operators + compound bitwise
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int a = 5, b = 3;                         // 0101, 0011

    cout << "a      = " << bitset<4>(a) << endl;
    cout << "b      = " << bitset<4>(b) << endl;
    cout << "a & b  = " << bitset<4>(a & b) << " = " << (a & b) << endl;
    cout << "a | b  = " << bitset<4>(a | b) << " = " << (a | b) << endl;
    cout << "a ^ b  = " << bitset<4>(a ^ b) << " = " << (a ^ b) << endl;
    cout << "~a     = " << (~a) << "   (sab bits ulti → -(a+1))\n";
    cout << "a << 1 = " << (a << 1) << "   (× 2)\n";
    cout << "a >> 1 = " << (a >> 1) << "   (÷ 2)\n";

    int flags = 0;
    flags |= 4;                               // bit 2 ON
    flags |= 1;                               // bit 0 ON
    flags &= ~4;                              // bit 2 OFF
    flags ^= 2;                               // bit 1 toggle
    cout << "flags  = " << bitset<4>(flags) << endl;

    cout << "odd? " << ((a & 1) ? "haan" : "nahi") << endl;
    return 0;
}

/*
 *  Output:
 *        a      = 0101
 *        b      = 0011
 *        a & b  = 0001 = 1
 *        a | b  = 0111 = 7
 *        a ^ b  = 0110 = 6
 *        ~a     = -6   (sab bits ulti → -(a+1))
 *        a << 1 = 10   (× 2)
 *        a >> 1 = 2   (÷ 2)
 *        flags  = 0011
 *        odd? haan
 *
 *  ✔ Bit tricks ki poori list → 50_BitManipulation.cpp
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 8 : Short-circuit evaluation
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
using namespace std;

bool check(const char* name, bool result) {
    cout << "  check(" << name << ") chala\n";
    return result;
}

int main() {

    cout << "false && ... :\n";
    if (check("A", false) && check("B", true)) {}   // B nahi chalega

    cout << "true || ... :\n";
    if (check("C", true) || check("D", true)) {}    // D nahi chalega

    // Practical: null check pehle
    int* p = nullptr;
    if (p != nullptr && *p > 0) cout << "positive\n";
    else cout << "p null hai → *p chala hi nahi (no crash)\n";

    return 0;
}

/*
 *  Output:
 *        false && ... :
 *          check(A) chala
 *        true || ... :
 *          check(C) chala
 *        p null hai → *p chala hi nahi (no crash)
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 9 : Precedence traps + % negative + comma
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <cmath>
using namespace std;

int main() {

    int x = 6;

    // ⚠ == ka precedence & se zyada hai
    cout << "x & 1 == 0    → " << (x & (1 == 0)) << "  (galat logic)\n";
    cout << "(x & 1) == 0  → " << ((x & 1) == 0) << "  (✔ even check)\n";

    cout << "2 + 3 * 4     = " << 2 + 3 * 4   << endl;
    cout << "(2 + 3) * 4   = " << (2 + 3) * 4 << endl;
    cout << "10 - 4 - 3    = " << 10 - 4 - 3  << "  (left to right)\n";

    int a, b, c;
    a = b = c = 7;                       // right to left
    cout << "a = b = c = 7 → " << a << b << c << endl;

    cout << "-7 % 3        = " << -7 % 3 << endl;
    cout << "7 % -3        = " << 7 % -3 << endl;
    cout << "fmod(7.5, 2)  = " << fmod(7.5, 2) << endl;

    int i = 1, j = 2;
    int r = (i++, j++, i + j);           // comma → aakhri value
    cout << "comma result  = " << r << endl;
    return 0;
}

/*
 *  Output:
 *        x & 1 == 0    → 0  (galat logic)
 *        (x & 1) == 0  → 1  (✔ even check)
 *        2 + 3 * 4     = 14
 *        (2 + 3) * 4   = 20
 *        10 - 4 - 3    = 3  (left to right)
 *        a = b = c = 7 → 777
 *        -7 % 3        = -1
 *        7 % -3        = 1
 *        fmod(7.5, 2)  = 1.5
 *        comma result  = 5
 */


// ─────────────────────────────────────────────────────────────────────────────
//  PROGRAM 10 : Alternative tokens (and, or, not ...)
// ─────────────────────────────────────────────────────────────────────────────

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    int age = 20;
    bool hasID = true;

    // Logical → && || ! ki jagah words
    cout << boolalpha;
    cout << (age >= 18 and hasID) << endl;     // true   (same as &&)
    cout << (age < 10 or hasID)   << endl;     // true   (same as ||)
    cout << (not hasID)           << endl;     // false  (same as !)
    cout << (age not_eq 18)       << endl;     // true   (same as !=)

    // Short-circuit bhi same → age > 100 false, doosra part chalega hi nahi
    if (age > 100 and hasID) cout << "andar\n";
    else cout << "bahar\n";                    // bahar

    // Bitwise words  (a = 0101, b = 0011)
    int a = 5, b = 3;
    cout << bitset<4>(a bitand b) << endl;     // 0001  (same as &)
    cout << bitset<4>(a bitor b)  << endl;     // 0111  (same as |)
    cout << bitset<4>(a xor b)    << endl;     // 0110  (same as ^)
    cout << (compl a)             << endl;     // -6    (same as ~)

    // Compound words
    int f = 0;
    f or_eq 4;                                 // f = f | 4  → 0100
    f xor_eq 1;                                // f = f ^ 1  → 0101
    f and_eq 6;                                // f = f & 6  → 0100
    cout << bitset<4>(f) << endl;              // 0100

    // Logical XOR do bool ka → != use karo (xor bitwise hai)
    bool x = true, y = false;
    cout << (x != y) << endl;                  // true

    return 0;
}
