#include "ui/admin_menu.hpp"
#include <cstdlib>
#include <iostream>
#include "core/auth.hpp"
#include "core/input.hpp"
#include "ui/demo_menu.hpp"

// Manages accounts, roles, the farmer limit and the audit log.
void admin(const string &user) {
    while (true) {
        Lines users = load("users.txt");
        Lines s = load("settings.txt");
        int limit = s.size() ? std::atoi(s[0].c_str()) : 0, farmers = 0;
        for (int i = 0; i < users.size(); i++) {
            Lines uf = split(users[i], '|');
            if (uf.size() > 3 && uf[3] == "farmer")
                farmers++;
        }
        cout << "\n== Admin " << user << " (farmers: " << farmers << "/"
             << (limit ? to_string(limit) : string("unlimited"))
             << ") ==\n1 Accounts  2 Add account  3 Enable/disable  4 Change role  5 "
                "Farmer limit  6 Audit log  7 DSA demo  0 Logout\n";
        int c = number("Choice: ", 0, 7);
        if (c == 0)
            return;
        const Lines roles = split("farmer,expert,admin", ',');
        if (c == 1 || c == 3 || c == 4) {
            if (!users.size()) {
                cout << "No accounts.\n";
                continue;
            }
            for (int i = 0; i < users.size(); i++) {
                Lines f = split(users[i], '|');
                if (f.size() < 5)
                    continue;
                cout << i + 1 << ". " << f[0] << " | " << f[3] << (f[4] == "1" ? "" : " | disabled")
                     << "\n";
            }
        }
        if (c == 2)
            createUser(pick("Role", roles), true);
        if (c == 3 || c == 4) {
            int row = number("Account number: ", 1, users.size()) - 1;
            Lines f = split(users[row], '|');
            if (f.size() < 5) {
                cout << "Corrupted account record.\n";
                continue;
            }
            if (f[0] == user) {
                cout << "You cannot change your own account.\n";
                continue;
            }
            if (c == 3)
                f[4] = f[4] == "1" ? "0" : "1";
            else
                f[3] = pick("Role", roles);
            users[row] = join(f, '|');
            save("users.txt", users);
            audit(user, "updated account " + f[0]);
        }
        if (c == 5) {
            Lines v;
            v.push(to_string(number("Max farmers (0 = no limit): ", 0, 1000000)));
            save("settings.txt", v);
            audit(user, "changed farmer limit");
        }
        if (c == 6) {
            Lines logs = load("audit.txt");
            if (!logs.size())
                cout << "No audit entries yet.\n";
            else
                list(logs);
        }
        if (c == 7)
            demo();
    }
}
