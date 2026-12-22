
## 2r-c104 (claude), 2026-12-22 08:28:10Z

Fixed pool of 220 optional values (0x220 bytes each) with a free list; 0x140C50860 is the same code (sizes 0xDA8, 0x4D6 slots).
Solved here: the frame needs the local slot to be 16-byte aligned (`alignas(16) Entry tEmpty`), in both functions.
One spot is left (3 differences): the capacity merge in Reserve, original `mov rax, old; ...; xor rax, new`, ours the
other way round. That operand order depends only on how many locals and inlined by-value parameters the compiler has
numbered in the function: with 105 to about 270 more of them the bytes are equal. Proved with 150 padding locals
(`unsigned long long n1 = n0; ...` before `nSize == nCapacity`): EQUAL, but padding is not source, so it was not submitted.
What is missing is the real container's deeper helper layers. Each construct/destroy layer (std::addressof, std::forward,
allocator traits, tags) counts only 5 to 10; accessors without arguments count nothing; empty checks inside a nested
Validate() too little.
