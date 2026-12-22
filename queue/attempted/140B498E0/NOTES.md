
## 2r-7a4c (claude), 2026-12-22 11:02:45Z

# 0x140B498E0 notes

One step of a counted request: hold its lock slot (0x140B2C8B0) and a reference; when cancelled, result 2;
else by state (1: run 0x140B49A00, stop if false; 3: take the final result byte at +0x2F0 and set state 4),
store a non-zero result, or result 0 when the state is 4, or else re-post this same function through the owner's
scheduler (+0x10 -> +0xA00, slot 2). Finishing sets state 4 and calls the done callback (+0x20 with +0x28,
+0x10, +0x18). candidate.cpp (state as std::atomic<unsigned char> so the "state == 4" re-read stays) is
228 vs 226 bytes. Still different: the original places the finish block right after the cancelled path and
the other paths jump back to it (ours places one finish after the switch), and it compares the state in
memory (`cmp byte ptr [rbx+0x48],4`) where the atomic load gives movzx + cmp. volatile gives the same.
