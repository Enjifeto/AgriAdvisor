// APAAS entry point: first-time setup, registration and login.
#include <cstdlib>
#include <iostream>
#include "core/auth.hpp"
#include "core/input.hpp"
#include "ui/admin_menu.hpp"
#include "ui/expert_menu.hpp"
#include "ui/farmer_menu.hpp"

// Checks the password, forces a first-login change if required, opens the role's menu.
void login() {
    string name = ask("Username: "), pass = ask("Password: ");
    Lines users = load("users.txt");
    int at = findUser(users, name);
    if (at < 0) {
        cout << "No such account. Please register first.\n";
        return;
    }
    Lines f = split(users[at], '|');
    if (f.size() < 6) {
        cout << "Corrupted account record.\n";
        return;
    }
    if (hashPassword(pass, f[1]) != f[2]) {
        cout << "Wrong password.\n";
        return;
    }
    if (f[4] != "1") {
        cout << "Account disabled.\n";
        return;
    }
    if (f[5] == "1") {
        string fresh = ask("First login. New password: ");
        while (fresh == pass)
            fresh = ask("Choose a different password: ");
        f[2] = hashPassword(fresh, f[1]);
        f[5] = "0";
        users[at] = join(f, '|');
        save("users.txt", users);
    }
    if (f[3] == "admin")
        admin(name);
    else if (f[3] == "expert")
        expert(name);
    else
        farmer(name);
}

// Entry point: first-time setup, then the welcome menu.
int main() {
    if (!load("crops.txt").size()) {
        cout << "Run the program from the AgriAdvisor folder.\n";
        return 1;
    }
    // First run: passwords are typed in, never written in the source code
    if (!load("users.txt").size()) {
        cout << "First-time setup: create 1 administrator.\n";
        while (!createUser("admin", false)) {
        }
        for (int i = 1; i <= 3; i++) {
            cout << "\nCreate expert " << i << " of 3\n";
            while (!createUser("expert", true)) {
            }
        }
    }
    while (true) {
        cout << "\n========================================================\n"
             << "  AgriAdvisor — Agricultural Advisory System (APAAS)\n"
             << "========================================================\n"
             << "  1 Register   2 Login   0 Exit\n";
        int c = number("Choice: ", 0, 2);
        if (c == 0)
            return 0;
        if (c == 2) {
            login();
            continue;
        }
        // Registration: respect the farmer limit set by the administrator
        Lines users = load("users.txt"), s = load("settings.txt");
        int limit = s.size() ? std::atoi(s[0].c_str()) : 0, farmers = 0;
        for (int i = 0; i < users.size(); i++) {
            Lines uf = split(users[i], '|');
            if (uf.size() > 3 && uf[3] == "farmer")
                farmers++;
        }
        if (limit && farmers >= limit)
            cout << "Registration limit reached.\n";
        else
            createUser("farmer", false);
    }
}
