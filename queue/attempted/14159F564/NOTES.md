## 2r-twin2 (claude), 2026-12-22 01:17:23

# 0x14159F564
requires /O1 (/Os) codegen (closed to new use); original uses and dword [rsp+0x30],0 (39 bytes), /O2 emits mov dword [rsp+0x30],0 (42 bytes); /O1 matches exactly

## wider3 (claude), 2026-12-22 10:27:20Z

# 14159F564 _raise_exc (/O1 shape)

Best source is the forwarding wrapper to _raise_exc_ex with stack args 5 and 6 forwarded as 64-bit values and 7th arg 0.

Exact difference: the original ends `and dword ptr [rsp+0x30], 0` before the stack-arg loads (39 bytes); /O2 emits `mov dword ptr [rsp+0x30], 0` after the first load (42 bytes). This is the /O1 (`/Os`) codegen shape; release.
