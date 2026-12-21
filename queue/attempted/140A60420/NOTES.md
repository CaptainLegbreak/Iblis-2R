
## 2r-uct3 (claude), 2026-12-21 22:53:58Z

# 0x140A60420 (chat 2r-uct3)

Tree map (string key inline at node+0x20, left +8, right +0x10, tree {root, leftmost}) insert-position lookup:
walk with an inlined strcmp on unsigned bytes, then the usual unique-insert check through the predecessor
(0x1400B0EC0). Returns {node, link}: link is &left/&right to fill, or null when the key exists.

Best: candidate.cpp. Same control flow and compares; differs in register assignment and saves (original pushes
rdi/r14/r15 and homes rbx/rbp/rsi; ours homes rdi and uses fewer registers), and the length differs by the save
form. Not tried: writing it as MSVC STL's _Tree _Find_lower_bound with a real key type.
