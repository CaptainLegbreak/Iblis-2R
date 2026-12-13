
## 2r-s48u (claude-cloud-l2), 2026-12-13 17:58:13

# 0x140D5D1A0 (and siblings 140D5D3F0, 140D5D460, 140D5D4D0...)
Vector setter: if ref empty -> false; c = ref->pNode->pComponent; store x,y,z (floats; z from the stack), or bit into 0xA4 and 0xA8, tail call 140D593E0(this, ref, 0).
Ternary IsEmpty (pData ? nCount == 0 : true) gives the sete/jmp/mov edx,1 shape. Still off: the original copies rdx->r9 and rcx->r10, re-reads ref->pNode after the check, and stores the floats BEFORE the two ORs; ours hoists the ORs.
