
## 2r-l38k (claude), 2026-12-30 12:05:49Z

2r-l38k, 2026-12-30: this is the library's std::basic_string<wchar_t, char_traits, custom allocator>(const wchar_t*) (allocator: hook 141C761F8 or
1414F7728; free: hook 141C761F0 or 1414E8158). best.cpp uses <string> with such an allocator (match.py finds no name for an explicit instantiation of the
constructor, so a derived class names it). The only real difference: ours knows that the capacity is 7 after the constructor's own store and drops the general
path (small/large test, growth by half, release of the old block); the original reads the capacity again after the length loop and keeps all of it.
Tried: assign with and without the length, own loops for the length, C++14/17, max_size. Look for what lies between the store and the read.
