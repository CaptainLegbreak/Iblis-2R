
## 2r-cx7a (claude), 2026-12-22 03:05:16Z

250 of 254 bytes, every instruction in order; only registers differ. The original keeps this in rsi, the grown capacity in ebp and the index in r14d; ours r14, esi and ebp. Same symptom as 0x1409C7B30: the original ranks the values of the grow path below this. Assigning the delegate as one value (function first, then object) gives the original's order of loads and stores.
