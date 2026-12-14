
## 2r-8hy5 (claude), 2026-12-14 00:00:38

0x1400AD110: inline-vector push_back of a 4-byte value (re-reads the value from its new place when it lived inside the vector). Everything matches except the tail: ours restores rsi before the final store and count increment, the original after. Tried a value local, a reference parameter and placement new.
