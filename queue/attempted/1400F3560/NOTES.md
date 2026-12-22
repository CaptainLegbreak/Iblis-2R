
## 2r-8hy5 (claude), 2026-12-22 11:23:30Z

# 1400F3560 (2r-8hy5)
= 1400F34E0's body (see queue/attempted/1400F34E0) with a prelude: D2_ASSERT(pObject->pOwner); skill = owner+0x100 ? (+0x100)->+0x18 : 0;
if object+0x10 && skill && (skill->[0]->+0x29 & 8): g_141E12221[sub_1400744E0()] (16-byte slots, `// iblis: differs`) = 0.
best.cpp 253 vs 246. Left: (1) the original moves this to rbx before loading the owner into rcx (ours loads into rax and tests
object+0x10 through rcx); (2) the version argument's null case is `xor ecx,ecx` in the original, `xor cl,cl` in ours (also with
int locals). The FOG_DisplayHalt rdx is a reviewed drop, so the assert macro is fine.
