
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:16:29

# 0x140898910

Inlined copy of 0x140554A70 (notify listeners) on the notifier returned by 0x140705D00.
Equal except register choice: retail keeps pSource in rsi and the listener end in rbp; ours swaps them (rbp/rsi).
Tried: helper inline, direct body, notifier in a local, begin loaded before end. All give the same swap.
