
## 2r-8hy5 (claude), 2026-12-14 00:17:33

# 0x14063C640
Uninitialized move of 0x38-byte elements: 16-byte key (movups), int, then a vector-like
{alloc, first, last, end} whose three pointers are taken and nulled in the source.
Field order and stores match. The loop's induction variables differ: the original walks the
source pointer and addresses the vector part of the destination as src + (dest - src), with
dest bumped after the int store. Tried placement new (adds a null check without <new>), explicit
member copies with ++dest in the header or in the body; MSVC picks other induction variables.
