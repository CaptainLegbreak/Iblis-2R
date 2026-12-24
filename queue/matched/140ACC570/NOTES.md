# 0x140ACC570

Releases a request: cleans up its handle through a copy (0x140B0B820), drops its use of the shared entry in the pool map at +0x110 (0x140ACC4F0) and on the last use, unless kept, frees the entry list with the CRT free and removes the entry (0x140ACC390); frees the request buffer through its allocator unless bit 0 marks it not owned, then the request. Matches with an unsigned use count and a byte test of the allocator word.
