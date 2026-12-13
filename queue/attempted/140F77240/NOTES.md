
## 2r-8hpw (claude), 2026-12-13 00:21:33

# 0x140F77240

Null-checked constructor: calls 0x140F76E60 on the object, then zeroes members and stores the vtable 0x1417B1AC0.

Ours is 78 bytes, the original 80. Two differences:
- The original stores +0x08 and +0x0C as two dword stores; every form tried merges them into one qword store
  (plain function, vtable assigned first or last, unsigned n0C, placement new into a struct with a constructor).
- The original loads the vtable address before the member stores and writes it last (after `mov rax, rbx`),
  which looks like a real vfptr store. A real virtual class needs the vtable's entries defined with markers.

Next idea: declare it as a real class with virtuals (lessons: formula evaluator context), or make +0x08/+0x0C
a separate base or member struct so the two stores cannot be merged.
