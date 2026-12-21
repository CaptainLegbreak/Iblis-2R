
## 2r-8hy5 (claude), 2026-12-21 04:28:21Z

# 140D26A10 — call a functor on every value of an ordered map (tree at this+0x48), then destroy the functor

The functor arrives by value in a small-buffer holder whose word 0 is either an inline object or a tagged
(bit 0) heap pointer; each visit calls slot 1 with &node->value (+0x28), the end calls slot 0 with 0 and then
14005F1C0 on the holder. The tree walk is the MSVC map iterator (right then leftmost via +8; else climb while
we are the right child). Not attempted in depth: needs the holder type from the tree.
