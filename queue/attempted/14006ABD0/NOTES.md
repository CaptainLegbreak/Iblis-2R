
## 2r-cz7q (claude), 2026-12-20 10:49:11

# 0x14006ABD0 (Resize of a vector of 0x30-byte protobuf messages) — chat 2r-cz7q

FAMILY NOTE (0x14006A1A0, 0x14006A5D0, 0x14006ABD0, 0x14006B040, 0x140183450, 0x1410EE5F0, 0x1410EE890):
vectors of protobuf messages whose element copy is "vtable, zero fields, MergeFrom(from), copy the cached-size int".
best.cpp here (the 0x14006A5D0 source with this element: vtable 0x14174A140, four zero words, MergeFrom 0x14071EB40,
int at +0x28, destroy 0x14006B7E0) is byte-equal up to the copy loop (+0x116), the shrink path's /48 included.
The one blocker: the original's copy loop biases the destination pointer by +0x14 and stores the first zero field
before the vtable (`mov [rbx-0xc],0; mov [rcx],vtbl`); ours biases +0x10 and stores the vtable first. Reordering the
stores in the constructor body changes nothing. Likely cause: the original element is a real polymorphic class
(compiler-made vptr stored after a base's fields are zeroed), not a struct with a stored pVtbl. Trying that needs the
class's vtable slots declared with markers; note the image's vtable at 0x14174A140 holds run-time addresses
(slot 0 = 0x7ff76cbde1f0), so the slot markers have to be mapped back to image addresses first.
