Protobuf-message vector Resize (element 0x40 B: vtable 0x141660370, string field +0x20 defaulting to
g_141CFBD30, int +0x30, cached size +0x38; 0x1406A3620 = no-arg init call in both constructors; 0x1406C2CD0 = merge;
0x1406C2310 destroys ONE message).
What matches now (best source here):
- The default-construct loop: the original zeroes +0x10..+0x38, then runs the constructor. That is value-initialisation
  of a class with no user-provided default constructor: `struct Element : Message {}; new (p) Element();`.
- Per-element destroy loops are inline (DestroyRange calling 0x1406C2310 for each).
Remaining:
- Shrink branch: the original loads pData once into rax and keeps nSize in rcx (this moved to r14 first); ours adds
  [rcx] twice. Tried pBegin local in both orders, index forms: no change.
- Copy loop: original biases the destination by +0x14, ours +0x10 (family blocker, see 0x140C18FB0/0x140092E10).
