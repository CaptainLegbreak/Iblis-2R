
## 2r-cl07 (claude), 2026-12-22 09:19:01Z

# 0x141071EA0
Copies a 16-byte {pointer, int, int} range from item+0x68 into a local, replaces it with item+0x78 when that one is
set, non-empty and 0x141074430 accepts it (returns false when it does not), then, when item+4 is non-zero, calls
0x141074AE0(first, item, &range) and 0x14107C020(second, item), returning 0x141074AE0's result (true otherwise).
Blocked on LTCG register knowledge: the result is kept in r10 (a volatile register) across the call to the open
0x14107C020. Match 0x14107C020 first, then define it `static __declspec(noinline)` with its marker in this unit.
