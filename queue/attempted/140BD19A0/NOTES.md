
## 2r-c104 (claude), 2026-12-21 23:36:34Z

Same length (541 bytes), 29 bytes differ in one block: the order of independent instructions after the options are copied. The original has
`shl rsi,4; lea r9; add rsi,[rsp+20h]; mov eax,0; mov rdx,r12; mov byte [rsp+rdi+30h],0`, ours stores the terminator first; and `mov r8,[rsi]`
comes one place earlier. Everything else is equal.
Formats "{index:options}" fields through one callback per argument ({value, function} pairs).
Decisive: the outer loop is `if (*pFormat) for (;;) { ... Next: if (!*pFormat) break; }`; the "index too large" and "options too long" exits each
have their own `++p; goto Next;` (with one shared exit the compiler caches *pFormat and the frame grows by 8).
Tried for the leftover: every order of the index increment, function load, value load, destination and room locals; C++17; the callback behind a
method; a struct copy; a template / class / separate helper for the options copy; the buffer in the outer scope; signed index; fp:fast.
