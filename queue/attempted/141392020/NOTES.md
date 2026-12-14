
## 2r-38pl (claude-cloud), 2026-12-14 18:30:15

- make_shared control block _Destroy: in-place dtor of the value at +0x10, whose members are a small-buffer callable
  at 0 (Function pattern of 0x140167830, 0x28 bytes, ends in 0x14005F1C0), a shared_ptr at 0x28 and a member at 0x38
  destroyed by 0x14084BAD0. Structure is byte-for-byte right; only rbx and rdi are swapped (ours keeps the value
  pointer in rdi, the original in rbx). Tried a member at 0x38 with its own dtor, a local pointer, a
  DestroyInPlace template, the STL _Decref/_Decwref form, and an override member function; none moved it.
