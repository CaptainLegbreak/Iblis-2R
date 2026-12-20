
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:45:12

# 0x140FCBB30

Sibling of 0x140FCB4B0 (submitted): builds a 0x9C-byte event from the key (int at key+8 goes to +4, the whole 16-byte key to +0x78), the extra pointer at +0x88, zeros, and two -1 ints at +0x94, then calls handler slot 8, 7 or 6 (mode 1, 2, 3) with the identity matrix and the event. best.cpp has the right logic, layout and calls.

What's left: the original sets up a frame pointer (`lea rbp,[rsp-0x57]`) and zeros +0x08..+0x77 with fourteen `mov qword [rbp+x], rax` stores. Ours addresses from rsp and merges the zeros into six movdqa stores, 19 bytes longer. That's the frame-pointer heuristic in docs/MATCHING_LESSONS.md line 607, which nobody has reproduced yet.

Tried: NSDMI pointers, zeroing in the constructor body, pack(4), int and float members, wrapper members with their own constructors, a loop-zeroed array. All of them still merge the zeros and skip the frame pointer.
