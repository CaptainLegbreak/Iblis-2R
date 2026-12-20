
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:21:06

# 0x1407E9AB0 (pointer-array SetNum)

best.cpp is 2 bytes short; control flow and calls are exact (shrink via 0x7E6130(data, new, old), grow via
0x7EA450 with new + 8 + new/2, or 8 when new is 0). The new entries are cleared one by one with a null-checked
placement new (a tagged noexcept operator new keeps the check and stops the memset).
Left: the original loads data before the sign test and computes the start index as nSize (copied to rax) plus the
sign-extended difference, with this/old in rdi/rsi (ours rsi/rdi). Tried: data read first, counting-up loop,
ConstructItems helper over [old, new), do-while form.
