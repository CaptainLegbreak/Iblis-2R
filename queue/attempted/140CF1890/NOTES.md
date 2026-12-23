
## 2r-8osc (claude), 2026-12-23 08:06:34Z

Everything else is byte-equal (tree iterator, deque walk with a copy of the index, the event of six words at rsp+0x20).
- Plain source: `cmp [flag],0` with the immediate, but the store of +0x160 comes before it.
- Flag read into a one-member struct and used through a reference, then the store: right order, but the compare is `cmp [flag], r15b` (the zero register) instead of an immediate 0.
- Flag as char, int or unsigned char: movzx and test instead of a compare in memory.
- Storing null in both arms of `if (flag)`: right order and immediate, but then +0x170 is compared with and stored from r15b too, and r15 is restored later.
equiv.py refuses it (the store could overlap the flag), so the original really reads the flag first.
