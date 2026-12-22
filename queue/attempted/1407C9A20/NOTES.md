
## 2r-m19c (claude), 2026-12-22 10:54:17Z

Finds a save file by name in the container (0x1407C9B70), or logs and appends a new one. Structure and size are right
(333 bytes), what is left is registers: the image has this in rbx, the name in rdi, the object in rsi, ours swaps this and the
name; and inside the inlined constructor the image writes the string capacity through rax (the object continues in rsi), ours keeps
the object in rax and uses rcx.
Settled: the list taken by reference before the allocation (`add rbx,360h` early); PushBack returning the slot by reference;
Reserve(nCapacity + 1); `*sz ? strlen(sz) : 0`; the last member a struct with a value-initialised 8-byte integer (own zero register).
No effect on the swap: lambdas copying either parameter (with and without alias), one-member structs, C++17, automut sets 1-8.
