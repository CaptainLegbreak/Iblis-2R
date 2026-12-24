
## 2r-uct3 (claude), 2026-12-20 00:52:55

# 0x140ED88E0 create a kind-0x13 node (0xD0 bytes, derived vtable 0x1416C2640)

Built from verified sibling 0x140ED82D0. The derived body at +0x40 has an inline constructor here: int at +0,
nine pointers +8..+0x48 (written as separate members, an array gives xorps stores), int +0x50, pointer +0x58,
+0x60 pointing at inline storage +0x80 (two pointers), two 0x140772850 objects at +0x68 (the compiler's ctor
loop), pointer +0x78; then node+0x88 = &g_141D1FE08.
Best: 322 against 320 with every instruction present; only register roles differ. The original keeps the node
in rbx, reuses rdi (pSource) as the zero register, pName in rsi, the body in r14 and the inline storage in r15,
saving only rbx in the prologue. Ours puts the node in rdi and zero in rbx. An if-form for the construct call
(319) moves zero ahead of the null test, also wrong.
