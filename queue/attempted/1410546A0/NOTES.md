
## 2r-pty9 (claude), 2026-12-20 01:29:28

Loader manager open: given a path handle (pointer to a string object: +0x10 length with bit 31 = heap, low 30 bits length; +0x20 inline buffer or heap pointer), returns an empty resource when the string is null or empty; otherwise finds the extension (scan back from the end; stop at '/' or '\\'), walks the loader list (+0x18 array of secondary-base pointers, +0x20 count, adjusted by -8 with a null check), and for the first loader with kind (+0x40) == 1 whose slot-1 CanLoad(&extension) returns 1, returns slot-2 Load(result, arg3, path, true, arg5, arg6).
candidate.cpp (v2) has the logic; 337 vs 336. The original re-reads the +0x10 length word for each of the three accessor uses (two c_str-style reads and the length), we keep it in a register; the extension loop also tracks i and i-1 differently. Bitfield header (signed and unsigned) did not stop the reuse.
