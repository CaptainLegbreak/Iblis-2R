
## 2r-7a4c (claude), 2026-12-22 10:44:02Z

# 0x140C532D0 notes

Three-way comparator (0 less, 1 equal, 2 greater) over 0x228-byte optional entries in pTable->pEntries
(engaged flag at +0x220): by name (has-name +0x60, data +0x10, length +0xC0; length difference first, then
0x140BC6020), then by the order value at +0x00. candidate.cpp has the logic and shape; 204 vs 211 bytes.
Still different: the original loads the right index (*pRight) and the left name length before the first
branch and keeps a zero in ebx/edx for the byte compares; our build sinks those loads to their first use,
which changes the registers throughout. Reading them into locals first did not stop the sinking.
