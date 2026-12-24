# 0x1411C8880 (lane 8, 2r-l8q4)

Alloc-and-construct null-return family, the member with nothing stored at 0x18. The byte-member forms gave immediate
stores (107 B) because no store follows the merged dword at 0x20. EQUAL with the two qwords at 0x08 and 0x10 written
as pairs of `unsigned int` and the dword at 0x20 as four `unsigned char`s: MSVC then zeroes ecx after the vtable
store, stores rcx/ecx, and the null path is `xor ecx,ecx; mov eax,ecx`. Worth trying on the other gapped members
(0x1406E4A00, 0x1411488A0, 0x14114E1F0, 0x1411563D0 per 2r-djd1's notes).
