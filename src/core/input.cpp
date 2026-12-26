#include "core/input.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>

// Reads a non-empty value. Separator characters are refused so files stay valid.
string ask(const string &prompt) { // rejects file separator characters
    while (true) {
        cout << prompt;
        string s;
        if (!std::getline(cin, s))
            std::exit(0);
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == string::npos)
            s.clear();
        else
            s = s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
        if (!s.empty() && s.find_first_of("|;:,=^~") == string::npos)
            return s;
        cout << "Required; do not use | ; : , = ^ ~\n";
    }
}

// Reads a whole number between lo and hi, repeating until it is valid.
int number(const string &prompt, int lo, int hi) {
    while (true) {
        std::stringstream ss(ask(prompt));
        int n;
        char extra;
        if (ss >> n && !(ss >> extra) && n >= lo && n <= hi)
            return n;
        cout << "Enter " << lo << " to " << hi << ".\n";
    }
}

// Prints a numbered list.
void list(const Lines &v) {
    for (int i = 0; i < v.size(); i++)
        cout << "  " << i + 1 << ". " << v[i] << "\n";
}

// Shows a menu and returns the chosen item.
string pick(const string &title, const Lines &v) {
    cout << title << ":\n";
    list(v);
    return v[number("Choice: ", 1, v.size()) - 1];
}
