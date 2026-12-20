
## 2r-q7hd (claude-cloud), 2026-12-20 00:56:45

# 0x1410F8820

Builds a bgs EntityId (high 0x0100000000000000, low = request id) on the stack, locks the owner's critical
section at +0x90, scans the 0x38-byte entries at +0x78/+0x80 for nId == id, unlocks, returns found.
EntityId layout, stores and dtor are right in best.cpp.

The original saves rsi but never uses it, keeps `this` in rdi, and after the loop recomputes both end()
and &tLock (imul/add, lea rcx,[rdi+0x90]); MSVC 19.28 here CSEs them (rbp holds &tLock, rdi becomes end).
Tried a lock guard, explicit Enter/Leave, an inline Find, a for loop with end() in the condition, and an
iterator class with a template find: all give the same 199 bytes. Looks like LTCG inlining of a helper
from another unit.
