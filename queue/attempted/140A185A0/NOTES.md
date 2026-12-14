
## 2r-8hy5 (claude), 2026-12-14 19:01:44

# 0x140A185A0
If active (+0x38) and the device (+0) is set, calls device vtbl+0x50(0, 0); then releases (vtbl+0x10, Release) and nulls the interfaces at +0x10, +0x18, +0x20, +0x28 and +0. 5 bytes differ: the original hoists the device load (mov rcx,[rdx]) above the bActive branch; tried local-first, separate bool local and nested ifs, all schedule the load after the branch. Instruction scheduling.
