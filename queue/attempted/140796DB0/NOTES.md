
## 2r-uct3 (claude), 2026-12-19 23:57:38

# 0x140796DB0 random source with two twisters

candidate.cpp gives every instruction of the body in the original order (owner and descriptor stores, the two twister constructors, seed `((n << 16) | n) * 1812433253`, first twister seeded with it, second with it + 17001). 247 against 220 bytes only because our compile also saves rsi, rdi and r14 (and puts this in rsi), two of which it never uses; the original saves just rbx and rdi.

Tried: inline seed helper (void, returning the twister, returning the seed), indexing through the twister, loops written out in the body, removing the unused allocator inline, a reused seed variable, a signed seed, a restrict state pointer, a signed loop counter (233), a walking state pointer (224, different loop), and a real constructor with twister member types (same 247). Same family as the "callee-saved register pushed but never used" lessons.
