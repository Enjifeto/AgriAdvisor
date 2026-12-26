#include "core/rule_engine.hpp"
#include <cstdlib>
#include <iostream>
#include "dsa/searching.hpp"
#include "dsa/sorting.hpp"

// Loads problems.txt and sorts it by code (merge sort) so binary search can be used.
ArrayList<Problem> problems() { // sorted by code
    ArrayList<Problem> out;
    Lines l = load("problems.txt");
    for (int i = 0; i < l.size(); i++) {
        Lines f = split(l[i], '|');
        if (f.size() == 4)
            out.push({f[0], f[1], f[2], f[3]});
    }
    mergeSort(out.data(), out.size(), [](const Problem &a, const Problem &b) { return a < b; });
    return out;
}

// Scores every rule of the chosen crop: matched weight * 100 / total weight.
// At least one symptom must match. Results are ranked with heap sort.
// Rule record: id|version|problemCode|key=value:weight,...
ArrayList<Result> analyze(const string &crop, const Lines &facts,
                          const ArrayList<Problem> &all, const Lines &rules) {
    ArrayList<Result> out;
    for (int i = 0; i < rules.size(); i++) {
        Lines f = split(rules[i], '|');
        if (f.size() != 4)
            continue;
        int at = binarySearch(all.data(), all.size(), Problem{f[2], "", "", ""});
        if (at < 0 || all[at].crop != crop)
            continue;
        Lines conds = split(f[3], ',');
        int total = 0, got = 0;
        bool symptom = false;
        string matched;
        for (int c = 0; c < conds.size(); c++) {
            Lines p = split(conds[c], ':');
            if (p.size() != 2)
                continue;
            int w = std::atoi(p[1].c_str());
            total += w;
            if (linearSearch(facts.data(), facts.size(), p[0]) >= 0) {
                got += w;
                matched += (matched.empty() ? "" : ", ") + p[0];
                if (p[0].rfind("symptom=", 0) == 0)
                    symptom = true;
            }
        }
        if (symptom && total > 0) // snapshot keeps rule version and advice
            out.push({all[at].name, got * 100 / total,
                      "rule " + f[0] + " v" + f[1] + "; matched " + matched +
                          "; advice: " + all[at].advice});
    }
    heapSort(out.data(), out.size(),
             [](const Result &a, const Result &b) { return a.score > b.score; });
    return out;
}

ArrayList<Result> analyze(const string &crop, const Lines &facts) {
    return analyze(crop, facts, problems(), load("rules.txt"));
}

// Displays one stored case.
// Record: id|user|crop|facts|status|results|review
// Results: name~score~detail, separated by ^
void showCase(const string &line) {
    Lines f = split(line, '|');
    if (f.size() < 7) {
        cout << "\n[Malformed case record]\n";
        return;
    }
    cout << "\n------------------------------------------------------------\n"
         << "Case " << f[0] << " | " << f[1] << " | " << f[2] << " | " << f[4]
         << "\nObserved: " << f[3] << "\n";
    int best = 0;
    if (f[5] != "-") {
        Lines r = split(f[5], '^');
        for (int i = 0; i < r.size(); i++) {
            Lines p = split(r[i], '~');
            if (p.size() < 3)
                continue;
            cout << "  " << p[0] << ": " << p[1] << "% match\n     " << p[2] << "\n";
            if (best == 0)
                best = std::atoi(p[1].c_str());
        }
    }
    if (best < 50)
        cout << "Not enough information. Please consult an agricultural expert.\n";
    cout << "Expert review: " << f[6]
         << "\n(Scores show rule matching, not disease probability.)"
         << "\n------------------------------------------------------------\n";
}
