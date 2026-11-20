/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                              STRINGS IN C++                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  C++ mein string ke 3 roop:
 *  ────────────────────────────────────────────────────────────────────────────
 *   1) C-STRING      →  char arr[] = "hi";   ('\0' se khatam)
 *   2) std::string   →  string s = "hi";     (modern, safe) ✔
 *   3) string_view   →  sirf dekhne ke liye (C++17, no copy)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  C-STRING  (char array)                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        char name[6] = "Hello";
 *
 *        ┌───┬───┬───┬───┬───┬────┐
 *        │ H │ e │ l │ l │ o │ \0 │   ← null terminator
 *        └───┴───┴───┴───┴───┴────┘
 *
 *  ✔ "Hello" ke 5 letters + '\0' = 6 bytes chahiye
 *  ✔ <cstring> functions:
 *
 *   FUNCTION          KAAM
 *   ────────────────  ───────────────────────────────────────
 *   strlen(s)         length ('\0' ke bina)
 *   strcpy(d, s)      s ko d mein copy
 *   strcat(d, s)      d ke end mein s jodo
 *   strcmp(a, b)      0 = same, <0 / >0 = chhota / bada
 *   strchr(s, c)      character dhundo
 *   strstr(s, sub)    substring dhundo
 *
 *  ⚠ Size check NAHI hota → buffer overflow ka khatra
 *  ⚠ s1 == s2  → ADDRESS compare karta hai, text nahi!
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  std::string  (<string>)                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Apne aap memory manage karta hai (grow / shrink)
 *  ✔ + , == , < , [] sab operators kaam karte hain
 *
 *   METHOD                  KAAM
 *   ──────────────────────  ───────────────────────────────────
 *   size() / length()       length
 *   empty()                 khaali hai?
 *   s[i] / at(i)            character (at → bounds check)
 *   front() / back()        pehla / aakhri char
 *   + / += / append()       jodna
 *   push_back(c)/pop_back() ek char add / remove
 *   insert(pos, str)        beech mein daalo
 *   erase(pos, len)         hatao
 *   replace(pos, len, str)  badlo
 *   substr(pos, len)        tukda nikalo
 *   find(str) / rfind()     dhundo → index ya string::npos
 *   compare(str)            0 = same
 *   c_str()                 const char* (C functions ke liye)
 *   clear()                 khaali karo
 *   starts_with/ends_with   C++20
 *   contains()              C++23
 *
 *  Conversion:
 *        to_string(42)      →  "42"
 *        stoi("42")         →  42      (stol, stoll, stod ...)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  INPUT                                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        cin >> s;            → space par ruk jaata hai
 *        getline(cin, s);     → poori line
 *  ⚠ cin >> ke baad getline → pehle  cin.ignore()  (04 file)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  string_view  (C++17)                                                ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ String ka sirf "window" → pointer + length, COPY nahi
 *  ✔ Read-only function parameters ke liye best
 *        void print(std::string_view sv);
 *  ⚠ Original string khatam ho gayi toh view DANGLING
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE                                                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT           C-string           std::string
 *   ──────────────  ─────────────────  ────────────────────────
 *   Memory          khud manage        automatic
 *   Length          strlen() O(n)      size() O(1)
 *   Compare         strcmp()           ==
 *   Join            strcat() (risky)   +
 *   Safety          overflow possible  safe
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.1 : C-string basics + <cstring>                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <cstring>
using namespace std;

int main() {

    char a[20] = "Hello";
    char b[]   = "World";

    cout << "strlen(a)     : " << strlen(a)  << endl;
    cout << "sizeof(a)     : " << sizeof(a)  << "  (poora buffer)\n";

    strcat(a, " ");                  // a = "Hello "
    strcat(a, b);                    // a = "Hello World"
    cout << "strcat        : " << a << endl;

    char c[20];
    strcpy(c, b);
    cout << "strcpy        : " << c << endl;

    cout << "strcmp(b, c)  : " << strcmp(b, c)       << "  (0 = same)\n";
    cout << "strcmp(a, b)  : " << (strcmp(a, b) < 0 ? "a chhota"
                                                     : "a bada") << endl;
    cout << "strchr 'W'    : " << strchr(a, 'W') << endl;

    return 0;
}

/*
 *  Output:
 *        strlen(a)     : 5
 *        sizeof(a)     : 20  (poora buffer)
 *        strcat        : Hello World
 *        strcpy        : World
 *        strcmp(b, c)  : 0  (0 = same)
 *        strcmp(a, b)  : a chhota
 *        strchr 'W'    : World
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.2 : std::string → create, access, modify                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

int main() {

    string s1 = "Hello";
    string s2("World");
    string s3(5, '*');               // "*****"

    string full = s1 + " " + s2;
    cout << "full      : " << full << " (size " << full.size() << ")\n";
    cout << "s3        : " << s3 << endl;

    cout << "full[0]   : " << full[0]      << endl;
    cout << "back()    : " << full.back()  << endl;

    full += "!";
    full.push_back('!');
    cout << "+= / push : " << full << endl;

    full.insert(5, ",");             // index 5 par
    cout << "insert    : " << full << endl;

    full.erase(full.size() - 2);     // aakhri 2 hatao
    cout << "erase     : " << full << endl;

    full.replace(0, 5, "Hi");        // "Hello" → "Hi"
    cout << "replace   : " << full << endl;

    return 0;
}

/*
 *  Output:
 *        full      : Hello World (size 11)
 *        s3        : *****
 *        full[0]   : H
 *        back()    : d
 *        += / push : Hello World!!
 *        insert    : Hello, World!!
 *        erase     : Hello, World
 *        replace   : Hi, World
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.3 : find, substr, compare                                     │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
using namespace std;

int main() {

    string email = "ankit.dev@example.com";

    size_t at = email.find('@');
    if (at != string::npos) {
        cout << "username : " << email.substr(0, at)  << endl;
        cout << "domain   : " << email.substr(at + 1) << endl;
    }

    cout << "find(\"xyz\") == npos ? "
         << (email.find("xyz") == string::npos ? "haan" : "nahi") << endl;
    cout << "rfind('.') : " << email.rfind('.') << endl;

    string a = "apple", b = "banana";
    cout << boolalpha;
    cout << "a == b     : " << (a == b) << endl;
    cout << "a < b      : " << (a < b)  << "  (dictionary order)\n";
    cout << "compare    : " << a.compare(b) << endl;

    return 0;
}

/*
 *  Output:
 *        username : ankit.dev
 *        domain   : example.com
 *        find("xyz") == npos ? haan
 *        rfind('.') : 17
 *        a == b     : false
 *        a < b      : true  (dictionary order)
 *        compare    : -1
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.4 : Conversion (number ↔ string, case)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

int main() {

    string n = to_string(3.14);
    cout << "to_string(3.14) : " << n << endl;

    int    i = stoi("123") + 1;
    double d = stod("2.5") * 2;
    cout << "stoi + 1        : " << i << endl;
    cout << "stod * 2        : " << d << endl;

    try {
        stoi("abc");                     // number nahi → exception
    } catch (const invalid_argument&) {
        cout << "stoi(\"abc\")     : invalid_argument" << endl;
    }

    string s = "Hello World";
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    cout << "upper           : " << s << endl;
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    cout << "lower           : " << s << endl;

    return 0;
}

/*
 *  Output:
 *        to_string(3.14) : 3.140000
 *        stoi + 1        : 124
 *        stod * 2        : 5
 *        stoi("abc")     : invalid_argument
 *        upper           : HELLO WORLD
 *        lower           : hello world
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.5 : Words split + count (stringstream)                        │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {

    string line = "C++ is fast and C++ is powerful";

    // Space se split
    stringstream ss(line);
    string word;
    vector<string> words;
    while (ss >> word) words.push_back(word);
    cout << "Words : " << words.size() << endl;

    // Custom delimiter se split
    string csv = "ram,shyam,mohan";
    stringstream cs(csv);
    string part;
    cout << "CSV   : ";
    while (getline(cs, part, ',')) cout << "[" << part << "] ";
    cout << endl;

    // Count vowels
    int vowels = 0;
    for (char c : line)
        if (string("aeiouAEIOU").find(c) != string::npos) ++vowels;
    cout << "Vowels: " << vowels << endl;

    return 0;
}

/*
 *  Output:
 *        Words : 7
 *        CSV   : [ram] [shyam] [mohan]
 *        Vowels: 7
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.6 : Palindrome, reverse, character frequency                  │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {

    string s = "madam";
    string r(s.rbegin(), s.rend());            // reverse copy
    cout << s << " palindrome? " << (s == r ? "haan" : "nahi") << endl;

    string text = "programming";
    reverse(text.begin(), text.end());
    cout << "reverse : " << text << endl;

    int freq[26] = {};
    for (char c : string("programming")) freq[c - 'a']++;
    cout << "freq    : ";
    for (int i = 0; i < 26; ++i)
        if (freq[i] > 1) cout << char('a' + i) << "=" << freq[i] << " ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        madam palindrome? haan
 *        reverse : gnimmargorp
 *        freq    : g=2 m=2 r=2
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 25.7 : string_view  (C++17)                                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <string_view>
using namespace std;

// const string& → "literal" pass karo toh temporary string banti
// string_view   → koi copy / allocation nahi
void greet(string_view name) {
    cout << "Hello, " << name << " (" << name.size() << ")\n";
}

int main() {

    greet("Ankit");                     // literal → no allocation
    string s = "Khushi Singh";
    greet(s);                           // std::string bhi chalega

    string_view sv = s;
    sv.remove_suffix(6);                // " Singh" hata, view chhota
    cout << "view   : " << sv << endl;
    cout << "string : " << s  << "  (original same)\n";

    // C++20
    cout << boolalpha;
    cout << "starts_with(\"Khushi\") : " << s.starts_with("Khushi") << endl;

    return 0;
}

/*
 *  Output:
 *        Hello, Ankit (5)
 *        Hello, Khushi Singh (12)
 *        view   : Khushi
 *        string : Khushi Singh  (original same)
 *        starts_with("Khushi") : true
 *
 *  ⚠ string_view kabhi bhi temporary string se mat banao:
 *        string_view bad = string("temp");   // DANGLING!
 */
