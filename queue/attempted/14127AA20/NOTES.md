
## 2r-cx7a (claude), 2026-12-22 04:10:19Z

714 of 714 bytes, 10 differ, all in the entry block: the original compares already_here with r14b before it clears the temporaries' flags (esi and [rbp-60h]), ours after, with sil. The 162 other protobuf_AddDesc functions (0x1407123D0 ...) start with the same instructions. The rest is right: C++17 gives RegisterFile's argument order. Tried the test as a do/for/switch/goto, in an inline function, as an argument, the checks in inline functions, a volatile flag (3 bytes longer), eh:sc.
