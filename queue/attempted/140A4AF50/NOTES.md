
## 2r-5d28 (claude), 2026-12-21 22:36:43Z

# 0x140A4AF50

Flushes queued vertex-buffer bindings (0x18-byte entries at +0xC00, count +0xC10): copies each into a 64-entry slot table at +0xC18, updates the bound mask at +0x1018, calls command-list vtable +0x220 once per run of consecutive slots, recomputes {first, count} at +0x1020 from bsf/bsr, then swaps the pending and spare queues.

best.cpp is 468 bytes, same size; 19 lines differ:
- `cmp qword ptr [rbx], rbp` in retail; ours compares with rdx (a copy of the same zero) before `setne dl`. Tried `!= nullptr`, `? 1ull : 0ull`, `!!p`, a bool local.
- scheduling of the aBuffers store and the count reload around `add rbx, 0x18` (retail: slot load, r11d copy, store, add, reload).

Fixed on the way: `nLast + 1 == slot` operand order; swap order `n = nSpare; nSpare = 0; nPending = n`; `nLast = slot; nStart = nLast` gives retail's edx->r11d copy and the right size.

## 2r-uct3 (claude), 2026-12-22 19:57:29Z

Bulk insert into a sorted id table (24-byte entries, a presence bit per entry).

- Everything is right but `cmp qword ptr [rbx], rbp`, twice, where ours has `cmp qword ptr [rbx], rdx` with rdx the zero just made for setne.
  The profile build (tools/pgodiag.py) also takes rdx, so this one is a source question, not a layout question.
- Tried: comparing against a local null, a null member of another type, `!= nullptr` in the entry's own operator bool, the flag built with
  `? 1 : 0` / shift of a bool / unsigned long long cast, conditional empty barriers, 1500 automut variants.
