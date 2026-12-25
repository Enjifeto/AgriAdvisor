#pragma once
#include "core/file_store.hpp"

// Salted, repeated FNV hash. For learning only: use Argon2 or bcrypt in real software.
// User record: username|salt|hash|role|active|mustChange|name|phone|location
string hashPassword(const string &pass, const string &salt);

// Returns the line index of a user using the hash table, or -1 if not found.
int findUser(const Lines &users, const string &name);

// Collects account details and saves them. Returns false if the username is taken.
bool createUser(const string &role, bool mustChange);
