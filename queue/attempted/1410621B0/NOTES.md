
## 2r-8hy5 (claude), 2026-12-22 11:02:30Z

# 1410621B0 (2r-8hy5)
Slot-4 view of the attachment set (same family as 141062080 / 141061FA0 / 141061ED0): mask bit 0x10 at +0x3C, index =
popcount(mask & 0xE), invalid index g_141D38140; count at +0x34; entry from the inline/heap list at +8 must have kind 3 and
format 7; sub_1410CC2F0(&slots, &placement, index); View {(base & ~0xF) + offset, count, size}.
best.cpp (direct returns): the outer failure `return View()` (two qword stores) and the inner failure `return View(nullptr, 0, 0)`
(3-arg ctor stores size, data, count) give the original's three exits; 280 vs 289.
Left: register permutation (original: this rsi, out rdi, count ebx, both rbx/rsi saved in the prologue, entry value in edx;
ours: this rdi, out rbx, count esi saved late, entry in eax). Masks instead of bitfields fold the two tests (271, worse).
