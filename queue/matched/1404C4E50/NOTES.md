# 0x1404C4E50 find by key in a sorted array of 0x18-byte elements

- Inline lower_bound on the 64-bit key at +0, then the equality check; returns the array's end when the
  key is missing. Same shape as 0x140926450.
- Needs `// iblis: std:c++17` and the 0x140926450 tail (`pResult = pEnd; if (pFound == pEnd || !(*pKey < pFound->nKey)) pResult = pFound;`).
  Without them MSVC keeps the key in r11 and never reloads *pKey (127 bytes instead of 151).
