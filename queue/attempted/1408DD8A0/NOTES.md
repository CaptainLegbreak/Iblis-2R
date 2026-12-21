
## 2r-8hy5 (claude), 2026-12-21 02:12:58Z

# 1408DD8A0
Display mode switch: stores the mode at +0x8C, builds a swap-chain description on the stack (window from
g_141F26598, client size, fields from +0x18/+0x88/+0x90, 0x1C), calls device vtable slot 0x328 with
(&rect, this->p60, &desc), then stores the refresh rate of the window's monitor (+0x94) via 140BB5690.
Import slots (inferred, not verified): 0x1415DCD20 = GetClientRect (GetWindowRect is already bound to
another slot), 0x1415DCDD8 = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL).
Frame layout equal once the rect/resize part is an inline helper (the rect and the display-mode temp then
share [rsp+0x58]). Remaining: instruction scheduling only (original moves this to rbx before the first
member reads and computes width/height in ecx/eax before loading the device). Same size, 225 bytes.
