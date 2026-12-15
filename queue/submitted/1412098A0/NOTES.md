# 0x1412098A0

Scalar deleting destructor: destroys the object held in a slot (inline, or on the heap when bit 0 of the slot is set; 0x14005F1C0's Tagged union, whose 1-bit byte field keeps a branch instead of cmov), resets the slot through 0x14005F1C0, stores the base vtable, then frees the object when bit 0 of the flags is set. Twins: 0x14121B7A0 (slot at +0x10) and 0x1412098A0 (slot at +0x08).
