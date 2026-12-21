
## 2r-8hy5 (claude), 2026-12-21 03:14:55Z

# 1413B7510 (make-shared family, 0x58 block)
Close: with the block's vptr and counts volatile (store order) and the string's first char written as
pData[0] = 0 through the member, every store matches. Remaining 3 bytes: the original copies the new block into
rcx right after the allocation and uses rax as the scratch register; ours keeps the block in rax. Tried ternary,
if/else, a placement-new constructor and computing the object pointer first.
