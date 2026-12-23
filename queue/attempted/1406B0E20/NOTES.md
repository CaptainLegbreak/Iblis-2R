
## 2r-8osc (claude), 2026-12-23 19:54:23Z

Scrolls the list one item up: the last widget moves to the front and takes the place before the second. 518 of 515 bytes. The original
copies the neighbour's rectangle into the slot that also takes GetRect's and tMeasure's results and reads its four numbers from there as
dwords; ours forwards the copy (`movq rsi,xmm0; shr`) or, with placement new, `movd`/`psrldq`. With GetRectInlined (as in the verified
0x1406B09C0) the numbers come from memory, but the parent's rectangle gets a slot of its own and the frame grows. The slot's index is then
in r14 instead of esi.
