
## 2r-5d28 (claude), 2026-12-21 22:36:43Z

# 0x140A4AF50

Flushes queued vertex-buffer bindings (0x18-byte entries at +0xC00, count +0xC10): copies each into a 64-entry slot table at +0xC18, updates the bound mask at +0x1018, calls command-list vtable +0x220 once per run of consecutive slots, recomputes {first, count} at +0x1020 from bsf/bsr, then swaps the pending and spare queues.

best.cpp is 468 bytes, same size; 19 lines differ:
- `cmp qword ptr [rbx], rbp` in retail; ours compares with rdx (a copy of the same zero) before `setne dl`. Tried `!= nullptr`, `? 1ull : 0ull`, `!!p`, a bool local.
- scheduling of the aBuffers store and the count reload around `add rbx, 0x18` (retail: slot load, r11d copy, store, add, reload).

Fixed on the way: `nLast + 1 == slot` operand order; swap order `n = nSpare; nSpare = 0; nPending = n`; `nLast = slot; nStart = nLast` gives retail's edx->r11d copy and the right size.
