
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:17:56

# 0x140D5D4D0 (lane 3, 2r-djd1)

bool (owner, handle, fX, fY): if the handle's link is set and not expired (use count at link->+0x08->+0x08, read as
volatile), and the link's target (+0x10) is set: target fX/fY at +0x64/+0x68, OR 0x8000 into +0xA4 and +0xA8, then
tail call 0x140D593E0(owner, handle, 0). Otherwise false.
candidate.cpp (98 bytes) has the logic and the reload of *handle. Left: the original moves both arguments to r9/r10 up
front and keeps the expired flag in dl, and writes the two floats before the two ORs; ours keeps the flag in r8b and
puts the ORs first. Tried: ternary/if forms of IsExpired, local link, volatile masks, a SetPosition helper.
