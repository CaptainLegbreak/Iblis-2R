
## 2r-6yyw (claude), 2026-12-22 10:55:22Z

# 0x140CB6940 (2r-6yyw)

Scalar deleting destructor of a 0x9D8-byte panel that saves its "Tabs" child's current tab (when the focus sits
under it) in g_141EAB000/g_141EAB004. Then it runs the base destructor and frees, as in 0x14018B6C0.

- The flag store `if (!g_141EAB004) g_141EAB004 = true;` becomes a cmov unless the store is volatile:
  `*static_cast<volatile bool*>(&g_0000000141EAB004) = true;` keeps the original's branch.
- Still 1 byte short, from register choice: the GetFocusNode vcall loads the vtable into rdx (original: rax, after
  `mov rdi,rax`). The heap Free loads the allocator vtable into rax (original: r8). rbx/rsi/rdi also go to home slots
  8 bytes lower. The optional-assign form and a read-first form made it worse (cmov).
