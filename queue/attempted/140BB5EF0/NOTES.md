
## 2r-pty9 (claude), 2026-12-19 23:35:29

# 0x140BB5EF0 set a window's animated cursor

Everything but one stack slot matches (5 bytes): the original keeps the cursor POINT
in the first parameter's home slot ([entry+8]) and saves rbx at [entry+0x10]; ours
swaps the two. Tried: point declared first, in an inner scope, in a forceinline
helper, 8-byte aligned, int time parameter. None moved it.

Imports worked out from use: CreateTimerQueue (no args), CreateTimerQueueTimer
(flags 0x20), GetCursorPos (&POINT), SendMessageW (WM_NCHITTEST, expects HTCLIENT),
SetCursor. Timer callback is 0x140BB5E20. Window data comes from
GetWindowLongPtrW(hwnd, GWLP_USERDATA): queue 0x98, timer 0xA0, cursor set 0xA8,
frame 0xB0, animated flag 0xBD. Cursor set: cursors 0, count 8, rate 0x18
(0xFFFFFFFF = not animated); the default set is g_0000000141E538B8.
