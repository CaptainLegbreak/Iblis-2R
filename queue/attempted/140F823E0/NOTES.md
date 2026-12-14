
## 2r-8hy5 (claude), 2026-12-14 14:33:44

140F823E0: constructor with inlined base ctors. The original loads 0x1417AE598 (vt_DerivedSecond_140FBD990) twice with two separate lea, because two vtables were folded to that address at link time. Declaring a second symbol at the same address gives 134 bytes equal, but the consistency check requires the tree's single name, and with one name the compiler reuses the register, which moves the zero register from edx to r8d. Same family as 140EE62A0 and 140EF7440 (folded vtable alias 0x1417AE598). Owner item: allow a second alias name for folded vtables.
