#include "ui/expert_menu.hpp"
#include <cstdlib>
#include <iostream>
#include "core/input.hpp"
#include "core/rule_engine.hpp"
#include "dsa/searching.hpp"
#include "dsa/stack_queue.hpp"
#include "ui/demo_menu.hpp"

// Reviews pending cases in the order they arrived (FIFO queue).
void reviewQueue(const string &user) {
    Lines cases = load("cases.txt");
    Queue<int> q; // first in, first reviewed
    for (int i = 0; i < cases.size(); i++) {
        Lines f = split(cases[i], '|');
        if (f.size() >= 7 && f[4] == "Pending review")
            q.push(i);
    }
    if (q.empty())
        cout << "No pending cases.\n";
    int i;
    while (q.pop(i)) {
        showCase(cases[i]);
        Lines f = split(cases[i], '|');
        f[6] = user + " - " + ask("Your advice: ");
        f[4] = "Reviewed";
        cases[i] = join(f, '|');
        save("cases.txt", cases);
        audit(user, "reviewed case " + f[0]);
        if (!number("Next case? 1 yes 0 no: ", 0, 1))
            break;
    }
}

// Asks for the fields of a crop, problem or rule record.
// Editing a rule increases its version number.
string buildLine(const string &file, const Lines &old) {
    if (file == "crops.txt")
        return ask("Crop name: ");
    if (file == "problems.txt") {
        Lines crops = load("crops.txt");
        if (!crops.size()) {
            cout << "Add a crop first.\n";
            return "";
        }
        string code = ask("Code (e.g. P100): "), crop = pick("Crop", crops);
        string name = ask("Problem name: "), advice = ask("Advice: ");
        return code + "|" + crop + "|" + name + "|" + advice;
    }
    ArrayList<Problem> all = problems();
    if (!all.size()) {
        cout << "Add a problem first.\n";
        return "";
    }
    string id = ask("Rule id: "), code = ask("Problem code: "), conds;
    if (binarySearch(all.data(), all.size(), Problem{code, "", "", ""}) < 0) {
        cout << "Unknown problem code: " << code << "\n";
        return "";
    }
    int version = old.size() == 4 ? std::atoi(old[1].c_str()) + 1 : 1;
    do {
        string key =
            pick("Condition type", split("symptom,soil,growth,rain,humidity,stage,severity", ','));
        string value = ask("Value (spelled as in the menus): ");
        conds += (conds.empty() ? "" : ",") + key + "=" + value + ":" +
                 to_string(number("Weight 1-100: ", 1, 100));
    } while (number("Another condition? 1 yes 0 no: ", 0, 1));
    return id + "|" + to_string(version) + "|" + code + "|" + conds;
}

// Adds, edits or deletes records. Two stacks of file snapshots give undo and redo.
void edit(const string &user, const string &file) {
    Stack<string, 20> undo, redo; // snapshots of the whole file
    while (true) {
        Lines v = load(file);
        cout << "\n== " << file << " ==\n";
        list(v);
        cout << "1 Add  2 Edit  3 Delete  4 Undo  5 Redo  0 Back\n";
        int c = number("Choice: ", 0, 5);
        if (c == 0)
            return;
        string before = join(v, '\n');
        if (c >= 4) {
            string snapshot;
            if (!(c == 4 ? undo : redo).pop(snapshot)) {
                cout << "Nothing to do.\n";
                continue;
            }
            (c == 4 ? redo : undo).push(before);
            save(file, split(snapshot, '\n'));
        } else {
            int row = -1;
            if (c > 1) {
                if (!v.size())
                    continue;
                row = number("Line: ", 1, v.size()) - 1;
            }
            if (c == 3)
                v.removeAt(row);
            else {
                string line = buildLine(file, c == 2 ? split(v[row], '|') : Lines());
                if (line.empty())
                    continue;
                if (c == 2)
                    v[row] = line;
                else
                    v.push(line);
            }
            undo.push(before);
            redo.clear();
            save(file, v);
        }
        const char *acts[] = {"", "added to ", "edited ", "deleted from ", "undid change in ",
                              "redid change in "};
        audit(user, string(acts[c]) + file);
    }
}

// Expert menu.
void expert(const string &user) {
    while (true) {
        Lines cases = load("cases.txt");
        int pending = 0;
        for (int i = 0; i < cases.size(); i++) {
            Lines f = split(cases[i], '|');
            if (f.size() >= 7 && f[4] == "Pending review")
                pending++;
        }
        cout << "\n== Expert " << user << " (" << pending
             << " pending) ==\n1 Review queue  2 Crops  3 Problems/advice  4 Rules/symptoms  5 "
                "DSA demo  0 Logout\n";
        int c = number("Choice: ", 0, 5);
        if (c == 0)
            return;
        if (c == 1)
            reviewQueue(user);
        else if (c == 2)
            edit(user, "crops.txt");
        else if (c == 3)
            edit(user, "problems.txt");
        else if (c == 4)
            edit(user, "rules.txt");
        else
            demo();
    }
}
