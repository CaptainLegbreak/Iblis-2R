
## 2r-8hy5 (claude), 2026-12-14 11:09:43

# 0x14092A300
Logic matches (first non-zero value at +0x10, any other non-zero value, then any value above zero).
The original keeps the first value in rbx (saved in the home slot) and copies the end and stride into
fresh registers for the second loop, as if each loop walked its own copy of a range object.
Plain loops and a by-value range helper both give a leaner register layout without rbx.
Family: register allocation.
