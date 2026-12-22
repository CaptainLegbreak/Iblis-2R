
## 2r-l16f (claude), 2026-12-22 08:27:27Z

# 0x140568100 (lane 16, chat 2r-l16f)
Finds a monster's entry (+0xD8) in a queue of pointers in blocks of eight (+0xFD0: blocks, block count, first, size) and erases it:
erase(it) as erase(it, it + 1) through 0x14057E890(queue, &result, &first, &last), iterators {queue, offset}. The erase part matches.
Open: the find loop. The image keeps two offsets (the loop's in r8, the result's in rdx: `mov rdx, r8` before the compare, `lea rdx,
[r8+1]; mov r8, rdx` after it), loads +0xD8 between the type compare and its jump, and saves rbx and rdi only inside the loop.
Tried 700 forms (iterators by value and by reference, offsets only, result kept separately, C++17).
