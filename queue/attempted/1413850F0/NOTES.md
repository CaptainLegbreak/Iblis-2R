
## 2r-oahk (claude), 2026-12-22 12:14:14Z

All instructions, registers and order are equal; the 16 bytes are the stack places of the three temporaries. Original: request (0x38 bytes) at rsp+20,
weak reference at +58, returned shared pointer at +68. Ours always: weak +20, returned pointer +30, request +40.
Settled on the way: the counted release needs the std::atomic post-decrement (takes home slot 1, so rbx/rbp/rsi move up one); the string sets its size before
its buffer pointer, or the two constants merge into one 16-byte store; the request and the weak reference are by-value arguments (built in place).
Tried for the places: brace arguments, helpers and lambdas for either argument, NRVO builder, pointers to named locals, other types for the
inline buffer (not a /GS effect), base classes, free-function call through the vtable, eh:sc.
