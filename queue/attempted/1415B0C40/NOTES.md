
## 2r-8hpw (claude), 2026-12-12 22:45:18

# Global buffer destructor of the open `cmp qword [cap],0; jl` family (MATCHING_LESSONS "Open: the sibling family")

candidate.cpp gives the right instruction order but 63 bytes: an unreachable `mov rbx,[rsp+20h]` sits between the
tail `jmp [r8+20h]` and the shared `add rsp,28h; ret`. New findings (chat 2r-8hpw):
- The dead restore comes from the void function's two exits sharing one epilogue. A `void*` function whose early path
  returns nullptr has no dead block (60 B, but it adds `xor eax,eax`), so the shape itself is reachable.
- A real global object with an inline destructor, compiled into `??__F` by the compiler, gives the same 63 B
  (pointer read first) or the 45 B call-first form; `while`, `goto`, `switch` and `?:` forms give 63 B or 52 B.
- This may need link-time code generation (/GL), which the tools do not use; owner question.
