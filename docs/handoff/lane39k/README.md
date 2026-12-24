# Lane 39b (chat 2r-l39k): missile functions, open sources

Compiled and compared on build 95032 before the project moved to 91923; the addresses in the sources here were then moved with
`build/r95032.json`. Nothing in this folder has been compiled on 91923 yet, and nothing is claimed.

| Function | Bytes on 95032 | What is left |
|---|---|---|
| 0x1403A14A0 | 1018 (same code) | 4 instructions: the +0x34 getter makes `lea rdx; cmove rdx, rsi; test` where the original has `add rax, 34h; je`. Everything else is equal. With direct returns in both target getters (as in the +0x30 one) every instruction is right, but type, data and value sit in eax, rcx, ecx and not ecx, rax, eax from the +0x30 getter to the +0x3C one |
| 0x1403AD180 | 605 (changed) | 7 bytes: rsi and rdi swapped between the room and the town flag |
| 0x1403ACD70 | 1044 (changed) | the clearing block sits before the epilogue and not after it, the constant 3 is written where the original keeps the type in edx, and three registers |
| 0x1403A25D0 | 950 (same code) | waits for the stack-argument pass (see the verifier's inbox) |

`1403FAB80.cpp` is the same source as `1403A25D0.cpp` with 95032's name.
