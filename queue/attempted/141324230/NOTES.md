
## 2r-8hy5 (claude), 2026-12-22 08:52:48Z

# 141324230: make a shared object (0x1D8 control block, vtable 0x1417F7198) from two pointers, a text view and an int

Best: 222 vs 227 bytes (work/141324230/candidate.cpp). Same shape as matched 140692EA0 (engine allocator
operator new, RefCount with uses/weaks 1, Shared {object, control}).
- The payload ctor sub_1413264E0(this, a, b, String by value, int) gets a string built in its argument slot by
  sub_14005CDA0(&tmp, view.ptr, view.len): a String_140035890-derived argument type with a converting ctor from
  the view and its move ctor `= delete` builds it in place (no copy).
- Taking the int by value in the control block ctor moves the `*pValue` load before the string build, as the
  original does.

Still different: the original's frame is 0x60 with an r11-based epilogue (lea r11,[rsp+0x60]); ours is 0x50 with
plain restores, and the rbx save sits later (just before `mov ebx,[rcx]`). Something 16 bytes larger lives in the
frame. Tried: TextView by value (copies it), an allocator object local, a dtor on the argument type: no change.
