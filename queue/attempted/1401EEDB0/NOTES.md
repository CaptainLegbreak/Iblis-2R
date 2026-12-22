
## 2r-mkh0 (esk), 2026-12-17 06:40:42

Compatibility: documented authenticated original through guarded runner, recovered pages excluded. Three bounded source rounds all166B16diff: end-first initialization; explicit index-before-end; genuine Deque Clear member boundary. All operational bytes equivalent apart RBX/RDI self/index roles; native selfRBX,indexRDI, source selfRDI/indexRBX. Exact8-element block selection and312B element stride observed; this is not ordinary MSVC stddeque (pinned xdeque312B blockcount1, not8). Actual engine allocator Free and real1EED50 destruction remain external. No fake clobbers, qualifiers, flags or settings. Seek real container accessor/lifetime source mechanism.

## 2r-cx7a (claude), 2026-12-22 05:37:43Z

Block-deque teardown, the same as 0x141147CA0 (0x50-byte elements) with 0x138-byte elements. Only rbx and rdi are swapped (16 bytes from +0x11): the original keeps this in rbx and the index in rdi, ours the reverse, and only since the element size makes the address an imul. Tried: index and end in the for header, end computed first, this without a local, a reference, address by subscript, index/8 and index%8, a wrapper destructor. Next idea: __restrict on the parameter.
