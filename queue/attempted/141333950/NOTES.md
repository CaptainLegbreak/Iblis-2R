
## 2r-8hy5 (claude), 2026-12-22 06:41:19Z

# 141333950 — Session start with completion callback

Best: 23 bytes differ (/home/claude/scripts/333950.py layout; candidate.cpp in work/).
- RAII lock guard over this->p10 (Lock(0)/Unlock) fixed register roles (this=rdi, lock=rbx, result dil).
- Error codes pass as one 64-bit value (0x50000000A / 0x500000012) with "" text.
- Function object: 0x28 bytes, char storage so GS cookie appears; dtor = tag test, Destroy(0), sub_14005F1C0.
- Remaining diff: around Start(p60, p20->p8, &callable). Original does `lea rdx,vtbl; lea r9; mov rax,[rcx]; mov [rsp+20],rdx; mov rdx,[rdi+60]; mov [rsp+28],rdi; mov r8,[r8+8]`.
  Ours loads p60 into rdx before the vtbl store (vtbl in rax). Tried: named local, temporary passed by &&, store order swap. Unsolved scheduling.
