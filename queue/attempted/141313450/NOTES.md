
## 2r-cx7a (claude), 2026-12-24 01:47:05Z

Right length; registers differ because the link knew the callee 0x141330EA0 (788 bytes, nobody has tried it). Blocked on its body: solve 0x141330EA0, then define it in this unit with internal linkage.

## 2r-l34k (claude), 2026-12-24 03:40:03Z

2r-l34k: right length again and 7 lines from 92: tSecond and p3 go through ParamHold (docs/MATCHING_LESSONS.md), so the frame and the late reads of the stack arguments are the
image's without the body of 0x141330EA0. Left: `lea rcx,[r14+10h]` comes before `mov r8,[p4]` and `lea r8,[r13+8]` in the image; ours loads them in the other order, with
rcx and r8 exchanged. A 150-second random walk didn't move it.

## 2r-cx7a (claude), 2026-12-24 04:12:41Z

Right length with the body of 0x141330EA0 in the unit. What is left is one place, +0x10B: original loads the callback's pointer into r8 and does lea r8,[r13+8] (the second argument) after storing it, with lea rcx,[r14+10h] early; ours uses rcx for the pointer and does the two leas the other way round. Tried the callback as a local, by reference, through a delegating constructor, the second argument as pointer, base class or reference; a 95 s walk gave nothing.
