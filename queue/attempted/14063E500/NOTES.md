
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:17:27

# 0x14063E500 (lane 2r-l5k9)

Best (candidate.cpp) is same length, 10 bytes off: only the nonvolatile register assignment differs. The original
keeps the zero / pTarget in rbx and pHandler in rdi; ours swaps them (rdi zero, rbx handler).
What got it there:
- The local query needs a user constructor and a 16-byte pair member (`tPair()`): `= {}` zeroes the first 16 bytes
  with SSE and the last qword with rax; the ctor gives qword-from-rbx then movups for +8..+0x17 as the original.
- The second handler call goes through a local copy of the function pointer (`mov rax,[rdi]; call rax`).
Tried without moving the rbx/rdi swap: declaring pTarget after the query, else-branch zero, ternary with an inline
GetTarget, the whole query as an inline Handler::GetTarget (flat and early-return), value-initialised query.
Splitting into inline GetTypeId()+GetTarget() did put the handler in rdi, but then reads the type before the second
call and uses r15/rsi (141 B). Looks like an std::function-style manager (op 8 = type, op 4 = target).
