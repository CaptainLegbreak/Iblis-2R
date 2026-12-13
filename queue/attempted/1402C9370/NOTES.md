
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:27:15

# 0x1402C9370 lane 2r-s48u

Best: 101/104, only the loop counter register differs (retail r8, ours r9). Everything else is byte-equal.
Tried: long long counter in the body (r9), the loop in an inline helper (r9), int counter (114 B), while loop (122 B).
Retail likely gets r8 from LTCG knowing sub_1402C9230's register use. Treat as register allocation.
