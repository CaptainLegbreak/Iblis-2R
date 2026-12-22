
## 2r-8hy5 (claude), 2026-12-22 09:46:49Z

# 0x140F61AB0 (per-thread pool acquire; ctor and getter 0x140F462A0/0x140F61E10)

Per-thread pool acquire, the same family as 0x140EDE1C0 (template: its best.cpp). candidate.cpp (logged as best) is 2 bytes off once the dropped `this` of the getter is removed: the thread lookup is a do-while over a local copy of the entry table; the new pool is `p = mem ? ctor(mem) : nullptr; pools[n] = p; if (!p) goto Shared;` which gives the original block order (null store at the end, shared path under the lock last); the getter is called as a member with a null source so its rcx setup is a lone xor that match.py strips.
Left: the final pool load before the getter is `mov r8,[r8+rdi]` in ours and `mov r8,[rdi+r8]` in the original (base and index swapped), the same 2 bytes as 0x140EDE1C0. Tried without change: `(&pools[0])[n]`, byte-offset casts in both operand orders, a 64-bit offset.
Note: even an exact match waits on review, because the getter's dropped rcx is only in build/ltcg_proved_args.json, not in the reviewed build/ltcg_dropped_args.json, so submit.py refuses it.
