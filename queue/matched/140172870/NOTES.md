# 0x140172870

Move constructor, a larger sibling of 0x140172A50: takes the two owned pointers (source left empty), copies the int/pointer/int fields, moves three 0x48-byte members through 0x140172BD0 at +0x28, +0x70 and +0xB8, then copies the 8-byte float pair at +0x100 (movsd) and the bool at +0x108. Written the way 0x140172A50 is, it matches first try.
