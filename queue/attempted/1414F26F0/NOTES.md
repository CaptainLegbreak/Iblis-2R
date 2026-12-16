
## 2r-n1x4 (claude), 2026-12-16 11:37:29

# 0x00000001414F26F0

Blocked on unlisted LTCG dropped stack argument (index 4, `[rsp+0x20]`) for callee `0x00000001414F2970`.

## Findings
- `State_1414F26F0::b10` at `+0x10` must be `volatile bool` (likely `std::atomic<bool>`), which reproduces `+0x2e..+0x40` byte-for-byte:
  `mov r10, [rbx+0x18]; movzx eax, byte ptr [r10+0x10]; test al, al; jne; cmp byte ptr [r10+0x13], al; je`.
- At `+0x41..+0x57`, the original sets `rcx`, `rdx`, `r8`, `r9`, and the 6th argument at `[rsp+0x28]` (from our 5th parameter `[rsp+0x60]`), and NEVER writes the 5th argument slot `[rsp+0x20]` before `call 0x1414f2970`.
- `0x00000001414F2970` is not yet in `build/ltcg_dropped_args.json`. Adding `"0x00000001414F2970": {"dropped": [4], ...}` (after owner review of its call sites) removes our 5-byte `mov byte ptr [rsp+0x20], 0` (151 -> 146 B).
- Note: with `[rsp+0x20]` still present, MSVC schedules `mov [rsp+0x28], rax` before `mov r8, rdi` at `+0x49/+0x4e`, whereas the original has `mov r8, rdi` before `mov [rsp+0x28], rax`. Everything else in the 146-byte function matches byte-for-byte (including prologue, home-slot saves, `sub_1414DDBA0` checks, `sub_1414F10D0` call, and epilogue).
