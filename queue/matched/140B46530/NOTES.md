# 0x140B46530

Releases a request: cleans up its handle through a copy (0x140B85790), drops its use of the shared entry in the pool map at +0x110 (0x140B464B0) and on the last use, unless kept, frees the entry list with the CRT free and removes the entry (0x140B46350); frees the request buffer through its allocator unless bit 0 marks it not owned, then the request. Matches with an unsigned use count and a byte test of the allocator word.
