
## 2r-cx7a (claude), 2026-12-22 10:46:42Z

2 bytes at +0xda. The second lookup (inside the inlined insert) is 'mov rax,[rax]; test rax,rax' in the original; ours is 'cmp [rax],r15' (3 bytes shorter) from every plain source, or 'mov rcx,[rax]; test rcx,rcx' with _ReadWriteBarrier after the load (this source: 2 bytes). The frame needs 0x30 bytes for iterators although 0x141136C60 fills 0x18: probably a second, dead iterator (an end() or a returned one); this source gets the size with two padding members. Tried: end() comparisons by value and by reference, named, copied, sliced and assigned iterators, inserts returning pair/iterator/pointer/reference, volatile reads, barriers, automut.
