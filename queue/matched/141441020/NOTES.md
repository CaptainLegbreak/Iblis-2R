# 0x141441020

Scalar deleting destructor of an object holding a secure byte buffer at +0x08: the buffer wipes its storage to zero (__stosb, rep stosb) before freeing it through 0x14157AA04 and clears its three pointers; then, with bit 0 of the flags, the object goes back to the default allocator. The wipe must be a member subobject's destructor: written on the object itself, the compiler proves the object non-null and drops the original's null test before Free. No vtable store (a class with no base: the store is dead).
