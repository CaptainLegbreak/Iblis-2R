
## 2r-l41k (claude), 2026-12-31 01:16:37Z

# 0x14023E300 (2r-l41k, Dec 31): puts an item in a grid of an inventory
The source is complete (Debug pair A74910, sibling of 0x14023F460, whose helpers and copied-in 0x14023E110 it uses). One thing is left:
where the item has no record, width and height are never set, and the original reads both from [rsp+0xB0], the place of a seventh
argument (Debug: file and line; no call sets it). Ours reads them from rcx's home, so rbx, rbp and rsi can't all go to the first three
homes and rbp and rsi are pushed. With the two sizes as int every register is the original's, with bytes three rotate (rsi, rbp, r14).
Passing a seventh parameter in as the starting value gives the saves but loads it before the look-up. Tried: every order and type of the
two, a struct, an array, a result by value, one or two extra parameters.
