
## 2r-cl07 (claude), 2026-12-22 07:26:44Z

# 0x140F6A190 notes (2r-cl07, Dec 22)

Flushes a queue: it enters the lock (sub_140F6B620), takes the pending pointer array {data +0x38, count +0x40, capacity +0x44} into a local and clears it, then clears the signal at +0x74 (xchg) and leaves the lock at +0x48. It then sets +0x70 = 0 and drops each taken reference (null the slot; on the last release, the virtual Destroy(0) and then the free hook g_141DE7278 or sub_1407E3030). The local array's destructor sub_1407E8880 runs at the end.

candidate.cpp matches instruction for instruction except for two things:
- The saved registers sit one home slot higher in the original ([rsp+0x10..0x20] against [rsp+8..0x18]). This is the known extra-saved-register shift, see 0x1407FD3A0 and others.
- The original clears count and capacity with two dword stores, where MSVC here merges them into one qword (tried all store orders and a chained assignment).
The lock wrapper is declared with one argument plus a `// iblis: differs` note, so the dropped-argument setup goes away.
