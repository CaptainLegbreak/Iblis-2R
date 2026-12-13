
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:25:14

# 0x141274090 (lane 2r-djd1)
Protobuf-style message dtor: if this is not the default instance (g_141E10298), delete the sub-messages at 0x18, 0x20,
0x30 (virtual scalar-deleting dtor, flag 1), then the metadata at +8 (0x140A7CCF0), then the base vtable 0x14176C5F0.
Everything matches except order: the original compares this with the default instance BEFORE the vptr store
(cmp rcx,[g]; lea; mov [rcx],rax; mov rbx,rcx; je). Explicit vptr store then compare puts the load after the store
(aliasing); loading into a local or a bool first gives setne / a register compare (113-115 vs 110); a volatile vptr
store did not help. Probably needs a real compiler-generated vptr store. Generator: /root/scripts/pdtor.py in lane 3.
Twin: 0x14125C050.
