
## 2r-7a4c (claude), 2026-12-22 09:49:33Z

# 140C15F90 wrapper: call 140C16190 with four {pointer, engaged} optionals, an optional-string out value and a false flag; free the string after

best.cpp (candidate.cpp) is 1 byte long (219 vs 218): the original keeps one zero register (r10) for every zero, including the out value's `bHas = false` byte (`mov [r11-32], r10b`); ours zeroes r8 after storing the third argument and writes bHas with an immediate. Store order differs a little too.
Tried: explicit nullptr optionals, reversed declaration order, bHas assigned in the ctor body, the flag in a named local, std::optional<String> (loses the /GS buffer, 181 bytes). Stack args 5 and 6 are unused by the original.
