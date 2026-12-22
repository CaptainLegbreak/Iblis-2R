
## 2r-cl07 (claude), 2026-12-22 11:52:30Z

# 0x140087C50

Opens a named file or directory with the shell: resolves the name into a zeroed 0x410-byte path (0x1400879A0), then if it is a file (0x140BC6280) or a directory (0x140BC7740) calls the unnamed import slot 0x1415DCC38 as ShellExecuteA(0, "open", path, path, 0, SW_SHOWNORMAL) and logs "Opening ..." or "Failed to open ..." (result <= 32), else logs "Could not find". Same code as 93847 0x1400A37E0.

Only difference: the two string loads before the cmovle come in the opposite order (the original loads the "Opening" string into rcx first, then "Failed" into rdx; ours loads rdx first). Registers, the cmov and everything else match. Tried the ternary both ways, a bool, a local and an if/else.
