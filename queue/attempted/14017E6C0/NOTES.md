
## 2r-l32k (claude), 2026-12-23 21:35:10Z

# 0x14017E6C0 NPCMENU_GetTradeCostText (chat 2r-l32k)

D2R shape (best.cpp): arg 5 is a bool (sell mode, replaces INV_IsSellMode), the interacting check is two calls of
0x140172100, the switch's groups are as Codex (jump table read from the image: F4/F5/109, 9A/B2/FD/101/1FF, the rest).
In the 1FF group with sell mode off ITEMS_IsNotQuestItem is a call (0x140273F30); in the other group it is inlined
(flag 0x1000, txt +0x13A, type 0x27, assert). The cost text: sprintf of the language string with the cost into a
1024 buffer, then an inlined strlcat into pText (1024). Transaction cost args are made last to first: the quest
flags global is read before the difficulty and player calls (a __forceinline helper with locals in that order).

Left: ours merges the three cost call sites into one block and hoists -1 into rsi (used for the vendor ids, strlen and
exit), so every register after the prologue differs (image: pItem rsi, pCost r12, pText r14, zero r13; r15 only in
the else arm). Each image site ends `mov [r12],eax; mov eax,0xD0x; jmp`. automut depth 2 got 1004 -> 900 only.
