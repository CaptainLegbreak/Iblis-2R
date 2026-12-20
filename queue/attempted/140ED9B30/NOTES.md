
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:46:31

# 0x140ED9B30 (fill with a sign-corrected high multiply, or hand over to 0x140ED9A40)

best.cpp matches everything except the order of two ANDs in the sign correction: the original computes
(~signC & signB) & a, ours (~signC & a) & signB (same instructions, operands swapped; 18 bytes). Tried: a first,
sign masks first, masks in named locals; MSVC reassociates all of them the same way. Looks like intrinsic-emulation
code (a high multiply fixed up for signed inputs), probably from a codec library.
