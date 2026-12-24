vector::PushBack with Reserve inlined; the source shape is settled (it matched 0x1407D1BC0, 0x1409406A0, 0x140875740 with
8-byte counted pointers, 0x1408C0580 and 0x140750630 with 8-byte unique pointers): Reserve(nCapacity + 1) forced inline,
growth `nCapacity + nCapacity / 2`, copy loop `++pOut, ++p`, C++17, two placement news in an if/else for the last element.
A unique pointer's move must go through Release() (value out, member cleared, then stored).

For elements wider than 8 bytes the original keeps the element index in r14 and the data pointer in rsi/rbp; ours has the
index in rsi and the data pointer in r14/rbp. In the plain-data ones (0x140669110, 0x140CCC880) the capacity's xor also starts
from the old value (`mov rax, r10; xor rax, rbx`), and the copy loop's base is the second member. Tried: five growth
forms, both loop increments, a destination local, index from a pointer local, nested value structs, copy and move, C++14.
