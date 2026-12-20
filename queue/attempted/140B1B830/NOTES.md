
## 2r-c104 (claude), 2026-12-20 13:06:26

# 0x140B1B830 (red-black tree: find the insert position for a key, returns {parent, child slot} or {existing, 0})

Member (this = tree {root, leftmost, rightmost}, hidden result in rdx, r8 = pointer to the key pointer). Nodes:
parent/left/right/colour, key pointer at +0x20. Order: Compare(a,b) = a.+0x60 (signed) then a.+0x5C (unsigned),
-1 when a is greater (so the tree is highest-first); descend left when Compare(key, node) < 0. Predecessor is
0x1400B0EC0. Paths: not-less -> {y, &y->right} if Compare(y.key, key) < 0 else {y, 0}; less -> y == leftmost or
Compare(pred.key, key) < 0 gives {y, &y->left}, else {pred, 0}. In the original the "{.., 0}" tail is shared and
Compare(y.key, key) == 0 has its own `[r9] = y` store.

The original keeps the key pointer in rbp, the key's major in esi, the node key in rdi and its major in ebx across the
loop (reused by the not-less compare), r10 = 1 / r12 = -1 constants, y in r11. candidate.cpp (h1 form) is 302 bytes
against 294 with different registers (y in rsi, result in rdi). Tried: early-return form, do-while inside if(root)
with key/node-key locals (closer loop, 329 bytes), EASTL DoGetKeyInsertionPositionUniqueKeys shape with one
compare after the loop (264 bytes), pNode stores inside each branch.
