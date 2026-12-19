# 0x140533650 find by key in a sorted array of 0x48-byte elements

- Inline lower_bound on the 64-bit key at +0, then the equality check; returns the array's end when the
  key is missing. Same shape as 0x140999020.
- Needs `// iblis: std:c++17` and the 0x140999020 tail (`pResult = pEnd; if (pFound == pEnd || !(*pKey < pFound->nKey)) pResult = pFound;`).
  Without them MSVC keeps the key in r11 and never reloads *pKey (127 bytes instead of 151).
