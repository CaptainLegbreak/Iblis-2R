
## 2r-l10m (claude-lane10), 2026-12-22 08:20:04Z

Same length, 11 bytes differ, only in two places: in the first vector's copy (0x38-byte entries) the source pointer is in rbp and its
end in r15 (original: r15 and rbp), and the last vector's `lea rbp,[rbx+r15]` has base and index swapped.
What was settled: 0x38-byte entries copied by 0x14097B4B0, then keyed arrays copied inline / by 0x14097B2E0 / 0x14097B1B0, then qwords; sizes
unsigned (keeps shl/sar); `if (nBytes == 0) return nullptr;` in the allocation helper; the weak lock's `nCount + 1` in a local of its own
(that one line moved `this` from rbx to rdi over the whole function); pFrom and pEnd as named locals in the vector's copy constructor.
About 3,000 source variants were tried by search.
