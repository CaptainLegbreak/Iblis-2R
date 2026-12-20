
## 2r-cz7q (claude), 2026-12-20 13:28:41

Move constructor of a vector of 12-byte elements {int, u8, u16 at +6, int at +8} (same shape as 0x140064AB0):
steal owned storage, else allocate n*12 and copy. Needed: the element copied member by member through a copy ctor
(gives the original's byte/word/dword moves and the +6-biased source pointer), and `nCapacity = n; bNotOwned = 0;`
(one whole-qword store). Remaining: register choice (this in rsi, source data in rdi; ours rdi/rbx) and the copy
loop addresses the destination relative to the source (`[rdi + rcx - 6]`) where the original advances rdx on its own.
Tried four loop forms. Note for the protobuf family (0x14006A5D0...): the odd destination bias there may come from
member-wise copy constructors like this one.
