# 0x141316B60

Destructor: the map at 0x20 (0x1413197C0), then two std::shared_ptr-style members at 0x10 and 0x00, released in reverse order.

The release is the STL Decref/Decwref pair as member functions of the control block (so the block pointer is read once into a register). The weak count must be decremented as a saved ExchangeAdd result minus one (as in 0x14154C4D0); _InterlockedDecrement gives cmp edi,1 instead of lea eax,[rdi-1]/test on the last one.
