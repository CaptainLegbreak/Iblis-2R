
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 18:42:53

# 0x1401EF030

Deleting destructor (vtable 0x1417210C0, base dtor 0x14066E3D0, 0x1D0 bytes, the flag-4 sized delete as in 0x14014D530).

The globals 0x141E14C38/0x141E14C3C form a std::optional<int>. `opt = n` written as `if (bHas) nValue = n; else { nValue = n; bHas = true; }` gives the original's `cmp [has],0; mov [value],eax; jne; mov [has],1`. A plain bool with `if (!g) g = true;` gives cmov, and a volatile bool reorders the load.

The only residue is the rbx save: the original uses [rsp+0x10] (rdx's home) and ours uses [rsp+8]. This is the same rcx-home-reserved save-slot effect as the protobuf Clear family of 0x1411775B0, probably /GL. Extra unused parameters (3 or 4) don't move it.
