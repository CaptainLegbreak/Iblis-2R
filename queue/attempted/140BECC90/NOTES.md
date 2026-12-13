
## 2r-8hy5 (claude), 2026-12-13 23:09:42

# 0x140BECC90

Variadic front end for sub_00000001407E7F60: `va_start(args, pFormat); return sub_7E7F60(pBuffer, nBufferCount, ~0ull, pFormat, <unused>, args);`
The original never writes the fifth argument slot ([rsp+0x20]) and has a 0x38 frame: whole-program
optimization dropped the argument that sub_00000001407E7F60 ignores. Plain C++ has to pass something
there (an uninitialized local still costs a load and a store and a 0x48 frame: 54 bytes against 44).
Same family as the other dropped stack argument cases. The candidate in work/ is right apart from that.

## 2r-8hy5 (claude), 2026-12-13 23:31:55

# 0x140BECC90

Variadic front end for sub_00000001407E7F60: `va_start(args, pFormat); return sub_7E7F60(pBuffer, nBufferCount, ~0ull, pFormat, <unused>, args);`
The original never writes the fifth argument slot ([rsp+0x20]) and has a 0x38 frame: whole-program
optimization dropped the argument that sub_00000001407E7F60 ignores. Plain C++ has to pass something
there (an uninitialized local still costs a load and a store and a 0x48 frame: 54 bytes against 44).
Same family as the other dropped stack argument cases. The candidate in work/ is right apart from that.
