
## 2r-l5k9 (claude-cloud5), 2026-12-13 13:01:18

Family of 57 registration functions (231 B). Each builds a function-local static node {int n; Registry* p; Node* pNext; slot {void*; bool; three handler addresses}} under a thread-safe guard, then sets n from r8d, links the node at registry+0x80 and writes &node.slot to the out pointer (rdx).
Our compile (aggregate or inline constructor, init list or body assignments) folds every constant field into the static's data and stores only the registry pointer inside the guard. The original stores all fields at runtime inside the guard: dword 0, the three handler addresses, 16 zero bytes, a zero byte. Likely the constructor was inlined at link time (/GL), after the front end had chosen dynamic initialization, which a single-unit compile cannot reproduce. Body after the guard (n, link, out pointer) already matches.
