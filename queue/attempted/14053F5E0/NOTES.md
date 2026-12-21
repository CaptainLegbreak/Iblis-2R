
## 2r-cx7a (claude), 2026-12-21 22:36:18Z

Builds a component type's EnTT type_info {index, id, name} (13 functions of 220 bytes). Index and id are the same
thread-safe static, taken twice. best.cpp emits the original's instructions in the original's order; what is left is
the guard layout, in a shape tools/pgo.py does not handle:
- the guard is read into a register and compared there (`mov eax,[$TSS] ; cmp eax,[rdi]`) because two checks share it;
  pgo.py only recognises `cmp [$TSS],eax ; jg`, so neither initialiser is moved inline;
- with the TLS index folded the retail build writes `mov edi,18h ; add rdi,[rax]`, where a unit has
  `mov ecx,18h ; mov rdi,[rax+rdx*8] ; add rdi,rcx`.
Both need the owner's decision on tools/pgo.py. The braced initialiser is needed (constructor arguments are evaluated
right to left). Ignore the earlier reason that names 0x140C3C750: a batch script released it by mistake.
