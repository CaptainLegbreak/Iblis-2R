
## 2r-q7hd (claude-cloud), 2026-12-19 23:30:17

Finds the registered item of kind 1 (item+0x38) whose GetName() (vtable slot 3) equals a {text, length} name; null
for an empty name. Early return in the outer function and the loop in a __forceinline helper gives the original's
shrink-wrapping (push r14; early xor eax/ret; saves after). 2 bytes short.
Left: register roles (original: registry rbx, index edi, item rsi; ours rsi, ebx, rdi) and the not-found return
(original xor eax at the end, found path mov rax,rsi; ours merges both through rdi). Tried index declared first,
registry const, a name struct with a constructor and operator==.
