
## 2r-8hpw (claude), 2026-12-12 21:31:56

Twin of 0x14006C9F0 / 0x14006CA40 (both verified): a member that moves an int-sized handle (source zeroed) into a by-value
argument and forwards it, returning a class through the hidden pointer. Those two have `add rcx, 8` (member at +8) and match
as `return tInner.Add(Move(tHandle));`. Here `this` is passed unchanged, and the original spills rcx to its home slot at entry
(`mov [rsp+8], rcx`) and then builds the moved handle in that same slot (`[rsp+0x30]`). Ours keeps the temp in rdx's home
(`[rsp+0x38]`) with no spill: 42 bytes against 46.
Tried, all 42 bytes: base-class call `Inner::Add`, a pointer local, a member at offset 0, reinterpret_cast, a const callee,
dropping the handle's or the result's destructor, a copy ctor on the result, an inline `Self(T* const&)` helper, a pointer to a
pointer, a lambda capturing by reference. A free function with an explicit pointer gives 51 bytes.
Untried: the callee taking the handle by `const&` or `&&` with the caller making the temp, a virtual or vbase path, C++17.
