#include "ui/farmer_menu.hpp"
#include <cstdlib>
#include <iostream>
#include "core/input.hpp"
#include "core/rule_engine.hpp"
#include "dsa/searching.hpp"

// Function template: adds x only if it is not already in the list.
template <class T> void addUnique(ArrayList<T> &v, const T &x) {
    if (linearSearch(v.data(), v.size(), x) < 0)
        v.push(x);
}

// Farmer menu: submit a new crop problem or view previous cases.
void farmer(const string &user) {
    while (true) {
        cout << "\n== Farmer " << user << " ==\n1 New analysis  2 My cases  0 Logout\n";
        int c = number("Choice: ", 0, 2);
        if (c == 0)
            return;
        Lines cases = load("cases.txt");
        if (c == 2) {
            bool any = false;
            for (int i = 0; i < cases.size(); i++) {
                Lines f = split(cases[i], '|');
                if (f.size() > 1 && f[1] == user) {
                    showCase(cases[i]);
                    any = true;
                }
            }
            if (!any)
                cout << "No cases submitted yet.\n";
            continue;
        }
        // Step 1: choose the crop
        Lines crops = load("crops.txt");
        if (!crops.size())
            continue;
        string crop = pick("Crop", crops);
        // Step 2: collect the symptoms known for this crop
        Lines symptoms, rules = load("rules.txt");
        ArrayList<Problem> all = problems();
        for (int i = 0; i < rules.size(); i++) { // symptoms come from this crop's rules
            Lines f = split(rules[i], '|');
            if (f.size() != 4)
                continue;
            int at = binarySearch(all.data(), all.size(), Problem{f[2], "", "", ""});
            if (at < 0 || all[at].crop != crop)
                continue;
            Lines conds = split(f[3], ',');
            for (int k = 0; k < conds.size(); k++)
                if (conds[k].rfind("symptom=", 0) == 0)
                    addUnique(symptoms, split(conds[k].substr(8), ':')[0]);
        }
        if (!symptoms.size()) {
            cout << "No rules for this crop yet.\n";
            continue;
        }
        // Step 3: record what the farmer observed
        LinkedList<string> chosen; // dynamic list of observations
        do {
            string s = "symptom=" + pick("Symptom", symptoms);
            if (!chosen.contains(s))
                chosen.pushFront(s);
        } while (number("Another symptom? 1 yes 0 no: ", 0, 1));
        Lines facts;
        for (auto *p = chosen.head; p; p = p->next)
            facts.push(p->value);
        // Step 4: growth and environmental information
        facts.push("soil=" + pick("Soil", split("Very Wet,Normal,Dry", ',')));
        facts.push("growth=" + pick("Growth", split("Slow,Normal", ',')));
        facts.push("rain=" + pick("Recent rain", split("Heavy,Some,None", ',')));
        facts.push("humidity=" + pick("Humidity", split("High,Low,Unknown", ',')));
        facts.push("stage=" +
                   pick("Growth stage", split("Seedling,Vegetative,Flowering,Maturity", ',')));
        facts.push("severity=" + pick("Severity", split("Mild,Moderate,Severe", ',')));
        facts.push("days=" + to_string(number("Days since problem started: ", 0, 365)));

        // Step 5: analyze (reusing loaded problems & rules), save and show the result
        ArrayList<Result> res = analyze(crop, facts, all, rules);
        string out;
        int id = 1;
        for (int i = 0; i < res.size(); i++)
            out += (i ? "^" : "") + res[i].problem + "~" + to_string(res[i].score) + "~" +
                   res[i].detail;
        for (int i = 0; i < cases.size(); i++) {
            int old = std::atoi(cases[i].c_str());
            if (old >= id)
                id = old + 1;
        }
        string line = to_string(id) + "|" + user + "|" + crop + "|" + join(facts, ',') +
                      "|Pending review|" + (out.empty() ? "-" : out) + "|none";
        append("cases.txt", line);
        showCase(line);
    }
}
