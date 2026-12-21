
## 2r-cl07 (claude), 2026-12-21 03:26:44Z

0x140B22060: `new Object()` value-init factory (class operator new through the default allocator, /EHsc for the
new-expression cleanup). candidate.cpp (v1) is 370 vs 375 and lines up except:
- The original memsets from +0x10 (0x2D8 bytes) and then stores 0 to +0/+8; value-init of the whole class memsets
  all 0x2E8. A member `Inner tInner` value-initialised from a user ctor (`Outer() : tInner() {}`) gives the +0x10
  memset but puts the +0/+8 stores before it (v3).
- The original spills rcx to its home slot at entry (`mov [rsp+8], rcx`); none of ours do, even with a parameter.
- The 0x138 block is 11 dwords (two movups, then a qword and a dword store from eax).
