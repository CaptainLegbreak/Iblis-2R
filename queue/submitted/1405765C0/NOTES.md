# 0x1405765C0

Removes element i of a vector of 0x70-byte elements (an entry array with 4 entries in place, plus a value) by move-constructing a temporary from the last, move-assigning it into slot i (0x14057D3F0), destroying the last and shrinking. Matched on the first compile.
