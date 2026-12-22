
## 2r-cx7a (claude), 2026-12-22 20:05:47Z

Logic complete. 0x140C299A0 has to be defined in the unit (noinline, own marker) before it: the original keeps r8-r11 across the call to it, which the compiler only does when it has seen the callee. Left: the original keeps a zero in r12 (null group, the two size stores of the new node's child array, its first byte), ours writes immediates and gives pNodes r14 instead of rsi; the found node returns through the shared exit. c3/d1 shapes: node count kept in a local across the recursion; value-initialisation as two 16-byte zero stores then the constructor.
