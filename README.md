# AgriAdvisor (APAAS)

**Agricultural Problem Analysis and Advisory System** — a C++17 console application that helps farmers diagnose potential crop issues using a weighted rule engine, enables agricultural experts to review cases and manage the knowledge base, and demonstrates custom Data Structures & Algorithms (from scratch, without STL containers).

## Quick Build and Run

Run from this project folder (`AgriAdvisor/`):

### One-command launch (recommended)
- **PowerShell:** `.\run.ps1` (auto-rebuilds with `-O2` only when files change) · Tests: `.\run.ps1 --test`
- **CMD / double-click:** `run.bat` · Tests: `run.bat test`
- **Linux / macOS / Make:** `make run` · Tests: `make test`

### Manual compile
```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp src/core/file_store.cpp src/core/input.cpp src/core/rule_engine.cpp src/core/auth.cpp src/ui/farmer_menu.cpp src/ui/expert_menu.cpp src/ui/admin_menu.cpp src/ui/demo_menu.cpp -o advisor
./advisor.exe    # Linux/macOS: ./advisor
```

### Manual unit tests
```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude tests/tests.cpp -o tests
./tests.exe      # Linux/macOS: ./tests
```

## Roles & Features

- **Farmer**: Register/login, submit crop observations (symptoms, soil, growth, rain, humidity, growth stage, severity, duration), get ranked rule-match scores with advice snapshots, and view past cases.
- **Expert**: Review pending farmer cases in FIFO order, manage crops/problems/rules with versioned edits and snapshot-based Undo/Redo, and run the built-in DSA demos.
- **Admin**: Manage user accounts, toggle enable/disable, change roles, set a farmer registration limit, inspect the timestamped audit log, and run the built-in DSA demos.

## Project Structure

```
include/
  dsa/    # Custom StaticList, ArrayList, LinkedList, Stack, Queue, HashTable,
          # BinaryTree, BST, AVL, Graph, 6 sorting + 2 searching algorithms
  core/   # models, file_store, input validation, auth, rule_engine
  ui/     # farmer_menu, expert_menu, admin_menu, demo_menu
src/      # Corresponding implementations + main.cpp
data/     # Flat-file storage (crops.txt, problems.txt, rules.txt, users.txt, cases.txt, audit.txt)
tests/    # Unit tests covering lists, stack/queue, hash table, sorts, searches, trees, graph
```

## DSA Mapping

| Structure / Algorithm | Where Used |
| --- | --- |
| `ArrayList` / `StaticList` | Core dynamic records and fixed-capacity container |
| `LinkedList` | Farmer's chosen symptoms & `HashTable` chaining buckets |
| `Stack` (circular, cap 20) | Expert knowledge-base Undo / Redo snapshots |
| `Queue` (linked FIFO) | Expert pending-case review queue & BFS / level-order tree ops |
| `HashTable` (chaining, 101 buckets) | Username lookup in `findUser()` |
| `Merge Sort` + `Binary Search` | Sorting `problems.txt` by code and looking up rule targets |
| `Linear Search` | Matching observed facts & deduplicating crop symptoms |
| `Heap Sort` | Ranking candidate diagnosis results (highest match % first) |
| `Bubble / Selection / Insertion / Quick` | Live benchmark comparison in DSA Demo -> Sorting |
| `BinaryTree` / `BST` / `AVL` | Traversals, search, delete & height comparison in DSA Demo -> Trees |
| `Graph` (BFS, DFS, Components, Dijkstra) | Crop -> condition -> problem network in DSA Demo -> Graph |

## Presentation Notes

See [PRESENTATION.md](PRESENTATION.md) for a step-by-step live demo script, time-complexity cheat sheet, and likely Q&A answers.

> **Security note:** Password hashing uses salted repeated FNV-1a for learning purposes only (not suitable for production — real systems should use Argon2/bcrypt).
