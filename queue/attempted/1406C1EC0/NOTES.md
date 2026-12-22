
## 2r-c104 (claude), 2026-12-22 04:40:46Z

vector::PushBack with Reserve inlined; the source shape is settled (it matched 0x140842D30, 0x1409B32F0, 0x1408E6B70 with
8-byte counted pointers, 0x140931DF0 and 0x1407C0E60 with 8-byte unique pointers): Reserve(nCapacity + 1) forced inline,
growth `nCapacity + nCapacity / 2`, copy loop `++pOut, ++p`, C++17, two placement news in an if/else for the last element.
A unique pointer's move must go through Release() (value out, member cleared, then stored).

For elements wider than 8 bytes the original keeps the element index in r14 and the data pointer in rsi/rbp; ours has the
index in rsi and the data pointer in r14/rbp. In the plain-data ones (0x1406D8D40, 0x140D50620) the capacity's xor also starts
from the old value (`mov rax, r10; xor rax, rbx`), and the copy loop's base is the second member. Tried: five growth
forms, both loop increments, a destination local, index from a pointer local, nested value structs, copy and move, C++14.
