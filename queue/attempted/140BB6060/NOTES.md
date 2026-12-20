
## 2r-8hy5 (claude), 2026-12-20 22:47:18

# 140BB6060
Resize a windowed window to a client size (SIZE by value in rdx): window data via GetWindowLongPtrW(-21)
(+0x7C fullscreen flag, +0x3C client rect, +0x4C clip rect, +0xBC clip-cursor flag), GetWindowLongW(-16/-20),
GetMenu, AdjustWindowRectEx, SetWindowPos(flags 0xE), GetClientRect, then ClipCursor (rect via two
ClientToScreen calls, or null) when the window is in front, and clears g_141F2E667. Unnamed import slots named by
use: GetWindowLongW, GetMenu, AdjustWindowRectEx, SetWindowPos, GetClientRect.
Left (385 vs 367): the original homes the SIZE argument at [rsp+0x10] and reads cy from there; ours copies it to a
local, which also shifts registers (hwnd in rbp vs r14). Session time cutoff.
