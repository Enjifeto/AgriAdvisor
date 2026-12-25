#pragma once
#include "core/file_store.hpp"

// Reads a non-empty value. Separator characters are refused so files stay valid.
string ask(const string &prompt);

// Reads a whole number between lo and hi, repeating until it is valid.
int number(const string &prompt, int lo, int hi);

// Prints a numbered list.
void list(const Lines &v);

// Shows a menu and returns the chosen item.
string pick(const string &title, const Lines &v);
