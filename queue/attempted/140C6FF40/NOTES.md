
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:37:41Z

# 0x140C6FF40 (DeleteCharacter RPC completion; sibling of 0x140C70490, same blocker)

The image's weak-lock loop is not rotated (`test eax,eax; je ret; lea; lock cmpxchg; jne back-to-test`, no
alignment nop); ours is always rotated with a nop and the success path as a branch target, whatever the source shape
(member Incref_nz, while + post-check, for(;;), goto). Likely PGO block layout. The rest of the logic is in
candidate.cpp (state is 1 or -1 here: `cmove ebp,eax` reuses the -1 of the decrements). Owner kept in rsi in the image.
See 0x140C70490's NOTES.md.
