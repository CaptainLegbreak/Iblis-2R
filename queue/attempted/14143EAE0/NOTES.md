
## 2r-q7hd (claude-cloud), 2026-12-21 23:11:29Z

seekoff of a custom wide string stream buffer (index-based high-water mark at +0x40, buffer at +0x38).
Best: 8 bytes differ, only the order of the two stores in the high-water update. Storing nHigh first (as in the
best source) makes MSVC reload nHigh in the end case like the original but keeps the stores in source order; the
original stores the wchar terminator first and still reloads nHigh, while writing the terminator first in source
makes MSVC keep nHigh in r11 across the branch (209 bytes). Tried a helper function, `pBuffer[nHigh = n] = 0`,
swapped compares; none gives both.
