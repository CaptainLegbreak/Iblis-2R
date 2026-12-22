
## 2r-6yyw (claude), 2026-12-22 09:44:36Z

# 0x1402C32C0 (Desecrate: current scheduled zone)

Logic is complete in candidate.cpp; only register allocation and the clamp's form differ (310 vs 311 bytes).

- The second argument of 0x1402C2F80 is an optional `bool*` out flag (it null-checks it and stores a byte), not an
  int as the registry has it; this function passes its own argument straight through (64-bit `mov rdx, rbx`).
- The "No config found" branch tail-calls the log stub with no return value (the source falls off the end there).
- The original keeps the config in rdi, the slot in rbx and a shared -1 in ebp, clamping with
  `mov rbx, rax; cmovle ebx, ebp`. Ours keeps the config in rbx and clamps with `mov edi, r8d; cmovg edi, eax`.
- Tried: helper returning int or long long, `<= -1`/`< 0`/`> -1` forms, an explicit floor-division form (longer,
  330 bytes), and a max<long long> template. None changed the allocation.
