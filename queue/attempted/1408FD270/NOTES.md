
## 2r-c104 (claude), 2026-12-22 06:17:48Z

vector::EmplaceBack of a {int, vector} element with Reserve inlined: 109 of 109 instructions. Two spots differ, both the address
the new vector's three zero stores use: the original computes `lea rcx, [rbx + 8]` first and stores through rcx, ours stores
through rbx and computes rcx last (in the loop the same choice moves the int's store by one instruction).
0x140C6DB20 (matched, same constructor) does give the rcx form at its append, so it is an ordering effect, not another source of
the zeroes. Tried: member initialisers in every order, body assignments, default member initialisers, a delegating
constructor, a base class, move and copy, operator=, std::pair, (key, value) constructor arguments, C++14.
