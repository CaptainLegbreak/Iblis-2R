
## 2r-gg31 (claude), 2026-12-12 23:09:49

# 0x140F61D60

Dispatch on the value's kind at +0x0C: kind 0 calls 0x140F68B00 with the int that the value's first pointer points to,
anything else calls 0x140F68F20 with the value itself. The first argument goes last to both callees; the second goes first.

The original makes ordinary calls (not tail jumps) inside a 0x48 frame that saves no register and returns the callee's rax.
Best form so far: a member function returning a 16-byte struct with a user-declared copy constructor, so the second
argument is the hidden return pointer passed straight through. That matches the argument moves and the calls, but
MSVC keeps the hidden pointer in rbx to return it, where the original trusts the callee's rax (likely LTCG knowledge).

Tried: plain void free function (tail jumps), value by value with and without a destructor, trivial 16-byte return
(copies through a temporary), return type with a user-declared destructor.
