#pragma once
#include "core/models.hpp"

// Loads problems.txt and sorts it by code (merge sort) so binary search can be used.
ArrayList<Problem> problems();

// Scores every rule of the chosen crop using preloaded problems and rules.
ArrayList<Result> analyze(const string &crop, const Lines &facts,
                          const ArrayList<Problem> &all, const Lines &rules);

// Scores every rule of the chosen crop: matched weight * 100 / total weight.
// At least one symptom must match. Results are ranked with heap sort.
// Rule record: id|version|problemCode|key=value:weight,...
ArrayList<Result> analyze(const string &crop, const Lines &facts);

// Displays one stored case.
// Record: id|user|crop|facts|status|results|review
// Results: name~score~detail, separated by ^
void showCase(const string &line);
