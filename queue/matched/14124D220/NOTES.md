# 0x14124D220 (lane 8, 2r-l8q4)

Alloc-and-construct null-return family, the member with nothing stored at 0x18. The byte-member forms gave immediate
stores (107 B) because no store follows the merged dword at 0x20. EQUAL with the two qwords at 0x08 and 0x10 written
as pairs of `unsigned int` and the dword at 0x20 as four `unsigned char`s: MSVC then zeroes ecx after the vtable
store, stores rcx/ecx, and the null path is `xor ecx,ecx; mov eax,ecx`. Worth trying on the other gapped members
(0x140754700, 0x1411CD000, 0x1411D29C0, 0x1411DAC10 per 2r-djd1's notes).
