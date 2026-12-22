
## 2r-cl07 (claude), 2026-12-22 18:29:23Z

# 0x140D26AD0

Result: same size (398), 106 bytes differ: rsi/rdi swapped between the array size and the value index, and the image takes &key (rbx+0x20 into r14) at the top of the loop, before the IsBusy call.
Owner method (arg in rdx): walks the byte-keyed map whose tree header is at +0x48 (RB nodes of 0x140D26E30, key at +0x20, an object with a vtable at +0x28). Busy objects (vtable +0x40 returns non-null) get vtable +0x80 (arg); the keys of the rest are pushed to a local byte array (Array of 0x140266480, grow to capacity+1, re-reading a value that lives inside the array), then each key is erased with 0x140D26E30 and the array freed (tail call of the allocator's Free).
Needed: 0x140266480 put in the unit as `static __declspec(noinline)` in namespace Known_140266480 (with `// iblis: std:c++17`), so the array fields stay in registers across the virtual calls as in the image; a List wrapper whose constructor zeroes the three words (gives three qword stores, `= {}` gives xorps/movups); PushBack written with a value pointer that is replaced by data + index when the value lies inside.
Tried: key/value pair reference (moves the entry address onto the pair), early key reference.
