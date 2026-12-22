
## 2r-cl07 (claude), 2026-12-22 11:33:03Z

# 0x140D099C0

Chat panel load: stores the "GlobalChatListContainer" and "QuickChatListContainer" children (0x140667550, kept only when their class derives from the list container class of 0x140658580, as in 0x140D0AD30) at +0x168/+0x170, the "MessageBackground" child (0x140667600) at +0x178, then tail-calls 0x140D09C60 when the UI is not enabled (same test as 0x140D09BD0).

Bytes are EQUAL. The only blocker is the known tree name clash (docs/CONSISTENCY.md, Name clashes): the tree calls both 0x140667550 and 0x140667600 UI_FindDescendantByName, and this function calls both, so one unit cannot declare both under that name (match.py maps the marker by name and sends both calls to one address). This source declares 0x140667600 as sub_0000000140667600 with an iblis: differs line; it can be submitted as is once the clash is settled (rename one of the two in the tree).
