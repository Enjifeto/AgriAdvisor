#pragma once
#include <string>
#include "core/file_store.hpp"

// An agricultural problem. Problems are compared and ordered by their code.
struct Problem { // code|crop|name|advice;advice
    string code, crop, name, advice;
    bool operator<(const Problem &o) const { return code < o.code; }
    bool operator==(const Problem &o) const { return code == o.code; }
};

// One candidate problem found by the analysis.
struct Result {
    string problem;
    int score;
    string detail;
};
