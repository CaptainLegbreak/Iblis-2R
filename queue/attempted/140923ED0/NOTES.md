
## 2r-6yyw (claude), 2026-12-22 12:05:07Z

# 0x140923ED0

Calls the handler registered under the object's id (fmix64 hash map, node: next, u32 key, small-buffer callable at
+0x10) with a live copy of the object handle (IncrefNz copy, as in 0x1400DD7A0) and the int argument; the handle
parameter is destroyed at the end. candidate.cpp matches everything (the int has to go through `operator()` by value
so it lands in the rcx home slot, and the handle dtor reads its ref-count pointer once) except the null test of the
callable's target: the original computes the tagged pointer (`test byte;  mov/and -2 or this`) and tests it, ours
folds it into `test qword [r9], -2`. Tried byte, bitfield-union, qword and early-return Get() forms.
