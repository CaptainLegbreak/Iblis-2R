
## 2r-7a4c (claude), 2026-12-22 18:33:40Z

# 0x1414FFBA0 notes

Returns a response's "Etag" header: builds the key string (0x14005CDA0), finds it in the header map at +0x58
(0x1414F8C80, member-style: map, hidden iterator, key), frees the key, then returns a copy of the node's value
string (+0x30) or a copy of an empty string. best.cpp (`return it.pNode ? it.pNode->tValue : String();`) matches
every instruction; only 19 bytes of stack offsets differ.

The original packs the frame as {iterator, empty-string temp} at +0x20 and {key, value temp} at +0x48, cookie at
+0x70; cl gives the iterator its own 8-byte slot, the strings +0x28 and +0x50, cookie +0x78. Tried: scoped named
key, find in an inline helper returning the iterator or the node, member find, if/else returns (elides the copies),
reversed ?:, larger iterator types, a separate converting result type. None moves the empty temp onto the iterator's
slot. Callee 0x1414F8C80 is still open.
