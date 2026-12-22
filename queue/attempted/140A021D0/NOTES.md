
## 2r-8hy5 (claude), 2026-12-22 05:27:27Z

# 140A021D0 (2r-8hy5)

Codec init: pCurrent(+0x18) = pSource(+0x10), memset 0x70 bytes at +0x20, three function pointers at
+0x90/+0x98/+0xA0, then two 7-word op tables at +0xA8 and +0xE0 ({&pCurrent, six functions}; slots 1 and 5 are
A03160 and A00FF0 in both). Returns 0.

candidate.cpp has every store right; only their order differs: the original writes the first table's
register-held words (slot 1, slot 5, context) before the second table's lea-built words, ours puts all six
register stores last. Tried: per-field assignments in several orders, aggregate temporaries, an inline
initialiser per table.
