#pragma once
#include <iostream>
#include <string>
#include "dsa/lists.hpp"

using std::cin;
using std::cout;
using std::string;
using std::to_string;
using Lines = ArrayList<string>;

// Splits a text record into fields using the given separator.
Lines split(const string &s, char sep);

// Reads all non-empty lines of data/<file>. A missing file gives an empty list.
Lines load(const string &file);

// Replaces the whole content of data/<file> with the given lines.
void save(const string &file, const Lines &lines);

// Adds one record to the end of data/<file>.
void append(const string &file, const string &line);

// Records who did what, and when, in audit.txt.
void audit(const string &who, const string &what);

// Joins fields back into one record (the opposite of split).
string join(const Lines &f, char sep);
