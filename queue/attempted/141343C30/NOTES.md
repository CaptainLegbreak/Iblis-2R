
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:08:46

# 0x0000000141343C30

Returns a copy of pOwner->pInfo's name (pName at 0x1A0, length at 0x1A8) through sub_000000014005CDA0; first reads the
calling thread when bit 4 of pInfo->nFlags (0xA8) is set and g_0000000141EBD620 is non-null. The flag test needs the
form verified in 0x000000014139F420: `(bool)((pInfo->nFlags >> 4) & 1)` (a plain `& 0x10`, a bitfield or a volatile
field all fold into a `test byte ptr` or `test al, 0x10`).

Left: only register choice. The original keeps pOwner in rbx and the result pointer in rdi; every form here gets them
swapped (10 bytes at +0x10). Tried: free function returning the pointer, a member returning by value (NRVO and an
inline constructor), a reloaded info pointer, the check in an inline helper taking the info or the owner, an inline
getter, and C++17. Next ideas: a different caller-visible shape (LTCG may have specialised it), or a String class
from the verified tree with a real constructor marker.
