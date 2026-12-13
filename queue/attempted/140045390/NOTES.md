
## 2r-uct3 (claude), 2026-12-13 00:02:27

Static initializer: InitializeSRWLock on 0x141E53358, then an embedded tree head at 0x141E53360 (parent null, flag byte at +0x18 cleared, count at +0x20 cleared, left and right pointing at the head), destructor 0x1415BDFD0 registered with atexit.
Logic is right in every variant tried; the original holds the zero in ecx and the head address in rax, ours swaps them (and loads the destructor address early). Tried separate globals, one struct for the head, one struct for lock plus head, an inline init helper, a head pointer local, chained assignment, and both store orders. Register choice only.
