/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                   COMMAND LINE ARGUMENTS  (argc, argv)                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  Command line arguments kya hain?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Program chalate waqt terminal se diye gaye values
 *        prog.exe  input.txt  -v  --size=10
 *  ✔ Program bina dobara compile kiye alag-alag input le sakta
 *  ✔ Asli tools aise hi chalte hain:  g++ file.cpp -o out
 *                                     git commit -m "msg"
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  SYNTAX                                                              ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        int main(int argc, char* argv[])  { ... }
 *        int main(int argc, char** argv)   { ... }   // same
 *
 *   NAAM    TYPE       MATLAB
 *   ──────  ─────────  ────────────────────────────────────────
 *   argc    int        argument COUNT (program ka naam bhi)
 *   argv    char*[]    C-strings ka array
 *
 *        prog.exe  hello  42
 *
 *        argc = 3
 *        argv[0] → "prog.exe"     (program ka naam / path)
 *        argv[1] → "hello"
 *        argv[2] → "42"           ⚠ STRING hai, int nahi!
 *        argv[3] → nullptr        (standard guarantee)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  ZAROORI BAATEIN                                                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  ✔ Har argument STRING aata hai → number chahiye toh convert:
 *        stoi(argv[1])  /  stod(argv[1])   (<string>)
 *  ✔ Space se arguments alag hote hain
 *        prog.exe hello world     → 2 arguments
 *        prog.exe "hello world"   → 1 argument (quotes)
 *  ✔ argv[i] use karne se PEHLE argc check karo
 *  ⚠ argv[1] bina check → argc = 1 par crash / UB
 *  ✔ main ka return = EXIT CODE  (0 = success, non-zero = error)
 *        Windows: echo %errorlevel%    Linux: echo $?
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  ARGUMENTS KAISE DEIN?                                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   Terminal:
 *        g++ -std=c++20 29_CommandLineArguments.cpp -o cla
 *        .\cla.exe  Ankit 20 -v         (Windows PowerShell)
 *        ./cla      Ankit 20 -v         (Linux / Mac)
 *
 *  ⚠ Code Runner (Ctrl+Alt+N) koi argument NAHI deta.
 *    Isliye neeche ke programs mein: agar argument nahi mile
 *    toh DEMO arguments use ho jaate hain, taaki output dikhe.
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  common patterns                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   PATTERN              EXAMPLE              KAAM
 *   ───────────────────  ───────────────────  ───────────────────
 *   positional           copy a.txt b.txt     order se matlab
 *   short flag           -v                   on / off switch
 *   long flag            --verbose            same, readable
 *   key=value            --size=10            value ke saath
 *   flag + next value    -o out.exe           agla arg value
 *   help                 -h / --help          usage dikhao
 *
 *  ✔ Bade projects → library use karo (CLI11, cxxopts)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 29.1 : argc aur argv print karna                                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {

    cout << "argc = " << argc << endl;

    for (int i = 0; i < argc; ++i)
        cout << "argv[" << i << "] = " << argv[i] << endl;

    // argv[argc] hamesha nullptr hota hai
    cout << "argv[argc] null? " << (argv[argc] == nullptr ? "haan" : "na")
         << endl;

    if (argc == 1)
        cout << "⚠ Koi argument nahi diya (sirf program ka naam)\n";

    return 0;
}

/*
 *  Output (Code Runner, bina argument):
 *        argc = 1
 *        argv[0] = D:\...\29_CommandLineArguments.exe
 *        argv[argc] null? haan
 *        ⚠ Koi argument nahi diya (sirf program ka naam)
 *
 *  Output (.\prog.exe hello 42):
 *        argc = 3
 *        argv[0] = .\prog.exe
 *        argv[1] = hello
 *        argv[2] = 42
 *        argv[argc] null? haan
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 29.2 : argv → vector<string> (modern style)                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {

    // argv[1] se aakhri tak → vector mein (program naam chhod ke)
    vector<string> args(argv + 1, argv + argc);

    if (args.empty())                         // demo fallback
        args = {"apple", "banana", "\"two words\""};

    cout << "Total args : " << args.size() << endl;
    for (size_t i = 0; i < args.size(); ++i)
        cout << i + 1 << ". " << args[i]
             << "  (length " << args[i].size() << ")" << endl;

    // std::string ke saare functions ab use kar sakte ho
    cout << "Pehla arg uppercase: ";
    for (char c : args[0]) cout << (char)toupper(c);
    cout << endl;

    return 0;
}

/*
 *  Output (bina argument → demo):
 *        Total args : 3
 *        1. apple  (length 5)
 *        2. banana  (length 6)
 *        3. "two words"  (length 11)
 *        Pehla arg uppercase: APPLE
 *
 *  ✔ vector<string> args(argv + 1, argv + argc);
 *    → yeh ek line yaad rakho, sabse kaam ki hai
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 29.3 : Numbers lena → stoi / stod + error handling               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

int main(int argc, char* argv[]) {

    vector<string> args(argv + 1, argv + argc);
    if (args.empty()) args = {"10", "20.5", "abc", "7x", "99999999999"};

    double sum = 0;
    for (const string& s : args) {
        try {
            size_t used = 0;
            double v = stod(s, &used);           // kitne char padhe
            if (used != s.size())
                throw invalid_argument("extra chars");
            if (s.find('.') == string::npos)      // int range check
                (void)stoi(s);
            sum += v;
            cout << "✔ " << s << endl;
        } catch (const invalid_argument&) {
            cout << "✘ " << s << " → number nahi hai" << endl;
        } catch (const out_of_range&) {
            cout << "✘ " << s << " → bahut bada number" << endl;
        }
    }
    cout << "Sum = " << sum << endl;

    return 0;
}

/*
 *  Output (bina argument → demo):
 *        ✔ 10
 *        ✔ 20.5
 *        ✘ abc → number nahi hai
 *        ✘ 7x → number nahi hai
 *        ✘ 99999999999 → bahut bada number
 *        Sum = 30.5
 *
 *  ⚠ atoi("abc") → 0 deta hai, error nahi batata. stoi better.
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 29.4 : Flags parse karna (-v, --name=, -o value)                 │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Options {
    bool   verbose = false;
    string name    = "Guest";
    string output  = "a.out";
    vector<string> files;                      // baaki positional
};

Options parse(const vector<string>& args) {
    Options o;
    for (size_t i = 0; i < args.size(); ++i) {
        const string& a = args[i];
        if (a == "-v" || a == "--verbose")
            o.verbose = true;
        else if (a.rfind("--name=", 0) == 0)            // starts with
            o.name = a.substr(7);
        else if (a == "-o" && i + 1 < args.size())      // agla arg
            o.output = args[++i];
        else
            o.files.push_back(a);
    }
    return o;
}

int main(int argc, char* argv[]) {

    vector<string> args(argv + 1, argv + argc);
    if (args.empty())
        args = {"main.cpp", "-v", "--name=Ankit", "-o", "app.exe",
                "util.cpp"};

    Options o = parse(args);

    cout << boolalpha;
    cout << "verbose : " << o.verbose << endl;
    cout << "name    : " << o.name    << endl;
    cout << "output  : " << o.output  << endl;
    cout << "files   : ";
    for (const string& f : o.files) cout << f << " ";
    cout << endl;

    return 0;
}

/*
 *  Output (bina argument → demo):
 *        verbose : true
 *        name    : Ankit
 *        output  : app.exe
 *        files   : main.cpp util.cpp
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 29.5 : Usage message + exit code (real tool jaisa)               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <string>
#include <cstdlib>                 // EXIT_SUCCESS, EXIT_FAILURE
using namespace std;

int usage(const char* prog) {
    cerr << "Usage: " << prog << " <num1> <op> <num2>\n"
         << "   op : + - x /\n"
         << "   eg : " << prog << " 12 x 5\n";
    return EXIT_FAILURE;                       // 1
}

int main(int argc, char* argv[]) {

    // Demo: agar argument nahi diye toh fake argv bana lo
    const char* demo[] = {"calc", "12", "x", "5", nullptr};
    if (argc == 1) { argc = 4; argv = const_cast<char**>(demo); }

    if (argc != 4) return usage(argv[0]);

    double a, b;
    try { a = stod(argv[1]); b = stod(argv[3]); }
    catch (...) { return usage(argv[0]); }

    string op = argv[2];
    double r;
    if      (op == "+") r = a + b;
    else if (op == "-") r = a - b;
    else if (op == "x") r = a * b;     // * shell mein wildcard hai
    else if (op == "/") {
        if (b == 0) { cerr << "Error: 0 se divide\n"; return 2; }
        r = a / b;
    }
    else return usage(argv[0]);

    cout << a << " " << op << " " << b << " = " << r << endl;
    return EXIT_SUCCESS;                       // 0
}

/*
 *  Output (bina argument → demo):
 *        12 x 5 = 60
 *
 *  Output (.\calc.exe 5):
 *        Usage: .\calc.exe <num1> <op> <num2>
 *           op : + - x /
 *           eg : .\calc.exe 12 x 5
 *        (exit code 1)
 *
 *  ⚠ Linux/PowerShell mein  *  wildcard ban jaata hai
 *    (files ke naam aa jaate) → isliye "x" use kiya
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 29.6 : argv[1] se file padhna (line + word count)                │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {

    string path;
    if (argc >= 2) path = argv[1];
    else {                                     // demo file banao
        path = "cla_demo.txt";
        ofstream("cla_demo.txt") << "C++ is fast\nargv is easy\n"
                                    "practice daily\n";
    }

    ifstream in(path);
    if (!in) {
        cerr << "File nahi khuli: " << path << endl;
        return 1;
    }

    int lines = 0, words = 0, chars = 0;
    string line, w;
    while (getline(in, line)) {
        ++lines;
        chars += line.size();
        istringstream ss(line);
        while (ss >> w) ++words;
    }

    cout << "File  : " << path  << endl;
    cout << "Lines : " << lines << endl;
    cout << "Words : " << words << endl;
    cout << "Chars : " << chars << endl;

    if (argc < 2) remove("cla_demo.txt");      // demo saaf
    return 0;
}

/*
 *  Output (bina argument → demo):
 *        File  : cla_demo.txt
 *        Lines : 3
 *        Words : 8
 *        Chars : 37
 *
 *  ✔ Real use:  .\wc.exe notes.txt
 */
