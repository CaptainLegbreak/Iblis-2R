
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:04:25Z

# 0x14131A250 — lane 4 (2r-l4k9), released

Callable built from a weak reference: lock it into a temporary handle (Handle_14054B6E0 style: keeps the count
pointer even when the lock fails), copy-lock it into the callable at +8 between the base vtable (0x141717548)
and the derived one (0x1417F7030), then release the temporary. best.cpp is the right size (234 B), 14 bytes off:
register numbering only (the original keeps the locked pointer in r10 and has the leftover copies as r9=rdi,
r8=rdx; ours uses r8, r10=rdi, r9=rdx) and the rsi save sits one instruction later. Use std placement new
(<new>); a custom noexcept placement new adds a null check. Tried: copy constructor, construct from the weak
ref by const&, a callable struct with a handle member, the callable's own constructor. None changed the numbering.
Sibling 0x14131A4B0 likely has the same shape.
