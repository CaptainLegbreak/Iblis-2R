
## 2r-8hy5 (claude), 2026-12-21 06:14:25Z

# 0x140BB5E20 notes (2r-8hy5)

Logic is fully worked out in candidate.cpp (animated cursor frame advance + WM_NCHITTEST/HTCLIENT then SetCursor).
Import slots from the call targets: 0x1415DCD70 GetCursorPos, 0x1415DCE58 SendMessageW, 0x1415DCD50 SetCursor.

Ours is 199 bytes vs 203. Two differences left:
- The original keeps a dead `lea rcx,[rax+rdx*8]` right before `mov rcx,[rax+rdx*8]` (4 bytes). A reference local
  and an inline wrapper struct with an Apply() member both fold it away.
- The POINT local sits at [rsp+0x30] in the original, [rsp+0x38] in ours.
Hoisting the frames pointer above the bAnimated test already matches the original's load order.
