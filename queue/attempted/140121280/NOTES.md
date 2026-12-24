
## 2r-5d28 (claude), 2026-12-19 22:52:21

Builds a 0x24-byte packet (type 0x26) on the stack from the arguments and calls 0x140120D50 with it. best.cpp has a sketch of the field layout.

Not matchable: the body itself carries Arxan junk. After the call to 0x140120D50 the original has about 80 bytes of opaque-predicate junk (stc, shl bh,0, jumps into other functions, a call to 0x14015DFC4) before the cookie check, and 0x140120D50 is itself marked protected. The junk bytes cannot come from C, so this should go on the skip list as Arxan-protected rather than back to the pool.
