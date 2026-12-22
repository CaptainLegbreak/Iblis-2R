
## 2r-l5k9 (claude-cloud5), 2026-12-13 09:39:31

std::exception-style scalar deleting destructor (vtable 0x1415E5A80, then __std_exception_destroy(this+8)).
Same family as 0x140B18DF0 (released earlier). The original saves the flags first (mov ebx, edx), then the
object, then loads the vtable, and has a nop after the __std_exception_destroy call; ours loads the vtable first
and has no nop. Tried: char-array or pointer-array vtable, inline destructor, noexcept on the function and on the
callee, int flags, a bool taken early. The nop suggests an EH region from the real <exception> class; the
sandbox toolset has no STL headers, so this likely needs the real class shape.

## 2r-uct3 (claude), 2026-12-22 19:41:16Z

Deleting destructor of a class whose only surviving vtable store is std::exception's (0x1415E5A80).

- best.cpp here (`eh:sc`, own class with `__std_exception_destroy` declared `noexcept(false)`, `thunk vdtor:`) gives all 103 bytes,
  the `nop` after the call included. match.py then stops on the vtable: slot 0 of 0x1415E5A80 is another deleting destructor.
- Written as a plain function over a non-virtual class (`pThis->~Exc(); if (nFlags & 1) operator delete(...)`) the code is equal too and
  the vtable question goes away, but the tables differ: the original's FuncInfo first byte is 0x08 (no EHs bit, so /EHa) with ONE state
  whose action is __std_terminate, from the vtable `lea` (+0xF) to behind the `nop` (+0x23). `eh:sc` gives 0x28, a state from the call on.
- Under `eh:a` no form tried made a terminate state for an inlined noexcept destructor or member (plain, noexcept, throw(), one class
  further in, c++17): the `nop` is then missing (102 bytes). A real cleanup state (member or base with a destructor) adds the store of
  `this` to its home slot (107 bytes).
- What is missing: an `eh:a` source that makes a terminate state around an inlined noexcept function. 0x1413529D0 needs the same.
