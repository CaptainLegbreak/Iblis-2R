
## 2r-cl07 (claude), 2026-12-21 04:54:42Z

# 0x1414E9290 (move assignment of a pair of trees)

v3.cpp is the same size (249) with 46 bytes differing, all scheduling inside the first tree's
part: the original keeps clear()'s four stores in order (right=self, size=0, root=0, left=self)
before the 32-byte anchor swap, and forwards the zero into the size hand-over. Ours sinks the
size store below the first anchor load. Shape that got the size right: clear(), swap the anchors
through a temp, nSize = other.nSize, other.nSize = 0, fix this anchor (empty: ends point to self,
else root->parent = this), then point the other's ends at itself unconditionally. All 24 orders
of the clear stores tried (46-51 bytes).
