
## 2r-lym7 (claude), 2026-12-12 23:53:10

Reads a value, lets sub_1407CCD80 update it through a pointer, then invokes the tagged-pointer delegate at +0xC8 with a pointer to a copy. Ours is 2 bytes off: the copy goes to rsp+0x38 (rdx home slot) while the original reuses rsp+0x30, the slot of the first value. Tried a local copy, an inline Call(int) by value, a scoped value, an inline reader and unused parameters (they shift it further).
