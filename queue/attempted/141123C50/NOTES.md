
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:02:03

# 0x141123C50

Destructor: destroys the tagged slot's object at +0x40 (Destroy(0), then sub_14005F1C0), then the embedded protobuf
message at +0x08 (vtable g_1417D5A60, fields +0x20, metadata +0x10, base vtable g_14176C5F0). Same shape as 14111F010
and 1411E5FD0. Instruction for instruction equal except register allocation: retail keeps `this` in rdi (rbx saved but
unused) and restores rbx before the last vtable store; ours keeps it in rbx. Tried an inline message destructor too.
