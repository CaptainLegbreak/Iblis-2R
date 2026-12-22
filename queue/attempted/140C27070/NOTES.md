
## 2r-8hy5 (claude), 2026-12-21 00:49:35

# 140C27070 (2r-8hy5)
make-shared factory family; see 0x140C26FA0's notes (needs two polymorphic classes with marked vtables).

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:08:23Z

# 0x140C27070 — lane 4 (2r-l4k9), released

make_shared for a 0x68-byte object, written in the matched 0x1413B7510 style (union member, explicit vtable
stores). The object is value-initialised: six 16-byte zero stores over +0x18..+0x78 (everything after the
object's vptr), then the member initialisers store again (+0x30 = 45 s in ns). best.cpp uses an intrinsic
memset of 0x60 bytes, which gives the six movups, but our compiler then drops the repeated zero stores of the
first four fields, and the null path differs (ours xor ecx/mov eax,ecx; original mov rcx,rax with the object
address computed unchecked). 199 vs 218. The zero range skipping the vptr suggests a real polymorphic class
whose implicit constructor runs after value-initialisation; that needs the vtables marked (see 0x140C26FA0's
notes for the slot list).
