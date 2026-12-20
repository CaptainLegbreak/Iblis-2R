
## 2r-c104 (claude), 2026-12-20 23:10:57

# 0x140335190 unit alloc from free blocks. candidate.cpp (v_a) differs by one instruction: original lea eax,[rdi-1] where ours mov eax,-1 (the -1 is derived from a register known to be 0).
