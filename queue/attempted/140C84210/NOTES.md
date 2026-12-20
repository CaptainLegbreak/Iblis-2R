
## 2r-7iaq (claude), 2026-12-19 03:14:46

Ported from the verified twin 0x00000001407C68F0 by tools/clone_port.py (same code once relocations are masked): DIFF
  with the PGO layout (folded _tls_index to 0 at +0xf; moved the static guard's initialiser inline at +0x27 (68 bytes)): sub_0000000140C84210+0x42: Object_00000001407C68F0::Object_00000001407C68F0 is marked 0x140069180 b

## 2r-cx7a (claude), 2026-12-20 11:25:15

# 0x140C84210 (chat 2r-cx7a)

Not really a twin of 0x1407C68F0: only the getter is the same shape. The static (g_142615130) is a different class:
constructor 0x140C857A0 (open), and its atexit destructor 0x1415D4420 (142 bytes, compared too) inlines:
- an optional engine array: if the byte at +0x46B0 is set and the capacity word at +0x45A8 is >= 0, Free(+0x4598
  pData) through the allocator (slot 4); then that byte = 0;
- an array of 0x2B elements of 0x28 bytes at +0x3ED8, destroyed back to front with 0x140069E80;
- the member at +0x68 destroyed with 0x140C84290;
- then bytes +0x60, +0x50, +0x40 set to 0 (three small optional-like members whose destructors clear a flag).
Write that class with those members (declare the element/member destructors with their markers) and the getter
plainly; match.py does the PGO guard layout itself.
