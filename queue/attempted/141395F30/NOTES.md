
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:12:03

# 0x141395F30 notes (lane 4)

best.cpp is the same size with the same blocks; 23 bytes differ in registers: the original copies `this` to rdx
before the lock loop (so the loop's new count is in ecx) and saves rbx in r8's home ([rsp+0x18]); ours keeps `this`
in rcx, uses edx and saves rbx in rdx's home. Lock loop shape that matched: do { n = nUses; if (!n) return false; }
while (CAS != n). Release had to be __forceinline. Tried: an unused second parameter, a weak_ptr::lock-style helper
returning a shared struct (much worse).
