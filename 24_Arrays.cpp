/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                               ARRAYS IN C++                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Array kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ SAME type ke kai elements ka collection
 *  ✔ Memory mein LAGATAAR (contiguous) store hote hain
 *  ✔ Index 0 se shuru → aakhri index = size - 1
 *  ✔ Size compile time par FIXED (C-style array)
 *
 *        int arr[5] = {10, 20, 30, 40, 50};
 *
 *        index →   [0]   [1]   [2]   [3]   [4]
 *                ┌─────┬─────┬─────┬─────┬─────┐
 *                │ 10  │ 20  │ 30  │ 40  │ 50  │
 *                └─────┴─────┴─────┴─────┴─────┘
 *        address → 1000  1004  1008  1012  1016   (int = 4 byte)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  DECLARE  &  INITIALIZE                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA                       RESULT
 *   ───────────────────────────  ──────────────────────────────
 *   int a[5];                    garbage values (local mein)
 *   int a[5] = {1, 2, 3};        {1, 2, 3, 0, 0}  baaki 0
 *   int a[5] = {};               sab 0
 *   int a[]  = {1, 2, 3};        size apne aap 3
 *   int a[5]{1, 2};              uniform init (C++11)
 *
 *  ⚠ Size CONSTANT hona chahiye:  int a[n];  (n variable) →
 *    VLA, standard C++ mein ALLOWED NAHI (g++ extension hai)
 *    → std::vector use karo
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  SIZE NIKALNA                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        sizeof(a) / sizeof(a[0])    // purana tarika
 *        std::size(a)                // C++17 ✔
 *
 *  ⚠ Function mein pass karne ke baad sizeof kaam NAHI karta
 *    (array pointer ban jaata hai → "array decay")
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ARRAY DECAY  &  FUNCTION MEIN PASS KARNA                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Array ka naam = pehle element ka ADDRESS
 *  ✔ Function mein bhejne par pointer ban jaata hai
 *        void f(int arr[], int n);    // dono same hain
 *        void f(int* arr,  int n);
 *  ✔ Isliye SIZE alag se bhejna padta hai
 *  ✔ Function mein badlav → ORIGINAL array badalta hai
 *  ✔ Size ke saath pass:  void f(int (&arr)[5]);   (reference)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  2D ARRAY  (Matrix)                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Syntax:
 *        int m[ROWS][COLS];
 *        int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
 *
 *           col 0  col 1  col 2
 *        row 0 [ 1 ] [ 2 ] [ 3 ]
 *        row 1 [ 4 ] [ 5 ] [ 6 ]
 *
 *  ✔ Memory mein ROW-MAJOR: 1 2 3 4 5 6 (row by row)
 *  ✔ Function mein: COLUMN size dena zaroori
 *        void print(int m[][3], int rows);
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  std::array  (C++11, <array>)                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::array<int, 5> a = {1, 2, 3, 4, 5};
 *
 *  ✔ C-array jaisa fast, lekin:
 *        a.size() milta hai, decay NAHI hota, copy ho sakta hai,
 *        a.at(i) bounds check karta hai
 *  ✔ Dynamic size chahiye → std::vector (STL folder dekho)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT            C-array       std::array     std::vector
 *   ───────────────  ────────────  ─────────────  ─────────────
 *   Size             fixed         fixed          dynamic
 *   .size()          NAHI          HAAN           HAAN
 *   Bounds check     NAHI          .at()          .at()
 *   Copy / assign    NAHI          HAAN           HAAN
 *   Memory           stack         stack          heap
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.1 : Declare, initialize, access                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iterator>
using namespace std;

int main() {

    int a[5] = {1, 2, 3};             // baaki 0
    int b[]  = {10, 20, 30, 40};      // size 4
    int c[5] = {};                    // sab 0

    cout << "a : ";
    for (int i = 0; i < 5; ++i) cout << a[i] << " ";
    cout << "\nb : ";
    for (int x : b) cout << x << " ";
    cout << "\nc : ";
    for (int x : c) cout << x << " ";
    cout << endl;

    b[2] = 99;                        // update
    cout << "b[2] update : " << b[2] << endl;

    cout << "size of b (sizeof) : " << sizeof(b) / sizeof(b[0]) << endl;
    cout << "size of b (size)   : " << size(b) << endl;

    return 0;
}

/*
 *  Output:
 *        a : 1 2 3 0 0
 *        b : 10 20 30 40
 *        c : 0 0 0 0 0
 *        b[2] update : 99
 *        size of b (sizeof) : 4
 *        size of b (size)   : 4
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.2 : Memory layout (contiguous addresses)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int arr[4] = {10, 20, 30, 40};

    for (int i = 0; i < 4; ++i)
        cout << "&arr[" << i << "] = " << &arr[i]
             << "   value = " << arr[i] << endl;

    // Array ka naam = pehle element ka address
    cout << boolalpha;
    cout << "arr == &arr[0] : " << (arr == &arr[0]) << endl;
    cout << "*(arr + 2)     : " << *(arr + 2) << "  (= arr[2])\n";

    return 0;
}

/*
 *  Output (address alag honge, par 4-4 ka gap):
 *        &arr[0] = 0x61fe00   value = 10
 *        &arr[1] = 0x61fe04   value = 20
 *        &arr[2] = 0x61fe08   value = 30
 *        &arr[3] = 0x61fe0c   value = 40
 *        arr == &arr[0] : true
 *        *(arr + 2)     : 30  (= arr[2])
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.3 : Common operations (max, sum, reverse)                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int a[] = {7, 3, 9, 1, 5, 8};
    int n = sizeof(a) / sizeof(a[0]);

    int sum = 0, mx = a[0], mn = a[0];
    for (int i = 0; i < n; ++i) {
        sum += a[i];
        if (a[i] > mx) mx = a[i];
        if (a[i] < mn) mn = a[i];
    }
    cout << "Sum = " << sum << ", Max = " << mx << ", Min = " << mn
         << ", Avg = " << (double)sum / n << endl;

    // Reverse (two pointer)
    for (int l = 0, r = n - 1; l < r; ++l, --r)
        swap(a[l], a[r]);

    cout << "Reversed : ";
    for (int x : a) cout << x << " ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        Sum = 33, Max = 9, Min = 1, Avg = 5.5
 *        Reversed : 8 5 1 9 3 7
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.4 : Function mein pass + array decay                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// arr yahan POINTER hai → sizeof(arr) = 8 (pointer size)
void doubleAll(int arr[], int n) {
    cout << "function mein sizeof(arr) = " << sizeof(arr) << endl;
    for (int i = 0; i < n; ++i) arr[i] *= 2;    // ORIGINAL badla
}

// Reference to array → size type ka hissa, decay nahi
void printFive(const int (&arr)[5]) {
    cout << "reference se size = " << sizeof(arr) / sizeof(arr[0])
         << " → ";
    for (int x : arr) cout << x << " ";
    cout << endl;
}

int main() {
    int a[5] = {1, 2, 3, 4, 5};
    cout << "main mein sizeof(a)     = " << sizeof(a) << endl;

    doubleAll(a, 5);
    printFive(a);
    return 0;
}

/*
 *  Output:
 *        main mein sizeof(a)     = 20
 *        function mein sizeof(arr) = 8
 *        reference se size = 5 → 2 4 6 8 10
 *
 *  ✔ Compiler warning bhi deta hai: sizeof on array function
 *    parameter returns size of pointer
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.5 : 2D array → matrix input, print, transpose                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <iomanip>
using namespace std;

const int R = 2, C = 3;

void print(const int m[][C], int rows) {       // column size zaroori
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < C; ++j) cout << setw(4) << m[i][j];
        cout << endl;
    }
}

int main() {

    int m[R][C] = {{1, 2, 3},
                   {4, 5, 6}};

    cout << "Matrix:\n";
    print(m, R);

    int t[C][R];                               // transpose
    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            t[j][i] = m[i][j];

    cout << "Transpose:\n";
    for (auto& row : t) {                      // range-for 2D
        for (int x : row) cout << setw(4) << x;
        cout << endl;
    }

    return 0;
}

/*
 *  Output:
 *        Matrix:
 *           1   2   3
 *           4   5   6
 *        Transpose:
 *           1   4
 *           2   5
 *           3   6
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.6 : Matrix multiplication                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int A[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int B[3][2] = {{7, 8}, {9, 10}, {11, 12}};
    int Res[2][2] = {};

    // (2x3) * (3x2) = (2x2)
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            for (int k = 0; k < 3; ++k)
                Res[i][j] += A[i][k] * B[k][j];

    for (auto& row : Res) {
        for (int x : row) cout << x << "\t";
        cout << endl;
    }

    return 0;
}

/*
 *  Output:
 *        58      64
 *        139     154
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.7 : std::array  (modern fixed array)                          │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <array>
#include <algorithm>
#include <stdexcept>
using namespace std;

// std::array copy / reference dono se pass ho sakta hai, size saath
void show(const array<int, 5>& a) {
    for (int x : a) cout << x << " ";
    cout << "(size " << a.size() << ")\n";
}

int main() {

    array<int, 5> a = {5, 3, 1, 4, 2};
    show(a);

    sort(a.begin(), a.end());           // STL algorithms chalte hain
    show(a);

    array<int, 5> b = a;                // copy → C-array mein nahi
    b[0] = 100;
    cout << "a[0] = " << a[0] << ", b[0] = " << b[0] << endl;

    try {
        cout << a.at(10);               // bounds check
    } catch (const out_of_range& e) {
        cout << "at(10) → out_of_range" << endl;
    }

    cout << "front = " << a.front() << ", back = " << a.back() << endl;
    return 0;
}

/*
 *  Output:
 *        5 3 1 4 2 (size 5)
 *        1 2 3 4 5 (size 5)
 *        a[0] = 1, b[0] = 100
 *        at(10) → out_of_range
 *        front = 1, back = 5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 24.8 : ⚠ Out-of-bounds → Undefined Behaviour                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main() {

    int a[3] = {1, 2, 3};

    // ✘ a[3], a[-1] → C++ check NAHI karta. Garbage ya crash.
    //   Isliye yahan sirf safe tarika dikha rahe hain:
    int idx = 5;
    if (idx >= 0 && idx < 3) cout << a[idx] << endl;
    else cout << "index " << idx << " range ke bahar hai\n";

    // ✔ Debug mein pakadna:  g++ -fsanitize=address file.cpp
    return 0;
}

/*
 *  Output:
 *        index 5 range ke bahar hai
 */
