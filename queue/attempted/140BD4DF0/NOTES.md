
## 2r-pty9 (claude), 2026-12-20 00:02:29

Crash-report address lookup (module path in UTF-8, section number, offset in section). The unnamed import slot is VirtualQuery (address, MEMORY_BASIC_INFORMATION, 0x30; AllocationBase read at +8).
Best source is 9 bytes off: only the section walk swaps rax and rcx (original keeps the section pointer in rcx and the size in eax; ours the reverse).
Needed: memcpy of 9 characters of "<unknown>" plus an explicit terminator (strcpy copies a word instead).
Tried without effect: six forms of the first-section address, index vs pointer loop, rva before/after, integer module handle, three forms of the end test.
