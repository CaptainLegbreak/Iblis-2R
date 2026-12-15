# 0x140C33C20

Move constructor of a 0x100-byte record: two plain pointers around an owned pointer at +0x08 (a small member whose move ctor copies then nulls the source, so the destination store comes before the source clear; a take/exchange helper reverses them), the payload at +0x18 through its copy ctor 0x14005D060 (the tree's Payload_140C2D9A0 name), four bools, two 0x58-byte blocks through 0x1404D4C60, and a bool at +0xF8. The blocks must hold pointers (8-byte alignment) or every later offset slips by 4.
