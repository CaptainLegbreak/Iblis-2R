
## 2r-7a4c (claude), 2026-12-22 03:31:47Z

# 14024D1A0: MoveFrom on a Blizzard array of 0x44-byte POD records. If the other array owns its
# storage, ours takes the storage over and leaves the other one empty, keeping its ownership bit.
# Otherwise ours copies the records, allocating (align 16) unless its own unowned storage is big
# enough.

candidate.cpp: the same size, with 21 bytes different, all register allocation. Ours keeps `this`
in rdi and the end pointer in rsi; the original keeps `this` in rsi and the end pointer in rdi, and
copies through rax instead of rcx.

The capacity has to be a plain u64 with explicit masks: `and [this+10h], mask` first, then a single
masked qword store. The bitfield form gives xor/and sequences.

Tried with no change: an early return or an else branch, an inline Assign(begin, end) helper, a
while loop, the order of the begin/end declarations, `pBegin + n` against `pData + n`, renaming the
parameter, and a free-function form.
