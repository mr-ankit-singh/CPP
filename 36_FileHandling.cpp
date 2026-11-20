/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                         FILE HANDLING  (fstream)                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *  File handling kyun?
 *  ────────────────────────────────────────────────────────────────────────────
 *  ✔ Program band hone par variables ka data GAYAB
 *  ✔ File mein likho → data permanent (disk par)
 *  ✔ Header:  #include <fstream>
 *
 *   CLASS       KAAM                     cin/cout jaisa
 *   ──────────  ───────────────────────  ───────────────────
 *   ofstream    file mein LIKHNA         cout jaisa  <<
 *   ifstream    file se PADHNA           cin jaisa   >>
 *   fstream     dono (read + write)
 *
 *  ✔ Folder / file manage (copy, delete, list) ke liye
 *    ../InstallingLibraries/FileSystem/  dekho
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   1)  FILE KHOLNA  &  BAND KARNA                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *        std::ofstream out("data.txt");          // constructor
 *        std::ofstream out;  out.open("data.txt");
 *
 *        if (!out) { error }          // ya  !out.is_open()
 *        out.close();                 // ya scope khatam → auto
 *
 *  ✔ Destructor file khud band kar deta hai (RAII)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   2)  OPEN MODES  (ios::  flags,  |  se jodo)                             ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   MODE          MATLAB
 *   ────────────  ─────────────────────────────────────────────
 *   ios::in       padhne ke liye (ifstream ka default)
 *   ios::out      likhne ke liye, purana data MITA deta hai
 *   ios::app      har write END mein (append)
 *   ios::ate      khulte hi end par jao (beech mein bhi likh sakte)
 *   ios::trunc    purana content mita do
 *   ios::binary   binary mode (no newline conversion)
 *
 *        std::ofstream log("log.txt", std::ios::app);
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   3)  PADHNE KE TARIKE                                                    ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   TARIKA                     KAB
 *   ─────────────────────────  ─────────────────────────────────
 *   in >> word                 space se alag words / numbers
 *   getline(in, line)          poori line
 *   in.get(ch)                 ek character (space bhi)
 *   in.read(buf, n)            binary bytes
 *
 *  ✔ Loop:  while (getline(in, line)) { ... }
 *  ⚠ while (!in.eof()) → GALAT pattern (aakhri line do baar)
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   4)  STREAM STATE                                                        ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION     TRUE KAB
 *   ───────────  ───────────────────────────────────────────────
 *   good()       sab theek
 *   eof()        file end tak pahunch gaye
 *   fail()       format galat (number ki jagah text) / open fail
 *   bad()        serious I/O error
 *   clear()      error flags reset
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   5)  FILE POINTER  (seek / tell)                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   FUNCTION       KAAM
 *   ─────────────  ───────────────────────────────────────────
 *   tellg()        read position (get)
 *   tellp()        write position (put)
 *   seekg(n, dir)  read position badlo
 *   seekp(n, dir)  write position badlo
 *   dir = ios::beg / ios::cur / ios::end
 *
 *
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║   QUICK TABLE  →  Text vs Binary                                          ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 *
 *   POINT          TEXT FILE             BINARY FILE
 *   ─────────────  ────────────────────  ────────────────────────
 *   Padh sakte?    notepad mein HAAN     NAHI (bytes)
 *   Size           bada (123 = 3 byte)   chhota (int = 4 byte)
 *   Speed          slow (convert)        tez
 *   Functions      << >> getline         write() read()
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.1 : File likhna + padhna (basic)                              │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {

    // 1. Likho
    ofstream out("demo_notes.txt");
    if (!out) { cout << "file nahi khuli\n"; return 1; }
    out << "Line 1: Hello File\n";
    out << "Line 2: C++ is fun\n";
    out << "Line 3: " << 42 << " " << 3.14 << "\n";
    out.close();

    // 2. Padho (line by line)
    ifstream in("demo_notes.txt");
    string line;
    while (getline(in, line))
        cout << "[read] " << line << endl;
    in.close();

    remove("demo_notes.txt");             // cleanup
    return 0;
}

/*
 *  Output:
 *        [read] Line 1: Hello File
 *        [read] Line 2: C++ is fun
 *        [read] Line 3: 42 3.14
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.2 : Append mode (log file)                                    │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void logMsg(const string& msg) {
    ofstream log("demo_app.log", ios::app);   // end mein jodo
    log << "[LOG] " << msg << "\n";
}                                             // auto close

int main() {

    remove("demo_app.log");
    logMsg("App started");
    logMsg("User logged in");
    logMsg("App closed");

    ifstream in("demo_app.log");
    cout << in.rdbuf();                       // poori file ek saath

    in.close();
    remove("demo_app.log");
    return 0;
}

/*
 *  Output:
 *        [LOG] App started
 *        [LOG] User logged in
 *        [LOG] App closed
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.3 : Words, numbers aur characters padhna                      │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {

    ofstream("demo_marks.txt") << "Shivani 85\nMuskan 72\nNandini 91\n";

    // >> se word + number
    ifstream in("demo_marks.txt");
    string name;
    int marks, total = 0, count = 0;
    while (in >> name >> marks) {
        cout << name << " → " << marks << endl;
        total += marks; ++count;
    }
    cout << "Average = " << (double)total / count << endl;
    in.close();

    // get() se characters gino
    ifstream in2("demo_marks.txt");
    char ch; int lines = 0, chars = 0;
    while (in2.get(ch)) { ++chars; if (ch == '\n') ++lines; }
    cout << "Lines = " << lines << ", Chars = " << chars << endl;
    in2.close();

    remove("demo_marks.txt");
    return 0;
}

/*
 *  Output:
 *        Shivani → 85
 *        Muskan → 72
 *        Nandini → 91
 *        Average = 82.6667
 *        Lines = 3, Chars = 32
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.4 : CSV file → struct mein load                               │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Employee { string name; string dept; double salary; };

int main() {

    ofstream("demo_emp.csv") << "name,dept,salary\n"
                                "Dev,IT,55000\n"
                                "Muskan,HR,48000\n"
                                "Ankit,IT,62000\n";

    ifstream in("demo_emp.csv");
    string line;
    getline(in, line);                         // header skip

    vector<Employee> list;
    while (getline(in, line)) {
        stringstream ss(line);
        Employee e;
        string sal;
        getline(ss, e.name, ',');
        getline(ss, e.dept, ',');
        getline(ss, sal, ',');
        e.salary = stod(sal);
        list.push_back(e);
    }
    in.close();

    double itTotal = 0;
    for (const auto& e : list) {
        cout << e.name << " (" << e.dept << ") : " << e.salary << endl;
        if (e.dept == "IT") itTotal += e.salary;
    }
    cout << "IT total salary = " << itTotal << endl;

    remove("demo_emp.csv");
    return 0;
}

/*
 *  Output:
 *        Dev (IT) : 55000
 *        Muskan (HR) : 48000
 *        Ankit (IT) : 62000
 *        IT total salary = 117000
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.5 : Binary file → struct write / read                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Binary ke liye fixed-size data (std::string NAHI, pointer hai)
struct Record {
    int  id;
    char name[20];
    double score;
};

int main() {

    Record data[3] = {{1, "Alpha", 9.5}, {2, "Beta", 7.25},
                      {3, "Gamma", 8.0}};

    ofstream out("demo_records.bin", ios::binary);
    out.write(reinterpret_cast<const char*>(data), sizeof(data));
    out.close();

    // Seedha 2nd record padho (seekg se jump)
    ifstream in("demo_records.bin", ios::binary);
    in.seekg(1 * sizeof(Record), ios::beg);
    Record r;
    in.read(reinterpret_cast<char*>(&r), sizeof(r));
    cout << "Record #2 : " << r.id << " " << r.name << " " << r.score
         << endl;

    in.seekg(0, ios::end);
    cout << "File size : " << in.tellg() << " bytes ("
         << sizeof(Record) << " x 3)\n";
    in.close();

    remove("demo_records.bin");
    return 0;
}

/*
 *  Output:
 *        Record #2 : 2 Beta 7.25
 *        File size : 96 bytes (32 x 3)
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.6 : fstream → read + update same file                         │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {

    ofstream("demo_counter.txt") << "0000";

    // in | out → padh bhi sakte, likh bhi sakte
    fstream f("demo_counter.txt", ios::in | ios::out);
    for (int i = 0; i < 3; ++i) {
        int value;
        f.seekg(0);                  // shuru se padho
        f >> value;
        f.clear();                   // eof flag reset
        f.seekp(0);                  // shuru par likho
        f.width(4); f.fill('0');
        f << value + 1;
        f.flush();
    }
    f.seekg(0);
    string result;
    f >> result;
    cout << "counter = " << result << endl;
    f.close();

    remove("demo_counter.txt");
    return 0;
}

/*
 *  Output:
 *        counter = 0003
 */


// ┌───────────────────────────────────────────────────────────────────────────┐
// │  PROGRAM 36.7 : Error handling + stream states                            │
// └───────────────────────────────────────────────────────────────────────────┘

#include <iostream>
#include <fstream>
using namespace std;

int main() {

    // 1. File exist nahi karti
    ifstream missing("does_not_exist_123.txt");
    cout << boolalpha;
    cout << "is_open : " << missing.is_open() << endl;
    cout << "fail()  : " << missing.fail()    << endl;

    // 2. Format galat (number ki jagah text)
    ofstream("demo_bad.txt") << "12 abc 34";
    ifstream in("demo_bad.txt");
    int n;
    while (true) {
        if (in >> n) { cout << "number: " << n << endl; continue; }
        if (in.eof()) break;
        cout << "galat data mila, skip\n";
        in.clear();                  // fail flag hatao
        string junk; in >> junk;     // kharab word nikaal do
    }
    in.close();
    remove("demo_bad.txt");

    // 3. Exceptions on karna (optional)
    ifstream strict;
    strict.exceptions(ios::failbit);
    try { strict.open("nope_456.txt"); }
    catch (const ios_base::failure&) { cout << "exception: open fail\n"; }

    return 0;
}

/*
 *  Output:
 *        is_open : false
 *        fail()  : true
 *        number: 12
 *        galat data mila, skip
 *        number: 34
 *        exception: open fail
 */
