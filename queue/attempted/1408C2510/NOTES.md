
## 2r-5d28 (claude), 2026-12-19 22:54:54

Type-cast (meta any try_cast) family member, 219 bytes. best.cpp is 216 bytes and differs only in register choice: the original moves the accessor's result into rcx (mov rcx, rax), reads the id from rax and later copies the 24-byte type key from rcx; ours keeps it in rax and reads the id through rcx, so the 3-byte mov is missing.

Tried on 14063A670 (same family): passing the key by value through a TypeKey struct with a memcpy copy constructor (fixed the movaps store), comparing through the key copy, reversed compare operands, node in a local, binding the key to a const reference first, and a plain field read. All stay at 216 bytes with the same register choice. See queue/attempted/14063A670 and queue/attempted/1405A4790 for the family notes.
