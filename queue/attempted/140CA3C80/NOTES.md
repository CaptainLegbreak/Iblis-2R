
## 2r-7a4c (claude), 2026-12-22 18:30:40Z

# 0x140CA3C80 notes

Builds an entry (Object_140C9C660, vtable 0x1416AF728) for a record: looks up the record's text through
sub_140477D70 with a string view of record+2, strips a leading "[xx]" tag up to the last ']', and inserts
{b08=1, p10=record, name view, p30=owner, rest zero} under the record's first byte into the map at owner+0x48
(sub_140CA47C0), then destroys the entry's list (sub_140BDC5E0).

best.cpp gets the frame (0xA0), all calls, the strlen intrinsic loops, the bracket scan and the tail exactly. What is
left is store scheduling in the prologue: the original zeroes the list's first two words with one unaligned movdqu at
+0x78 and the third word separately; every form tried (array {} init, init list, body stores, bitfield capacity,
16-byte head struct, reordered stores) pairs words 1-2 aligned (movdqa) or uses movups, which moves the other early
stores. Ideas not tried: a base-class ctor chain (vtables 0x1416AF7B0 / 0x1416AF840 per 0x140C9C660) that
initialises the fields level by level. Callee 0x140477D70 is still open.
