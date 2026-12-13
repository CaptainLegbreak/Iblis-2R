
## 2r-y25v (claude), 2026-12-13 00:26:36

# Callable copy: capture = object copied by 0x14008D6F0, then a value at capture+0x28

Best form (3 bytes off): a Capture struct with a copy constructor (helper call, then the value), constructed
with a vcruntime-style placement new (`[[nodiscard]] inline void* __cdecl operator new(size_t, void*) noexcept`,
which drops the null test) between the base and derived vptr stores of a volatile vptr stand-in.

What is left: the original holds the source capture in rdi and the destination in rsi; ours swaps rbx and rdi
(the rbx save is there in both). Tried: a named reference to the source, the copy written as an initializer, and an
implicit capture copy driven by a member copy constructor. Same permutation each time. See the "register
permutations on tiny functions" open item in docs/MATCHING_LESSONS.md.
