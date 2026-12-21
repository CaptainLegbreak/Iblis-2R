
## 2r-mid1 (claude), 2026-12-21 12:32:44Z

# 140F71CE0

Best source is in candidate.cpp. It compiles to 163 bytes; the original is 162 bytes.

Blockers:
- The call to 1407EEF60 omits the first argument setup in the original (LTCG dropped arg0). `build/ltcg_dropped_args.json` has no entry for 1407EEF60, so our call emits `mov rcx,rdi` (+3 bytes).
- Our per-unit compile merges the zero stores at +0x08 and +0x0C into one qword store; the original has two separate dword stores (+2 bytes). Raw field stores did not stop the merge.

Everything else matches: critical section calls, global checks, call layout, and field initialization order.
