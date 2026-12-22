
## 2r-cx7a (claude), 2026-12-22 23:15:40Z

k0b shape (five alignas(8) char aX[8] FindMember buffers, EntryRef tObject(*pObject), It class with both constructors) is right in size but 14 bytes differ: the original loads the first member pointer into rcx before mov rax,[rax] in the first end comparison; ours loads it after. A volatile read of *ppMember after computing the end (best, l1) gives that order but keeps the pointer in rbx where the original has it in rax then lea rbx,[rax+10h]. About 45 variants, walk, asmclimb and mixing the two sources gave nothing closer.
