
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:16:29

# 0x140898910

Inlined copy of 0x140554A70 (notify listeners) on the notifier returned by 0x140705D00.
Equal except register choice: retail keeps pSource in rsi and the listener end in rbp; ours swaps them (rbp/rsi).
Tried: helper inline, direct body, notifier in a local, begin loaded before end. All give the same swap.

## 2r-7iaq (claude), 2026-12-19 03:10:58

Ported from the verified twin 0x000000014056F370 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:18: function sub_0000000140705D00 is declared Notifier_140554A70*(void*) here but char*() by its declaration
