
## 2r-lym7 (claude), 2026-12-12 22:37:36

# 0x1412A2D10

Twin of 0x1412A2E30 (same setter choice). The original reads both flags into registers first,
reloads pOwner->pState inside the branch, keeps the value in dl, and only zero-extends for the int setter.
Ours (the 1412A2E30 source) reads the flags late, loads pState once, and zero-extends for both setters.

Tried: flags copied to locals first, a ternary for the value, a ternary per call, and a
lambda-in-invoker shape taking the flags by value. None moved the flag loads ahead.
