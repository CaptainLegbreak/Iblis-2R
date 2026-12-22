
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:37:43Z

# 0x140817BB0: read a bool ("false", "true", or 0/1 followed by ')') from n characters
Logic and order are complete (candidate.cpp, 300 bytes against 318). strncmp is libucrt 0x14157A8FC; the SSE strlen inline and the number parser 0x1407F4750 are as in the verified 0x1407FE870; the error goes through 0x140806260.
Remaining difference: the image keeps the three `*pValue = true` stores ("true" literal, the parsed 1, the error path) in their own blocks (the parsed one as `mov [rdi], cl`), while our compiler sinks them into one shared store in the return block. That also shifts the strlen loop's alignment padding (2 nops against 1). Tried: separate 0 and 1 branches, `nValue != 0` stores, a combined 0-or-1 branch (worse).
