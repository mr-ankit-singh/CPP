/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                 BIT MANIPULATION  (tricks, bitset, <bit>)                 ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Kyun seekhein?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Bahut TEZ (CPU seedha bits par kaam karta hai)
 *  ✔ Memory bachao (8 flags = 1 byte)
 *  ✔ Interview / competitive programming favourite
 *  ✔ Embedded, networking, graphics, compression
 *
 *  Operators (11 file mein basics):
 *  ────────────────────────────────────────────────────────────────────────────
 *   OP    NAAM          EXAMPLE (5 = 0101, 3 = 0011)
 *   ────  ────────────  ───────────────────────────────────────
 *   &     AND           5 & 3  = 0001 = 1
 *   |     OR            5 | 3  = 0111 = 7
 *   ^     XOR           5 ^ 3  = 0110 = 6
 *   ~     NOT           ~5     = ...1010 (sab ulta)
 *   <<    left shift    5 << 1 = 1010 = 10  (× 2)
 *   >>    right shift   5 >> 1 = 0010 = 2   (÷ 2)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  i-th BIT KE SAATH KAAM                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   KAAM               CODE                      (i = 0 se)
 *   ─────────────────  ────────────────────────
 *   check (set hai?)   (n >> i) & 1     ya   n & (1 << i)
 *   set   (1 karo)     n |=  (1 << i)
 *   clear (0 karo)     n &= ~(1 << i)
 *   toggle (ulta)      n ^=  (1 << i)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  FAMOUS TRICKS                                                       ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TRICK                        CODE
 *   ───────────────────────────  ──────────────────────────────
 *   odd hai?                     n & 1
 *   power of 2 hai?              n > 0 && (n & (n - 1)) == 0
 *   lowest set bit               n & (-n)
 *   lowest set bit hatao         n & (n - 1)
 *   set bits gino                popcount(n)  / Kernighan loop
 *   swap bina temp               a ^= b; b ^= a; a ^= b;
 *   akela number (baaki pair)    sab ka XOR
 *   2^k                          1 << k   (1LL << k bade ke liye)
 *
 *  ⚠ Signed number par right shift / negative left shift →
 *    implementation / UB. Bits ke kaam ke liye UNSIGNED use karo
 *  ⚠ 1 << 31 (int) → overflow. 1u << 31 ya 1LL << 40 likho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  std::bitset<N>  (<bitset>)                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::bitset<8> b("1010");   b[0]; b.set(3); b.reset(1);
 *        b.flip(); b.count(); b.any(); b.none(); b.all();
 *        b.to_string(); b.to_ulong();
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  <bit>  (C++20)                                                      ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION              KAAM
 *   ────────────────────  ─────────────────────────────────────
 *   std::popcount(x)      1 bits gino
 *   std::countl_zero(x)   left se zero gino
 *   std::countr_zero(x)   right se zero gino
 *   std::has_single_bit   power of 2?
 *   std::bit_ceil(x)      x se bada / barabar power of 2
 *   std::bit_floor(x)     x se chhota / barabar power of 2
 *   std::bit_width(x)     kitne bits chahiye
 *   std::rotl / rotr      bits ghumao
 *   std::bit_cast<T>      bits copy (40 file)
 *   std::endian           little / big endian
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 50.1 : Binary print + basic operators                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    unsigned a = 5, b = 3;
    cout << "a      = " << bitset<8>(a)      << " (" << a      << ")\n";
    cout << "b      = " << bitset<8>(b)      << " (" << b      << ")\n";
    cout << "a & b  = " << bitset<8>(a & b)  << " (" << (a & b)  << ")\n";
    cout << "a | b  = " << bitset<8>(a | b)  << " (" << (a | b)  << ")\n";
    cout << "a ^ b  = " << bitset<8>(a ^ b)  << " (" << (a ^ b)  << ")\n";
    cout << "~a     = " << bitset<8>(~a)     << endl;
    cout << "a << 2 = " << bitset<8>(a << 2) << " (" << (a << 2) << ")\n";
    cout << "a >> 1 = " << bitset<8>(a >> 1) << " (" << (a >> 1) << ")\n";
    return 0;
}

/*
 *  Output:
 *        a      = 00000101 (5)
 *        b      = 00000011 (3)
 *        a & b  = 00000001 (1)
 *        a | b  = 00000111 (7)
 *        a ^ b  = 00000110 (6)
 *        ~a     = 11111010
 *        a << 2 = 00010100 (20)
 *        a >> 1 = 00000010 (2)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 50.2 : i-th bit → check, set, clear, toggle                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <bitset>
using namespace std;

bool check(unsigned n, int i)      { return (n >> i) & 1u; }
unsigned setBit(unsigned n, int i)    { return n |  (1u << i); }
unsigned clearBit(unsigned n, int i)  { return n & ~(1u << i); }
unsigned toggleBit(unsigned n, int i) { return n ^  (1u << i); }

int main() {
    unsigned n = 0b1010;                       // 10

    cout << "n            = " << bitset<4>(n) << endl;
    cout << "bit 1 set?   = " << check(n, 1) << endl;
    cout << "setBit(0)    = " << bitset<4>(setBit(n, 0))    << endl;
    cout << "clearBit(3)  = " << bitset<4>(clearBit(n, 3))  << endl;
    cout << "toggleBit(2) = " << bitset<4>(toggleBit(n, 2)) << endl;
    return 0;
}

/*
 *  Output:
 *        n            = 1010
 *        bit 1 set?   = 1
 *        setBit(0)    = 1011
 *        clearBit(3)  = 0010
 *        toggleBit(2) = 1110
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 50.3 : Famous tricks                                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

bool isPowerOf2(unsigned n) { return n && !(n & (n - 1)); }

int countBits(unsigned n) {            // Brian Kernighan
    int c = 0;
    while (n) { n &= n - 1; ++c; }     // har baar lowest 1 hatao
    return c;
}

int main() {
    cout << boolalpha;
    cout << "7 odd?          " << bool(7 & 1)      << endl;
    cout << "64 power of 2?  " << isPowerOf2(64)   << endl;
    cout << "96 power of 2?  " << isPowerOf2(96)   << endl;
    cout << "bits in 255     " << countBits(255)   << endl;
    cout << "lowest bit 12   " << (12 & -12)       << endl;   // 4

    int a = 3, b = 9;
    a ^= b; b ^= a; a ^= b;                         // swap
    cout << "XOR swap        a=" << a << " b=" << b << endl;

    // Har number do baar, ek akela → XOR sab ka
    vector<int> v = {4, 1, 2, 1, 2};
    int single = 0;
    for (int x : v) single ^= x;
    cout << "single number   " << single << endl;

    cout << "1LL << 40       " << (1LL << 40) << endl;
    return 0;
}

/*
 *  Output:
 *        7 odd?          true
 *        64 power of 2?  true
 *        96 power of 2?  false
 *        bits in 255     8
 *        lowest bit 12   4
 *        XOR swap        a=9 b=3
 *        single number   4
 *        1LL << 40       1099511627776
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 50.4 : Subsets using bitmask                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {

    vector<string> items = {"A", "B", "C"};
    int n = items.size();

    // 0 se 2^n - 1 tak → har number ek subset
    for (int mask = 0; mask < (1 << n); ++mask) {
        cout << "{ ";
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) cout << items[i] << " ";
        cout << "} ";
    }
    cout << endl;
    return 0;
}

/*
 *  Output:
 *        { } { A } { B } { A B } { C } { A C } { B C } { A B C }
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 50.5 : std::bitset                                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <bitset>
using namespace std;

int main() {

    bitset<8> b("10110010");

    cout << "b          = " << b         << endl;
    cout << "b[1]       = " << b[1]      << endl;
    cout << "count()    = " << b.count() << endl;
    cout << "to_ulong() = " << b.to_ulong() << endl;

    b.set(0).reset(7).flip(3);
    cout << "set/reset/flip = " << b << endl;

    cout << boolalpha;
    cout << "any()  = " << b.any()  << ", none() = " << b.none()
         << ", all() = " << b.all() << endl;

    // Sieve jaisa use: 1000 flags sirf ~125 bytes mein
    bitset<1000> seen;
    seen[42] = 1;
    cout << "sizeof(bitset<1000>) = " << sizeof(seen) << " bytes\n";
    return 0;
}

/*
 *  Output:
 *        b          = 10110010
 *        b[1]       = 1
 *        count()    = 4
 *        to_ulong() = 178
 *        set/reset/flip = 00111011
 *        any()  = true, none() = false, all() = false
 *        sizeof(bitset<1000>) = 128 bytes
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 50.6 : <bit> header (C++20)                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <bit>
#include <cstdint>
using namespace std;

int main() {

    uint32_t x = 40;                              // 101000

    cout << "popcount(40)      = " << popcount(x)       << endl;
    cout << "countr_zero(40)   = " << countr_zero(x)    << endl;
    cout << "countl_zero(40)   = " << countl_zero(x)    << endl;
    cout << "bit_width(40)     = " << bit_width(x)      << endl;
    cout << "bit_ceil(40)      = " << bit_ceil(x)       << endl;
    cout << "bit_floor(40)     = " << bit_floor(x)      << endl;
    cout << boolalpha;
    cout << "has_single_bit(64)= " << has_single_bit(64u) << endl;

    uint8_t r = 0b1000'0001;
    cout << "rotl(10000001, 1) = " << +rotl(r, 1) << "  (00000011)\n";

    cout << "little endian?    = "
         << (endian::native == endian::little) << endl;
    return 0;
}

/*
 *  Output:
 *        popcount(40)      = 2
 *        countr_zero(40)   = 3
 *        countl_zero(40)   = 26
 *        bit_width(40)     = 6
 *        bit_ceil(40)      = 64
 *        bit_floor(40)     = 32
 *        has_single_bit(64)= true
 *        rotl(10000001, 1) = 3  (00000011)
 *        little endian?    = true
 */
