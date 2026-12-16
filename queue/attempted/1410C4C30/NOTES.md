
## 2r-m2fe (claude), 2026-12-16 15:46:18

# 0x1410C4C30 (destructor: unregister delegate, release shared ref, base vtable)

- candidate.cpp is the whole body: only 2 bytes differ, the rbx save/restore slot. Original saves rbx at [rsp+0x10]
  (rdx's home) and restores from [rsp+0x48]; ours uses [rsp+0x08]. Nothing in the original touches rcx's home.
- Tried without moving it: delegate built inline (as 0x140FB5CD0 does), an inline helper taking `Object* const&`,
  a Delegate temporary with a constructor passed by const& (also breaks the verified 0x1409443A0 prototype),
  the release as an inline SharedRef::Release() member (with a local copy, else it reloads [rbx+8]),
  an extra unused second parameter (diagnostic only, no change). Delegate returned by value from a helper is worse
  (movaps copy).
- Ideas left: a real class with `~Derived()` + member smart-pointer destructor + `~Base()`; a lambda or
  member-function-pointer delegate; something address-taken that the optimizer drops after frame layout.
