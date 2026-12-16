
## 2r-l5q3 (claude), 2026-12-16 15:01:44

# 0x140929180 notes (lane 2r-l5q3)

Erases every {callback, context} entry equal to {sub_140929220, nullptr} from the
callback vector at owner+0x08 (find_if, remove_if compaction, then erase with memcpy).

Best: candidate.cpp (RemoveIf/FindIf helpers + inline RemoveCallback). Only 8 bytes differ:
the original loads &sub_140929220 into rcx (lea rcx at +0xe); ours picks r8. Control flow,
block order and the rest are equal. Tried: predicate built before/after the list load,
predicate by value and by reference, plain inline loop, erase in an inline helper.
