
## 2r-pty9 (claude), 2026-12-22 03:38:06Z

# 0x1401B53F0 notes

Heap sort of an int range in the older standard library's form (make_heap with hole = (count >> 1) - 1 counting
down to 0, then pop until one element is left, reusing the count). candidate.cpp hand-writes the adjust/push loops;
the current std::make_heap/std::sort_heap give a different shape (389 bytes).
Remaining differences (356 vs 331): retail keeps the end pointer in rdi and saves rbx shrink-wrapped after the
size check; ours keeps the byte distance in rdi and saves rbx/rdi in the prologue. Loop bodies otherwise line up.
