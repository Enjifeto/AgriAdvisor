#include "core/auth.hpp"
#include <iostream>
#include <random>
#include "core/input.hpp"
#include "dsa/searching.hpp"

// Salted, repeated FNV hash. For learning only: use Argon2 or bcrypt in real software.
// User record: username|salt|hash|role|active|mustChange|name|phone|location
string hashPassword(const string &pass, const string &salt) { // learning only, NOT secure
    unsigned long long h = 1469598103934665603ULL;
    for (int round = 0; round < 10000; round++)
        for (unsigned char c : salt + pass) {
            h ^= c;
            h *= 1099511628211ULL;
        }
    return to_string(h);
}

// Returns the line index of a user using the hash table, or -1 if not found.
int findUser(const Lines &users, const string &name) { // hash-based search
    HashTable<int> index;
    for (int i = 0; i < users.size(); i++)
        index.put(split(users[i], '|')[0], i);
    int *at = index.find(name);
    return at ? *at : -1;
}

// Collects account details and saves them. Returns false if the username is taken.
bool createUser(const string &role, bool mustChange) {
    string name = ask("Username: ");
    if (findUser(load("users.txt"), name) >= 0) {
        cout << "Username already exists.\n";
        return false;
    }
    string pass = ask("Password: "), salt = to_string(std::random_device{}());
    string full = ask("Full name: "), phone = ask("Phone: "), place = ask("Location: ");
    append("users.txt", name + "|" + salt + "|" + hashPassword(pass, salt) + "|" + role + "|1|" +
                            (mustChange ? "1|" : "0|") + full + "|" + phone + "|" + place);
    audit(name, "account created (" + role + ")");
    return true;
}
