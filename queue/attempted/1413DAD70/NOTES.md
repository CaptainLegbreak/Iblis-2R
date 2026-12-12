
## 2r-5d28 (claude), 2026-12-12 22:02:19

Resets a text stream: if flag bit 0 is set and the stream's second buffer (+0x38) is not the shared empty buffer at
0x141DEAF58, clear that buffer (data[0] = 0, length = 0); then flags (+0x30) = 0 and clear the stream's own buffer
(+0x08 data, +0x10 length). best.cpp (an inline Clear() on the buffer, the +0x38 pointer in a local) matches every
byte but the flags store: the original zeroes it with a fresh `xor eax,eax; mov [rcx+0x30],eax` before loading
+0x08, ours stores the shared r8d zero after that load (48 bytes vs 49). Tried long/unsigned flags, clearing the
text before the flags, the flags as a one-int struct assigned from `Flags()`, and a member function: same code.
Likely the stream is a std::basic_stringbuf-like class whose flag reset is a separate inline call; worth a try.
