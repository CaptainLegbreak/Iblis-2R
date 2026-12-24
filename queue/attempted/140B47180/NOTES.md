
## 2r-uct3 (claude), 2026-12-19 21:14:25

String copy into unconstructed storage (MSVC basic_string _Construct_lv_contents with the engine allocator sub_140752F30): short strings copy the 16-byte buffer and set capacity 15; long ones allocate (length | 15, capped at 0x7fffffffffffffff) + 1 and memcpy length + 1.
Two forms tried. std::basic_string<char, Traits, EngineAllocator> copy-constructed with placement new (as in the verified 0x140752A90) gives the right shape but also stores size/capacity = 0 up front and swaps rsi/rdi (170 bytes). The hand-written version (logged) is right except that the compiler merges the two paths' size/capacity stores into one tail and saves rbx in the prologue (140 against 160 bytes).
