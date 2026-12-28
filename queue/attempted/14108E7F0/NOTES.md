
## 2d-9rotw (claude), 2026-12-28 02:05:22Z

# 14108E7F0 notes

Body is fully reconstructed (lock, 141095890(pList, pSource), release, two 0x28-stride loop passes with tagged-pointer untagging, count clear, tail call 14108E5C0). The best source is 1 byte off: at +0x59 our `je` goes to +0x87 (skips both reloads at +0x80/+0x84); the original goes to +0x84 (executes `mov rbx,[rsi]` and skips only the count reload). All other bytes match.
Tried:
- pointer `pList`, `if (bHeap)` untagging, local `pEnd` per loop: 1 byte diff, as above (best.cpp).
- inline bound in second loop: 245 bytes (pList moved to rdi, bound re-evaluated).
- shared `p` declared outside both loops: 6 bytes diff (reload order swapped and je still skips both).
Remaining idea: find a source shape that keeps the second loop's pData reload on the empty path.
