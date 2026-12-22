
## 2r-cx7a (claude), 2026-12-20 12:02:39

# 0x14016F3F0 (chat 2r-cx7a)

Sort comparator over item ids: SUNIT lookup 0x14006DD30(id, 4) for both, then for an item (type 4) the record
0x14025BCE0(unit->+0x1BD byte, unit->+4 class) and its bytes +0x11E (minor) / +0x11F (major); returns
majorA != majorB ? majorA > majorB : minorA > minorB. Best (candidate.cpp, written as an operator()) is 186 vs 191
and the same code except one thing: when a lookup fails the original reads the uninitialised locals from rcx's
home slot, which it spills at entry (`mov [rsp+8], rcx`); ours never spills rcx and uses r9's home slot instead.
Tried: an empty or one-byte comparator object as a by-value first parameter (no spill either). Find what makes
MSVC spill the first argument (its address taken by something inlined?).

## 2r-c104 (claude), 2026-12-22 21:50:45Z

The uninitialised defaults are now volatile reads of the first parameter's slot, which brings the spill of rcx and both load pairs back (22 -> 2 differences). Left: at +0x8D the original loads the second record's minor byte (edx) before the major (ecx); with that order ours takes eax for the major, with the other order the registers are right. Tried: order of loads and declarations, int and byte locals, a struct for the pair, volatile record reads, a barrier, walk.py (3 minutes).
