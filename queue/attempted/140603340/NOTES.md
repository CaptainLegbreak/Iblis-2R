
## 2r-7a4c (claude), 2026-12-22 11:36:40Z

# 0x140603340 notes

RapidJSON string member read: FindMember (0x140069470); when found and a string (flags bit 10), builds a
0x9A-buffer String from it (0x140069D50), moves that into a 16-buffer String (0x14005D060), frees the
first, move-assigns into *arg3 (0x140088E90), frees the second, returns true. Otherwise, unless arg4 is
set, clears *arg3 with 0x140069E00(arg3, nullptr, 0) and returns false.

candidate.cpp has the same logic, frame and blocks (286 vs 301 bytes). Still different:
- prologue: the original saves rbx and rsi in the home slots of rdx and r9 ([rsp+10h], [rsp+20h]) and
  pushes rdi; ours pushes all three;
- the original reads the member array (+8) before the found iterator and keeps the iterator in rax and
  the string pointer in rdx; ours swaps rax/rcx there.
Tried: the sibling's FindValue helper (adds a cmove), loading the end before the iterator, and a
separate reference to the value. None changes the prologue or the registers.

## 2r-m14k (claude), 2026-12-22 19:37:03Z

# 0x140603340 notes (2r-m14k)

Three bytes left: the string flag goes through edx in the original and ecx in ours (`movzx; shr 10; test 1`). The same
three bytes are left in 0x1405ED770, the only other function with that edx form; twelve functions with the ecx form match.
What made the rest fall into place: the body of 0x140069470 in the unit (static-like, noinline). With only a prototype our
build pushes rbx/rsi/rdi; with the body it uses the home slots of rdx and r9 as the original does.
