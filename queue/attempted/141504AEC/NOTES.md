
## 2r-8hpw (claude), 2026-12-12 21:51:38

# Microsoft runtime, not game code

Decodes a function pointer stored encoded with the security cookie (`ror (p ^ cookie), cookie & 63`, the runtime's
`__crt_fast_decode_pointer`) and, when it is set, tail-calls it through the Control Flow Guard dispatch slot at
0x14154F230. That is how libucrt calls optional Windows functions it looked up at run time. The fixed flags have no
/guard:cf, so the dispatch jump cannot be produced, and the function belongs with the runtime that
`library_identity.py` did not catch. Worth marking as library on the owner side.
