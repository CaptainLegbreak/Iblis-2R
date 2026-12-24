
## 2r-uct3 (claude), 2026-12-23 05:59:45Z

Closest source: every call, constant and branch is right; 97 instruction lines of 194 differ (795 against 789 bytes).

What is left:
- The original pushes rbx and rbp and restores them at each of its return sites (the tail to the children is duplicated: once after the outside test, once at the end). Ours keeps one shared return.
- The outside test in the original is a bool made in al (`xor al, al` / `mov al, 1` / `test al, al`), so the inlined helper's result is not threaded into the branch. A `_ReadWriteBarrier()` between the helper and the test keeps the bool in some variants, but then the rect's registers move (r8d and ecx swapped).
- The event in the close part zeroes rcx for its data pointer and keeps it there; ours takes rax.

Tried without effect: rect returned by value or by reference, the helper as "inside" and as "outside", named x and y, the point struct with and without constructors, switch and if chains over the action, goto and flag forms for the shared close part, contrib/automut.py with all sets from two starts.
