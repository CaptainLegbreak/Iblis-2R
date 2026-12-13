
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
