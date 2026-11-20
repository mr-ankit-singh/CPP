/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                             RECURSION IN C++                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Recursion kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Jab function KHUD ko call kare → recursion
 *  ✔ Bade problem ko usi type ke CHHOTE problem mein todna
 *
 *  Har recursive function ke 2 hisse ZAROORI:
 *  ────────────────────────────────────────────────────────────────────────────
 *   1) BASE CASE       → kab rukna hai (warna infinite)
 *   2) RECURSIVE CASE  → khud ko chhote input ke saath bulao
 *
 *  Example:
 *        int fact(int n) {
 *            if (n <= 1) return 1;          // base case
 *            return n * fact(n - 1);        // recursive case
 *        }
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  CALL STACK  (andar kya hota hai)                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Har call ka ek "stack frame" banta hai (params + locals)
 *  ✔ Base case milne par frames ulte order mein return hote hain
 *
 *        fact(4)
 *        │ 4 * fact(3)
 *        │     │ 3 * fact(2)
 *        │     │     │ 2 * fact(1)
 *        │     │     │     └─ return 1       ← base case
 *        │     │     └─ return 2 * 1 = 2
 *        │     └─ return 3 * 2 = 6
 *        └─ return 4 * 6 = 24
 *
 *  ⚠ Bahut gehri recursion → STACK OVERFLOW (program crash)
 *    (Windows default stack ~1 MB, Linux ~8 MB)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  TYPES OF RECURSION                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TYPE             MATLAB                         EXAMPLE
 *   ───────────────  ─────────────────────────────  ─────────────
 *   Direct           f() → f()                      factorial
 *   Indirect         f() → g() → f()                isEven/isOdd
 *   Tail             recursive call AAKHRI kaam     sumTail
 *   Head / non-tail  call ke BAAD bhi kaam baaki    print reverse
 *   Tree             ek call se 2+ calls            fibonacci
 *   Nested           f(f(n))                        Ackermann
 *
 *  ✔ Tail recursion ko compiler loop mein badal sakta hai
 *    (-O2 par) → stack overflow nahi hota
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  RECURSION vs ITERATION                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT            RECURSION              ITERATION (loop)
 *   ───────────────  ─────────────────────  ─────────────────────
 *   Code             chhota, saaf           kabhi lamba
 *   Memory           stack frames (zyada)   kam
 *   Speed            call overhead          tez
 *   Best for         tree, graph, divide &  simple counting
 *                    conquer, backtracking
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  MEMOIZATION                                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Tree recursion mein same sub-problem baar baar solve hota hai
 *        fib(5) → fib(4) + fib(3)
 *                 fib(4) → fib(3) + fib(2)   ← fib(3) DOBARA
 *  ✔ Result ko store kar lo → dobara mat nikalo
 *  ✔ O(2^n)  →  O(n)   (Dynamic Programming ki shuruaat)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.1 : Factorial + call stack trace                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

long long fact(int n, int depth = 0) {
    string indent(depth * 4, ' ');
    cout << indent << "fact(" << n << ") call hua\n";

    if (n <= 1) {                                   // base case
        cout << indent << "base case → return 1\n";
        return 1;
    }

    long long result = n * fact(n - 1, depth + 1);  // recursive
    cout << indent << "return " << result << endl;
    return result;
}

int main() {
    long long ans = fact(4);     // pehle calculate, phir print
    cout << "Answer = " << ans << endl;
    return 0;
}

/*
 *  Output:
 *        fact(4) call hua
 *            fact(3) call hua
 *                fact(2) call hua
 *                    fact(1) call hua
 *                    base case → return 1
 *                return 2
 *            return 6
 *        return 24
 *        Answer = 24
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.2 : Head vs Tail recursion                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// HEAD: pehle call, BAAD mein print → ulta order
void printHead(int n) {
    if (n == 0) return;
    printHead(n - 1);
    cout << n << " ";
}

// TAIL: pehle print, aakhri kaam call → seedha order
void printTail(int n) {
    if (n == 0) return;
    cout << n << " ";
    printTail(n - 1);
}

// Tail recursive sum → accumulator parameter ke saath
long long sumTail(int n, long long acc = 0) {
    if (n == 0) return acc;
    return sumTail(n - 1, acc + n);          // aakhri kaam = call
}

int main() {
    cout << "Head : "; printHead(5); cout << endl;
    cout << "Tail : "; printTail(5); cout << endl;
    cout << "sumTail(100) = " << sumTail(100) << endl;
    return 0;
}

/*
 *  Output:
 *        Head : 1 2 3 4 5
 *        Tail : 5 4 3 2 1
 *        sumTail(100) = 5050
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.3 : Indirect recursion (isEven / isOdd)                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

bool isOdd(int n);                   // forward declaration zaroori

bool isEven(int n) {
    if (n == 0) return true;
    return isOdd(n - 1);             // dusre function ko call
}

bool isOdd(int n) {
    if (n == 0) return false;
    return isEven(n - 1);            // wapas pehle ko call
}

int main() {
    cout << boolalpha;
    cout << "isEven(10) : " << isEven(10) << endl;
    cout << "isOdd(7)   : " << isOdd(7)   << endl;
    return 0;
}

/*
 *  Output:
 *        isEven(10) : true
 *        isOdd(7)   : true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.4 : Fibonacci → tree recursion vs memoization                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
using namespace std;

long long calls = 0;

// Naive → O(2^n), bahut saari dobara calls
long long fibNaive(int n) {
    ++calls;
    if (n <= 1) return n;
    return fibNaive(n - 1) + fibNaive(n - 2);
}

// Memoized → O(n), har value sirf ek baar
long long fibMemo(int n, vector<long long>& memo) {
    ++calls;
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];          // pehle se hai
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}

int main() {
    int n = 30;

    calls = 0;
    cout << "fibNaive(30) = " << fibNaive(n)
         << "   calls = " << calls << endl;

    calls = 0;
    vector<long long> memo(n + 1, -1);
    cout << "fibMemo(30)  = " << fibMemo(n, memo)
         << "   calls = " << calls << endl;

    return 0;
}

/*
 *  Output:
 *        fibNaive(30) = 832040   calls = 2692537
 *        fibMemo(30)  = 832040   calls = 59
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.5 : Power (fast exponentiation) + sum of digits               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

// a^b in O(log b) → har baar b aadha
long long power(long long a, int b) {
    if (b == 0) return 1;
    long long half = power(a, b / 2);
    return (b % 2 == 0) ? half * half : half * half * a;
}

int sumDigits(int n) {
    if (n == 0) return 0;
    return n % 10 + sumDigits(n / 10);
}

int main() {
    cout << "2^10        = " << power(2, 10)     << endl;
    cout << "3^13        = " << power(3, 13)     << endl;
    cout << "sumDigits() = " << sumDigits(98765) << endl;
    return 0;
}

/*
 *  Output:
 *        2^10        = 1024
 *        3^13        = 1594323
 *        sumDigits() = 35
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.6 : Array / string par recursion                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

int arraySum(const int arr[], int n) {
    if (n == 0) return 0;
    return arr[n - 1] + arraySum(arr, n - 1);
}

bool isPalindrome(const string& s, int l, int r) {
    if (l >= r) return true;                    // beech tak pahunch
    if (s[l] != s[r]) return false;
    return isPalindrome(s, l + 1, r - 1);
}

int binarySearch(const int a[], int lo, int hi, int key) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;               // overflow-safe
    if (a[mid] == key) return mid;
    if (a[mid] < key)  return binarySearch(a, mid + 1, hi, key);
    return binarySearch(a, lo, mid - 1, key);
}

int main() {
    int arr[] = {2, 5, 8, 12, 16, 23, 38};
    cout << "arraySum      : " << arraySum(arr, 7) << endl;

    string w = "racecar";
    cout << boolalpha;
    cout << "racecar palin : " << isPalindrome(w, 0, w.size() - 1)
         << endl;

    cout << "search 23     : index " << binarySearch(arr, 0, 6, 23)
         << endl;
    return 0;
}

/*
 *  Output:
 *        arraySum      : 104
 *        racecar palin : true
 *        search 23     : index 5
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.7 : Tower of Hanoi                                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int moves = 0;

// n disks ko 'from' se 'to' le jao, 'via' ki madad se
void hanoi(int n, char from, char to, char via) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to);            // upar ke n-1 hatao
    cout << "Disk " << n << " : " << from << " → " << to << endl;
    ++moves;
    hanoi(n - 1, via, to, from);            // wapas upar rakho
}

int main() {
    hanoi(3, 'A', 'C', 'B');
    cout << "Total moves = " << moves << "  (2^n - 1)" << endl;
    return 0;
}

/*
 *  Output:
 *        Disk 1 : A → C
 *        Disk 2 : A → B
 *        Disk 1 : C → B
 *        Disk 3 : A → C
 *        Disk 1 : B → A
 *        Disk 2 : B → C
 *        Disk 1 : A → C
 *        Total moves = 7  (2^n - 1)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 21.8 : Backtracking → saare subsets / permutations               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Har element ke liye 2 choice: lo ya chhodo
void subsets(const vector<int>& a, int i, vector<int>& cur) {
    if (i == (int)a.size()) {
        cout << "{ ";
        for (int x : cur) cout << x << " ";
        cout << "} ";
        return;
    }
    cur.push_back(a[i]);            // choose
    subsets(a, i + 1, cur);
    cur.pop_back();                 // un-choose (backtrack)
    subsets(a, i + 1, cur);
}

void permute(string s, int l) {
    if (l == (int)s.size()) { cout << s << " "; return; }
    for (int i = l; i < (int)s.size(); ++i) {
        swap(s[l], s[i]);
        permute(s, l + 1);
        swap(s[l], s[i]);           // wapas pehle jaisa
    }
}

int main() {
    vector<int> a = {1, 2, 3}, cur;
    cout << "Subsets      : "; subsets(a, 0, cur); cout << endl;
    cout << "Permutations : "; permute("ABC", 0);   cout << endl;
    return 0;
}

/*
 *  Output:
 *        Subsets      : { 1 2 3 } { 1 2 } { 1 3 } { 1 } { 2 3 } { 2 }
 *                       { 3 } { }
 *        Permutations : ABC ACB BAC BCA CBA CAB
 */
