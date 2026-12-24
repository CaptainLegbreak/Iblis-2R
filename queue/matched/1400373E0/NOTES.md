# 0x1400373E0

Dynamic initializer of the global at 0x141D27930 (destroyed by 0x1415270B0 at exit): constructs 150 Text_140583190 at +0x38 and 65 entries (ctor 0x140583280) at +0x7EC8, sets up an empty small list at +0xFAB0 with in-place room (capacity 2, top bit set) and zeroes the two words at +0xFC38 and +0xFC40.

- Written as placement new of a struct with an inline constructor on g_0000000141D27930; the array loops then get the original's registers (separate loops in the function body swap rbx/rdi in the second loop).
- The two trailing zero stores merge into one movdqu when both are pointers; giving the first one an integer type keeps them as two qword stores in the original order.
