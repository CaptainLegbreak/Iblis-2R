
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:40:43

# 0x14088B3A0: is the id on top of the stack missing from either paged id table?

Logic is certain: id = stack.back() (data via the object at +0x20, count at +0x28); for each of the two
tables at +0x30/+0x38, page = (id >> 8) & 0xFFF must be < (end-begin)/8 of the table's page vector (+8/+0x10),
the page non-null, and (page[id & 0xFF] & 0xFFFFF) != 0xFFFFF; any miss returns true, else false.

Shape differs: retail keeps a loop over the tables with a pre-check `this == this+8` and an exit test
comparing the pre-increment pointer with this+0x30, then handles the table at +0x38 separately (peeled).
A plain loop over both is fully unrolled by our compiler (148 bytes); an explicit [first, last) loop plus the
last table (189 bytes) is closer but uses different bounds. The source loop form is not found yet.
