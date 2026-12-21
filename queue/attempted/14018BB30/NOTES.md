
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:49:26Z

Loading screen per-frame refresh: in states 5..8 (g_141D68240) and not suppressed (g_141EDB053), sets the bar's
fraction to g_141ED9F30 / 255.0f via 0x140674F70 and calls slots 9 and 10 (true) on the bar (+0x170) and, if
present, the label (+0x178); then g_141EFC158 = (g_141EDE58A == 0); then, if visible (+0x50), calls slot 2 on each
visible child of the array at +0x58/+0x60.

best.cpp is the right size; one scheduling difference: the original reads the visible byte (cmp [rdi+0x50]) before
storing g_141EFC158, ours after. Tried: reading the byte into a local first (adds bytes), `!x` form, unsigned
global, the child loop in an inline helper.
