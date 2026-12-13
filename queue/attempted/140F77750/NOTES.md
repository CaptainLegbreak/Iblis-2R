
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:07:48

Placement construction of an object whose base constructor is 0x140F77360, then members zeroed and the vtable set.

- Branch layout (null case at the end) matches with a non-standard placement `operator new(size_t, void*, Tag) noexcept`
  (the standard placement form drops the null check). best.cpp has that form.
- Remaining difference (94 vs 96 bytes): the original zeroes +0x08 and +0x0C with two dword stores and loads the
  vtable into rcx right after `xor eax,eax`, storing it last after `mov rax,rbx`. Every form tried merges +0x08/+0x0C
  into one qword store and loads the vtable late: plain assignments, NSDMI, floats, a 4-aligned {int,int} member,
  vtable assigned first or last, a real polymorphic class (compiler vptr), __forceinline ctor.
- Ideas not tried: the two ints as separate member types with user constructors, a union, or a volatile/atomic member.
