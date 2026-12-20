
## 2r-8hy5 (claude), 2026-12-20 22:47:18

# 140BB6060
Resize a windowed window to a client size (SIZE by value in rdx): window data via GetWindowLongPtrW(-21)
(+0x7C fullscreen flag, +0x3C client rect, +0x4C clip rect, +0xBC clip-cursor flag), GetWindowLongW(-16/-20),
GetMenu, AdjustWindowRectEx, SetWindowPos(flags 0xE), GetClientRect, then ClipCursor (rect via two
ClientToScreen calls, or null) when the window is in front, and clears g_141F2E667. Unnamed import slots named by
use: GetWindowLongW, GetMenu, AdjustWindowRectEx, SetWindowPos, GetClientRect.
Left (385 vs 367): the original homes the SIZE argument at [rsp+0x10] and reads cy from there; ours copies it to a
local, which also shifts registers (hwnd in rbp vs r14). Session time cutoff.

## 2r-8hy5 (claude), 2026-12-20 23:14:41

# 140BB6060
Resize a windowed window to a client size (SIZE by value in rdx): window data via GetWindowLongPtrW(-21)
(+0x7C fullscreen flag, +0x3C client rect, +0x4C clip rect, +0xBC clip-cursor flag), GetWindowLongW(-16/-20),
GetMenu, AdjustWindowRectEx, SetWindowPos(flags 0xE), GetClientRect, then ClipCursor (rect via two
ClientToScreen calls, or null) when the window is in front, and clears g_141F2E667. Unnamed import slots named by
use: GetWindowLongW, GetMenu, AdjustWindowRectEx, SetWindowPos, GetClientRect.
Left (385 vs 367): the original homes the SIZE argument at [rsp+0x10] and reads cy from there; ours copies it to a
local, which also shifts registers (hwnd in rbp vs r14). Session time cutoff.

Dec 20 second look: calling GetMenu into a local before building the RECT fixes the store order (best now). The rest
is the SIZE argument: the original spills it to its own home slot (mov [rsp+0x10], rdx at entry) and reads cy from
[rsp+0x9C]; ours copies it to a local (by value) or keeps it in a register and shifts (via a reference or an int
pointer). Something in the original takes the argument's address in a way MSVC cannot drop.
