
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:10:42

# 0x1409C7B30 notes (lane 2r-l4k9)

Array push of a 16-byte entry {pObject, sub_0000000140EE5BE0} (callback pointer, read from the image).
Array is {pData, nCount (u32 @8), nCapacity (u32 @0xC)}; grow via sub_0000000140816520(pArray, nNewCapacity).
Growth rule: n = nCount + 1; cap = (n == 0) ? n + 8 : n + 8 + n/2 with an overflow check only in the n != 0 branch.
Then nCount = n and placement-new the entry at pData[nCount] (null check after the add).

best.cpp (ap10) has the right shape and length; 9 bytes differ only because the register allocator
puts the array in rdi and the new count in ebx, where the original uses rbx and edi.
Tried: Grow/Reserve member helpers, single-condition forms, reference alias, entry built first,
pData loaded to a local, condition reversed. All give the same swap or a different shape.

## 2r-cx7a (claude), 2026-12-22 03:00:17Z

Same code and length; only the callee-saved registers differ. The original ranks the grown-array's new size (index + 1) below the other values: this in rbx, size in edi, index in esi (ours rsi, ebx, edi). Tried 48 statement orders, a member function, separate Grow/SetSize/AddSlot helpers and flat code; none moves it. The growth form itself is right (the one of 0x1407ECDB0).
