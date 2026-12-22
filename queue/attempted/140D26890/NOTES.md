
## 2r-7a4c (claude), 2026-12-22 18:30:40Z

# 0x140D26890 notes

Builds an entry (Object_140D1F270, vtable 0x14179CC90) for a record: looks up the record's text through
sub_1404C3C50 with a string view of record+2, strips a leading "[xx]" tag up to the last ']', and inserts
{b08=1, p10=record, name view, p30=owner, rest zero} under the record's first byte into the map at owner+0x48
(sub_140D273D0), then destroys the entry's list (sub_140CF2DF0).

best.cpp gets the frame (0xA0), all calls, the strlen intrinsic loops, the bracket scan and the tail exactly. What is
left is store scheduling in the prologue: the original zeroes the list's first two words with one unaligned movdqu at
+0x78 and the third word separately; every form tried (array {} init, init list, body stores, bitfield capacity,
16-byte head struct, reordered stores) pairs words 1-2 aligned (movdqa) or uses movups, which moves the other early
stores. Ideas not tried: a base-class ctor chain (vtables 0x14179CD28 / 0x14179CEF8 per 0x140D1F270) that
initialises the fields level by level. Callee 0x1404C3C50 is still open.
