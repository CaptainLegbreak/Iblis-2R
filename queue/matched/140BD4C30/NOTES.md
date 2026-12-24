# 0x140BD4C30

Clear() of an array of 0x38-byte protobuf messages ({data, count}): for each element the inlined destructor stores the derived vtable 0x1416DE220, destroys the field at +0x08 through 0x140A02FE0, then stores the base vtable 0x14167F0C8; afterwards count = 0. A plain pointer loop from data to data + count gives the imul end pointer and the early exit; the vptr is declared volatile so both stores survive.
