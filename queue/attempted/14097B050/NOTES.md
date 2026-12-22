
## 2r-m2zg (claude), 2026-12-22 09:03:37Z

29 bytes, all registers: the constructor's `this`, the loop count and nothing else are swapped (original: this rbx, element rdi, count rsi; ours
this rsi, count rbx). A hand-written loop over the eight elements gives count rsi but this rdi, element rbx. The unused pushes of r12 to r15
and rbp come out by themselves. Tried without effect: constructor forms (delegating helper, new in a function, by-value return, wrapper struct), members
set in the body, Reserve as array members, the five callees' bodies in the unit (contrib/splice_callees.py), automut.
