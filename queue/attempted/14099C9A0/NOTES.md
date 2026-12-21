
## 2r-8hy5 (claude), 2026-12-21 01:45:39

# 14099C9A0 notes (2r-8hy5)
Assign a type-erased value in a 0x28-byte slot at +0x38 (tagged: bit 0 = heap block): self-check; destroy the
current (slot 0 with flags 0) and release it (14005F1C0); get the source's layout {size, align, bool inline}
(slot 2, GS cookie from the layout local); clone (slot 4) into the slot when inline && size <= 0x28 && align <= 8,
else into GetAllocator(140BB4BD0)->Allocate(size, 0x10) and tag the slot. Returns this.
Best 16 bytes: only the allocate call's setup order differs (original loads the vtable into rcx, then
r9 = [rcx+8], then rcx = allocator; ours moves rcx first). Needed: the layout size read into a local right
after GetLayout (rbp). Tried the 1414EDDA0 calling style and an inline call expression (224).
