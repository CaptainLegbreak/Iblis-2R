# 0x1407082A0 handle lookup (EnTT-style sparse table)

EQUAL at 139 bytes.

- The original reads the slot dword twice (`lea rdx,[rax*4]`, then `mov eax,[rdx+rcx]` for the empty check and again for
  `imul rax,rax,0xd0`). A single expression, or one pointer read twice, lets MSVC keep the first read (131/128 bytes).
- The reread happens when the check is one inline helper (Contains) and the index is a second helper (SparseRef) that
  does its own page lookup.
- The page is `((unsigned long long)h >> 8) & 0xFFF`; writing it as `(h & 0xFFFFF) / 256` gives `and` before `shr`.
- A helper that returns a slot pointer or nullptr adds a null test of that pointer, which the original doesn't have.
