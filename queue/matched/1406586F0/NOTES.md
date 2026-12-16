# 1406586F0 lessons
- Factory: heap object g_141A87F18 Alloc(0x208, 4), base built by 0x140657A60, then its own vtable and two ints. A separate `return pObject;` inside the if and `return nullptr;` after gave the two epilogues; a single shared return merged them.
