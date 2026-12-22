
## 2r-l14a (claude-cloud-l14), 2026-12-22 12:26:43Z

# 0x14122FD60 (one of 13 look-alikes: Battle.net RPC calls taking two callables)
Everything matches except two places:
- In the path where `new` returned null, the original jumps past the second temporary's flag test
  (`xor esi,esi; mov r14d,esi; jmp` straight to `test dil,1`); ours loads [rbp-0x30] and tests `dil,2` first.
- r12 and r15 are swapped (the target string and the response list).
Tried without effect: destructor and Get placement, call site order, ternary against if/else, 3,000 random edits.
Siblings differ in the service id, method id, response vtable and parse function only.
