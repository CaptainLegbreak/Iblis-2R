# 0x1408F6B30

Appends an 8-byte value to the array at +0xA0 and returns the owner. The value parameter's address is taken (it is spilled to rdx's home) by an inline push_back(const T&) that computes the value's index in the array before growing (0x140906640 with capacity+1), then copies from the array when the index is below the count (unsigned compare) and from the value otherwise. Matched first try.
