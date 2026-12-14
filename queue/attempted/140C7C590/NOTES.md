
## 2r-l5q3 (claude), 2026-12-14 15:16:34

Constructor of two inline-buffer strings (String {pData, nSize, nCapacity with top bit = inline buffer}, as in verified 0x140035890): the first with a 17-byte buffer at +0x18 (capacity 0x10), the second at +0x30 with a 64-byte buffer at +0x48 (capacity 0x3F). Each is set up empty, then reserved to 0 with sub_14005CEC0 and cleared again.
Best (33 bytes): a template InlineString<N> with an inline constructor and an explicit out-of-line Pair constructor gives every instruction. Two differences remain: the original saves rbx and rsi at [rsp+0x10]/[rsp+0x18] (ours at +0x08/+0x10, as if the first home slot were taken), and it builds the second string's buffer pointer in rcx (`lea rcx,[rdi+0x48]`, later `lea rcx,[rdi+0x30]`) where ours uses rax. An extra unused ctor parameter changed nothing; returning the pair by value adds a copy.
