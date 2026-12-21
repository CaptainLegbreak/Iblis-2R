
## 2r-cl07 (claude), 2026-12-21 05:39:21Z

# 0x140F468C0 notes (2r-cl07)

Another pool destructor of the family released by 2r-cl07 on Dec 21 (see queue/attempted/140EF64C0/NOTES.md for the
backoff loop finding), here with 256 items of 0x1A0 bytes (item destructor 0x140FB37C0). Layout: lock at +0x08, free count at
+0x30, an N-byte free list at +0x34, then the items (8-aligned).

The candidate has the right shape; the register choice differs. The original saves rbx and never uses it, and with
N this large it keeps N in esi (counting the item loop down from it), the counter in ebp and the free count in edi.
Tried in the 140EF64C0 sibling: a lock pointer local, a this pointer local, an explicit loop; none moved the
counter off rbx.
