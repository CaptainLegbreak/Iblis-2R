
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:39:41

std::exception-style scalar deleting destructor (vtable 0x1415E5A80, then __std_exception_destroy(this+8)).
Same family as 0x140B18DF0 (released earlier). The original saves the flags first (mov ebx, edx), then the
object, then loads the vtable, and has a nop after the __std_exception_destroy call; ours loads the vtable first
and has no nop. Tried: char-array or pointer-array vtable, inline destructor, noexcept on the function and on the
callee, int flags, a bool taken early. The nop suggests an EH region from the real <exception> class; the
sandbox toolset has no STL headers, so this likely needs the real class shape.
