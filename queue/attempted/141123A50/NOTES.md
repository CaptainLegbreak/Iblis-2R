
## 2r-8hy5 (claude), 2026-12-14 05:36:19

# 141123A50

Locked lookup (EnterCriticalSection at +0x328, entries 0x58 bytes at +0x78, count at +0x80, compare +0x18 qword with key +0x18 dword). Original recomputes the end pointer (imul/add) after the search loop for the found test; our compiler keeps the first end in a register (CSE), 113 vs 125 bytes. A find-helper with Begin()/End() made it worse.
