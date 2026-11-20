/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   REGULAR EXPRESSIONS  (<regex>, C++11)                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Regex kya hai?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Text ka PATTERN likhne ki chhoti language
 *  ✔ Kaam: validate (email sahi hai?), search (saare numbers
 *    nikalo), replace (phone number chhupao), split
 *  ✔ Header:  #include <regex>
 *
 *        regex  r(R"(\d{10})");      // 10 digit ka pattern
 *
 *  ✔ R"( ... )" → RAW STRING. Backslash double nahi karna padta
 *        "\\d+"   (normal string)   ==   R"(\d+)"   (raw) ✔
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  PATTERN SYNTAX  (ECMAScript, default)                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   SYMBOL     MATLAB                      EXAMPLE
 *   ─────────  ──────────────────────────  ─────────────────────
 *   .          koi bhi ek char             a.c  → abc, a9c
 *   \d  \D     digit / non-digit           \d\d → 42
 *   \w  \W     word char [A-Za-z0-9_]      \w+  → hello_1
 *   \s  \S     whitespace / non-space      a\sb → "a b"
 *   [abc]      a, b ya c                   [aeiou]
 *   [^abc]     a, b, c ke alawa            [^0-9]
 *   [a-z]      range                       [A-Z][a-z]+
 *   ^   $      line ka start / end         ^Hi  , end$
 *   \b         word boundary               \bcat\b
 *   |          OR                          cat|dog
 *   ( )        group (capture)             (\d+)-(\d+)
 *   (?: )      group, capture NAHI         (?:ab)+
 *
 *   QUANTIFIER  MATLAB
 *   ──────────  ───────────────────────────────
 *   *           0 ya zyada
 *   +           1 ya zyada
 *   ?           0 ya 1 (optional)
 *   {n}         exactly n
 *   {n,}        n ya zyada
 *   {n,m}       n se m tak
 *   *?  +?      LAZY (kam se kam match)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  MAIN FUNCTIONS / CLASSES                                            ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   NAAM                    KAAM
 *   ──────────────────────  ──────────────────────────────────
 *   regex                   compiled pattern
 *   regex_match(s, r)       POORI string match? → bool
 *   regex_search(s, m, r)   string mein KAHIN bhi match?
 *   smatch                  match result (m[0], m[1] ...)
 *   sregex_iterator         saare matches ek-ek karke
 *   sregex_token_iterator   split / sirf groups nikalna
 *   regex_replace(s, r, f)  match ko replace ($1, $2 groups)
 *
 *  ✔ match vs search:
 *        regex_match ("abc123", R"(\d+)")   → false (poora nahi)
 *        regex_search("abc123", R"(\d+)")   → true  (123 mila)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  FLAGS  &  GALTIYAN                                                  ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        regex r("hello", regex::icase);     // case ignore
 *
 *  ⚠ regex banana MEHENGA hai → loop ke andar mat banao,
 *    ek baar banao (static const / bahar) aur reuse karo
 *  ⚠ Galat pattern → regex_error exception (try-catch karo)
 *  ⚠ std::regex slow hai → bahut bade text ke liye simple
 *    find() ya library (RE2, CTRE) better
 *  ⚠ smatch temporary string par mat use karo
 *        regex_search(getName(), m, r);   ✘ dangling
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.1 : regex_match → validation (email, phone)                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
using namespace std;

int main() {

    const regex phone(R"([6-9]\d{9})");                // India mobile
    const regex email(R"([\w.+-]+@[\w-]+(\.[\w-]+)+)");

    string phones[] = {"9876543210", "1234567890", "98765"};
    for (const string& p : phones)
        cout << p << " → " << (regex_match(p, phone) ? "✔" : "✘")
             << endl;

    string emails[] = {"ankit@gmail.com", "a.b+1@site.co.in",
                       "wrong@", "no-at.com"};
    for (const string& e : emails)
        cout << e << " → " << (regex_match(e, email) ? "✔" : "✘")
             << endl;

    return 0;
}

/*
 *  Output:
 *        9876543210 → ✔
 *        1234567890 → ✘
 *        98765 → ✘
 *        ankit@gmail.com → ✔
 *        a.b+1@site.co.in → ✔
 *        wrong@ → ✘
 *        no-at.com → ✘
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.2 : regex_search + groups (smatch)                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
using namespace std;

int main() {

    string log = "[ERROR] 2026-11-19 14:05 Disk full on drive D";

    // 3 groups: year, month, day
    regex date(R"((\d{4})-(\d{2})-(\d{2}))");
    smatch m;

    if (regex_search(log, m, date)) {
        cout << "Poora match : " << m[0]           << endl;
        cout << "Year        : " << m[1]           << endl;
        cout << "Month       : " << m[2]           << endl;
        cout << "Day         : " << m[3]           << endl;
        cout << "Position    : " << m.position(0)  << endl;
        cout << "Pehle       : " << m.prefix()     << endl;
        cout << "Baad mein   : " << m.suffix()     << endl;
    }

    // match vs search ka fark
    string s = "abc123";
    regex num(R"(\d+)");
    cout << boolalpha;
    cout << "\nregex_match  → " << regex_match(s, num)  << endl;
    cout << "regex_search → " << regex_search(s, num) << endl;

    return 0;
}

/*
 *  Output:
 *        Poora match : 2026-11-19
 *        Year        : 2026
 *        Month       : 11
 *        Day         : 19
 *        Position    : 8
 *        Pehle       : [ERROR]
 *        Baad mein   :  14:05 Disk full on drive D
 *
 *        regex_match  → false
 *        regex_search → true
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.3 : sregex_iterator → saare matches nikalna                   │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
using namespace std;

int main() {

    string text = "Pen 10, Notebook 120, Bag 1500 aur Bottle 85";
    regex item(R"((\w+) (\d+))");                // naam + price

    int total = 0;
    auto begin = sregex_iterator(text.begin(), text.end(), item);
    auto end   = sregex_iterator();              // default = end

    for (auto it = begin; it != end; ++it) {
        const smatch& m = *it;
        cout << m[1] << " = " << m[2] << endl;
        total += stoi(m[2]);
    }
    cout << "Items : " << distance(begin, end) << endl;
    cout << "Total : " << total << endl;

    return 0;
}

/*
 *  Output:
 *        Pen = 10
 *        Notebook = 120
 *        Bag = 1500
 *        Bottle = 85
 *        Items : 4
 *        Total : 1715
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.4 : regex_replace → mask, format, clean                       │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
using namespace std;

int main() {

    // 1) Phone ke beech ke digits chhupao
    string p = "Call 9876543210 now";
    cout << regex_replace(p, regex(R"((\d{2})\d{6}(\d{2}))"), "$1******$2")
         << endl;

    // 2) Date format badlo: YYYY-MM-DD → DD/MM/YYYY
    string d = "Start 2026-11-19, end 2026-12-31";
    cout << regex_replace(d, regex(R"((\d{4})-(\d{2})-(\d{2}))"),
                          "$3/$2/$1") << endl;

    // 3) Extra spaces hatao
    string messy = "C++    is     really   fast";
    cout << regex_replace(messy, regex(R"(\s+)"), " ") << endl;

    // 4) Sirf pehla match replace
    string s = "a1 b2 c3";
    cout << regex_replace(s, regex(R"(\d)"), "#",
                          regex_constants::format_first_only) << endl;

    return 0;
}

/*
 *  Output:
 *        Call 98******10 now
 *        Start 19/11/2026, end 31/12/2026
 *        C++ is really fast
 *        a# b2 c3
 *
 *  ✔ $0 = poora match, $1 $2 ... = groups, $$ = "$" khud
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.5 : Split string (sregex_token_iterator)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
#include <vector>
using namespace std;

int main() {

    string csv = "apple, banana;cherry ,  mango|grape";
    regex sep(R"(\s*[,;|]\s*)");                 // , ; | separators

    // -1 → jo match NAHI hua woh do (yaani separator ke beech)
    sregex_token_iterator it(csv.begin(), csv.end(), sep, -1), end;
    vector<string> parts(it, end);

    for (size_t i = 0; i < parts.size(); ++i)
        cout << i << ": [" << parts[i] << "]" << endl;

    // Sirf group 1 nikalna → key=value se keys
    string cfg = "host=localhost port=8080 user=admin";
    regex kv(R"((\w+)=(\w+))");
    cout << "keys : ";
    for (sregex_token_iterator k(cfg.begin(), cfg.end(), kv, 1), e;
         k != e; ++k)
        cout << *k << " ";
    cout << endl;

    return 0;
}

/*
 *  Output:
 *        0: [apple]
 *        1: [banana]
 *        2: [cherry]
 *        3: [mango]
 *        4: [grape]
 *        keys : host port user
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.6 : icase, greedy vs lazy, word boundary                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
using namespace std;

int main() {

    // 1) Case-insensitive
    regex r("hello", regex::icase);
    cout << boolalpha;
    cout << "icase HeLLo   → " << regex_match("HeLLo", r) << endl;

    // 2) Greedy vs Lazy
    string html = "<b>bold</b> and <i>italic</i>";
    smatch m;
    regex_search(html, m, regex("<.+>"));
    cout << "greedy <.+>   → " << m[0] << endl;
    regex_search(html, m, regex("<.+?>"));
    cout << "lazy   <.+?>  → " << m[0] << endl;

    // 3) Word boundary → sirf poora word "cat"
    string s = "cat catalog bobcat cat";
    regex word(R"(\bcat\b)");
    auto n = distance(sregex_iterator(s.begin(), s.end(), word),
                      sregex_iterator());
    cout << "\\bcat\\b count → " << n << endl;

    return 0;
}

/*
 *  Output:
 *        icase HeLLo   → true
 *        greedy <.+>   → <b>bold</b> and <i>italic</i>
 *        lazy   <.+?>  → <b>
 *        \bcat\b count → 2
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 49.7 : regex_error + performance tip                             │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <regex>
#include <string>
#include <vector>
using namespace std;

bool isValidUser(const string& u) {
    // ✔ static → regex sirf PEHLI call par banega, phir reuse
    static const regex pat(R"([a-zA-Z]\w{2,15})");
    return regex_match(u, pat);
}

int main() {

    // 1) Galat pattern → exception
    try {
        regex bad("(abc");                       // ")" missing
    } catch (const regex_error& e) {
        cout << "regex_error pakda: code " << e.code() << endl;
    }

    // 2) Reuse wala function
    vector<string> users = {"ankit_01", "1rahul", "ab", "Neha"};
    for (const string& u : users)
        cout << u << " → " << (isValidUser(u) ? "valid" : "invalid")
             << endl;

    return 0;
}

/*
 *  Output:
 *        regex_error pakda: code 5
 *        ankit_01 → valid
 *        1rahul → invalid
 *        ab → invalid
 *        Neha → valid
 *
 *  ✔ code 5 = error_paren (bracket mismatch)
 *  ⚠ Error code number compiler par depend kar sakta hai
 */
