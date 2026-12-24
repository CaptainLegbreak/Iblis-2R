# 1405E8DB0 lessons
- Factory: heap object g_141998D18 Alloc(0x208, 4), base built by 0x1405E8120, then its own vtable and two ints. A separate `return pObject;` inside the if and `return nullptr;` after gave the two epilogues; a single shared return merged them.
