
2r-5fe7: a 64-bit copy of the delay taken before the first time-stamp read (`const unsigned long long nLimit = nDelay;`) puts the
count in eax and leaves 11 to 13 instructions, all registers: the original leaves rbx unused throughout, the counter is in esi,
the free count in edi. Twelve scoped-lock shapes (reference, pointer, owned flag, null test), the lock and count in a sub-object,
a Wait method, a named reference to the pool or the lock: none moves the unused register to rbx.
