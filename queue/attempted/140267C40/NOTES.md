
## 2r-m14k (claude), 2026-12-22 07:59:31Z

# 0x140267C40 (move an array of 44-byte elements into one that is set up; family of 14008ACC0, 1406D59D0, 14143BAB0)
Same size, every instruction the same; only registers differ: the original has this in rsi, the end pointer in rdi and the
copy loop's output in rax, ours has this in rdi, end in rsi, output in rcx.
Tried here (all give the same 20 instructions): nine wrappers (member at offset 0, base class, static helper with the arguments
swapped, void*/integer parameters, returning *this), __restrict on either parameter, C++14/17, inline Assign(first, last),
std::copy and std::uninitialized_copy, seven loop shapes, six groupings of the element's members.
In the original the loop's end pointer outranks `this` (and, in 0x14111A8F0, the new element's pointer) in register
choice: what a profile that makes the loop hot would do. Inferred, not proved; a source shape is unlikely to change it.
