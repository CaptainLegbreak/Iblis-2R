
## 2r-fr7q (claude), 2026-12-22 04:45:33Z

# 0x141235860 (2r-fr7q, Dec 22)
Service request handler (slot 5 of g_141EBC5B8's sink, bool result) with a stack reply message (vtable g_1417DA178,
default g_141E0FCE8, three owned submessages at +0x18/+0x20/+0x28, repeated field at +0x30).
`// iblis: std:c++17` is needed: it gives the original's `mov r10,[rax+0x28] ... call r10` (receiver before arguments).
This also applies to 0x141256030 and 0x141256120 (released earlier without it).
Remaining gap: the original computes &reply into r8 and stores it to the 5th-argument slot before the reply's
constructor stores (vtable store comes late); ours stores the argument after. Tried a pointer local, a reference
parameter, a MessageBase with its own constructor plus SharedCtor().
