# AgriAdvisor — Presentation Guide

## 1. Before You Present (Checklist)

1. Compile and run tests from the `AgriAdvisor/` folder (commands in `README.md`). Confirm `All tests passed.`
2. **Check `data/users.txt`:**
   - Username `Tola ` currently has a **trailing space** (`Tola |...`). Input trimming is now enabled, so you won't be able to type a trailing space at login — remove that space in `data/users.txt` (or delete `data/users.txt` and re-run first-time setup with clean demo accounts).
   - `ufgdu` and `jbfhbd` appear to be test entries; consider replacing them with clean demo names before presenting.
   - All 3 expert accounts currently have `mustChange=1` (they will be forced to change password on first login).
3. Test-run one full cycle (Farmer -> Expert -> Admin) before the presentation, or keep `data/cases.txt` ready with 1 sample pending case.

## 2. Suggested Live Demo Flow (5–7 minutes)

1. **Intro (30s):** Explain the problem — farmers need fast, explainable preliminary guidance while agricultural experts need a prioritized review queue and maintainable rules. Emphasize: *all core data structures and algorithms are custom-built in C++17 (no STL containers).*
2. **Farmer Analysis (90s):**
   - Register a farmer (e.g., `demo_farmer`) and log in.
   - Pick **Tomato** -> Symptom: `Yellow leaves` -> Soil: `Very Wet` -> Growth: `Slow` -> Rain: `Some` -> Humidity: `Low` -> Stage: `Vegetative` -> Severity: `Moderate` -> Days: `5`.
   - Point out the ranked output: **Excessive watering: 100% match** above **Nutrient deficiency: 60% match** (ranked using **Heap Sort**; rule snapshot keeps rule version and advice even if rules change later!).
   - Highlight the disclaimer: *scores show rule matching, not disease probability; <50% prompts expert consultation.*
3. **Expert Review & Undo/Redo (90s):**
   - Log in as an expert -> **1 Review queue** (FIFO `Queue`). Enter advice for the pending case -> status changes to `Reviewed`.
   - Open **2 Crops** or **4 Rules/symptoms**, add a test item, press **4 Undo**, then **5 Redo** (demonstrates dual circular `Stack` snapshots).
4. **Admin Governance (45s):**
   - Log in as admin (`kena`) -> show **1 Accounts**, **5 Farmer limit**, and **6 Audit log** (timestamped activity).
5. **DSA Demo Menu (2 min — high impact!):**
   - **1 Sorting:** enter `10000` (or `5000` on slower laptops) to show $O(n^2)$ (Bubble/Selection/Insertion) vs $O(n \log n)$ (Merge/Quick/Heap) live.
   - **2 Trees:** show height difference when problem codes are inserted in sorted order — degenerate **BST** vs balanced **AVL** vs level-order **BinaryTree**, plus Preorder/Inorder/Postorder, Search, and Delete.
   - **3 Graph:** pick **Tomato** -> show connected components, BFS, DFS, and Dijkstra weighted costs (`101 - weight`, so stronger rule evidence = cheaper edge).

## 3. Complexity Cheat Sheet (Quick Reference)

| Structure / Algorithm | Time Complexity | Space |
| --- | --- | --- |
| `ArrayList` index / push | $O(1)$ / $O(1)$ amortized | $O(n)$ |
| `LinkedList` pushFront / search / remove | $O(1)$ / $O(n)$ / $O(n)$ | $O(n)$ |
| `Stack` (circular) push / pop | $O(1)$ | $O(N)$ |
| `Queue` (linked) push / pop | $O(1)$ | $O(n)$ |
| `HashTable` find / put | $O(1)$ avg, $O(n)$ worst | $O(n + 101)$ |
| `Linear Search` / `Binary Search` | $O(n)$ / $O(\log n)$ | $O(1)$ |
| Bubble / Selection / Insertion Sort | $O(n^2)$ avg/worst | $O(1)$ |
| Merge Sort | $O(n \log n)$ always | $O(n)$ |
| Quick Sort | $O(n \log n)$ avg, $O(n^2)$ worst | $O(\log n)$ avg |
| Heap Sort | $O(n \log n)$ always | $O(1)$ |
| BST insert / search / delete | $O(\log n)$ avg, $O(n)$ worst | $O(h)$ |
| AVL insert / search / delete | $O(\log n)$ always | $O(\log n)$ |
| Graph BFS / DFS / Dijkstra (array min) | $O(V+E)$ / $O(V+E)$ / $O(V^2)$ | $O(V+E)$ |

## 4. Likely Questions & Short Answers

- **Why custom DSAs instead of `std::vector` / `std::map`?** To demonstrate implementation mastery (dynamic resizing, circular buffer, chaining, AVL rotations, heap siftDown, Dijkstra) while powering a real application.
- **Why does the case store a snapshot of the rule version and advice?** So if an expert later edits or deletes a rule, historical cases remain accurate and auditable.
- **Why isn't the score a probability?** It is a weighted rule-match percentage: `(matched weight * 100) / total weight`. At least one `symptom=` must match.
- **Is the password hashing production-ready?** No — it uses salted repeated FNV-1a (10,000 rounds) for learning only. Production systems should use Argon2 or bcrypt.
- **What happens if a rule or data file is corrupted or empty?** Records are validated for field counts, delimiter characters (`| ; : , = ^ ~`) are blocked on input, CRLF endings are stripped on load, and empty lists are guarded before menu selection.
