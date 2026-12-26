#include "core/file_store.hpp"
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>

// Splits a text record into fields using the given separator.
Lines split(const string &s, char sep) {
    Lines out;
    std::stringstream ss(s);
    string p;
    while (std::getline(ss, p, sep))
        out.push(p);
    return out;
}

// Reads all non-empty lines of data/<file>. A missing file gives an empty list.
Lines load(const string &file) {
    std::ifstream in("data/" + file);
    Lines out;
    string s;
    while (std::getline(in, s)) {
        if (!s.empty() && s.back() == '\r')
            s.pop_back();
        if (!s.empty())
            out.push(s);
    }
    return out;
}

// Replaces the whole content of data/<file> with the given lines.
void save(const string &file, const Lines &lines) {
    std::ofstream out("data/" + file);
    if (!out) {
        cout << "Cannot write data/" << file << "\n";
        return;
    }
    for (int i = 0; i < lines.size(); i++)
        out << lines[i] << '\n';
}

// Adds one record to the end of data/<file>.
void append(const string &file, const string &line) {
    std::ofstream out("data/" + file, std::ios::app);
    if (out)
        out << line << '\n';
    else
        cout << "Cannot write data/" << file << "\n";
}

// Records who did what, and when, in audit.txt.
void audit(const string &who, const string &what) {
    std::time_t t = std::time(nullptr);
    char when[20];
    std::strftime(when, sizeof when, "%Y-%m-%d %H:%M", std::localtime(&t));
    append("audit.txt", string(when) + "|" + who + "|" + what);
}

// Joins fields back into one record (the opposite of split).
string join(const Lines &f, char sep) {
    string s;
    for (int i = 0; i < f.size(); i++) {
        if (i)
            s += sep;
        s += f[i];
    }
    return s;
}
