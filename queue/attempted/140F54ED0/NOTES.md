
## 2r-l16f (claude), 2026-12-22 17:38:31Z

# Runs of positions with the same sampler (0x140F53EF0 and 24 more), lane 16, 2026-12-22 18:40 UTC

All of these walk a list of instance ids, look up a sampler for each new id (0x140F56250 or 0x140F67E30) and evaluate runs with the same one:
614 bytes 140F53EF0 140F54200 140F54510 140F54BC0 140F55180; 570 bytes 140F54ED0 140F55490; and 140F54820 140F5A740 140F5BC10 140F5F3D0 140F5FE90
140F60530 140F662B0 140F66620 140F669A0 140F66CF0 140F67050 140F67390 140F676E0 140F67A30 140F6C7B0 140F472C0.

Common sign, found in no verified function: the walking pointer lives in memory even with a register free
(`mov rax,[slot]; mov ebx,[count]; add rax,4; inc i; mov [slot],rax; cmp i,ebx`).

- `140F53EF0-pointer.cpp`: every instruction right; only the pointer sits in rbx and the count in eax, where the original has rax and ebx.
- `140F53EF0-index.cpp`: `++i` written in each path (while loop). All registers right, but the list is read by index (`[rax+rcx*4]`), five lines off.
- `140F54ED0-index.cpp`: the same state for the 570-byte ones; there the count must win r13 and the pointer stay in memory.
- So the count has to outrank the pointer when registers are given out. About 20,000 variants tried: walking pointers in every form, one-member structs on any
  set of locals, grouped locals, helper functions and lambdas, assumes on the count, do/while/for/goto, int and size_t counts, separate increments.
- The larger siblings call an out-of-line evaluate function with (start, end, sampler), so the source helper takes start and end, not a length.
- Needed: `__assume(pInstances != nullptr)` before the first `if`, one-member structs for ids and the sampler index.

Tools here: seqf.py lists variants whose code matches a regular expression over the listing; evo.py is a four-worker mutation search (about 40 a second);
lat.py prints the loop end; regs.py maps registers.
