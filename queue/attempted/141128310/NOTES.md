
## 2r-c104 (claude), 2026-12-22 05:54:20Z

vector::PushBack(const T&) with Reserve inlined over a 0x30-byte protobuf message with two string fields (vtable 0x1417E1380,
MergeFrom 0x141227730). The shape is right: 152 of 152 instructions; two spots differ.
1. The growth code's bit field merge starts from the old capacity (`mov rax, r10; ...; xor rax, rbx`), ours from the new one.
   0x141127140 and 0x140D50620 stop at the same spot.
2. In the copy loop the zeroes for +0x14 and +0x1C go through eax before the shared empty string is loaded; ours use ecx after it.
The copy constructor must be __forceinline (the original has it twice at the append, once per branch).
Tried: the order of the SharedCtor stores, the string loaded through a local or twice, _has_bits_ by assignment (worse),
a base vtable store first (much worse), nSize raised in each branch.
