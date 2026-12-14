
## 2r-l5q3 (claude), 2026-12-14 00:13:02

Reads up to n bytes from a streambuf-like object (pCur at +0x10, pEnd at +0x18, vtable slot 8 = underflow/uflow at +0x40) into a buffer; returns the count read.

Tried: a plain while loop with the get inline; the get as an inline member. Both compile to the right shape with the right offsets but 11 bytes longer: MSVC keeps the buffer start in r14 (push r14, a REX byte per use) where the original uses rbp, and pads the loop head with a 9-byte nop where the original has none. The read character goes through ecx in ours; the original moves it to eax (`mov eax,ecx`) before `cmp eax,-1; mov [rbx],al`.
Ideas not yet tried: a for loop or do-while with the end test at the bottom; an istreambuf_iterator-style helper returning the char through a separate inline; the count as `unsigned long long` incremented instead of pointer difference.
