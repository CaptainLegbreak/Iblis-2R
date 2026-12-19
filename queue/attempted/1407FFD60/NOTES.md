
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:24:08

# 0x1407FFD60
Queue pop under a critical section (+0x18): find the first node (singly linked via +0x20, head +8, tail +0) with no nMask bits in
its flags (+0x10), unlink it (fix tail), clear tail when the list is empty, leave; then next = 0, count (+0x10) -1, and hand the node to
the caller's ref (releasing what the ref held: xadd -1 == 1 -> vslot 1).
best: the loop shape and logic match. 15 bytes long: prologue (original saves rbx/rbp in home slots and pushes rsi/rdi/r14, keeping
this in rsi, node in rdi, result in r14, and rbx unused) and the tail/head checks read the field into rax before comparing/storing.
