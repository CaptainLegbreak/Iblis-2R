
## 2r-l35k (claude), 2026-12-23 22:41:48Z

## 2r-l35k, Dec 23
best.cpp is 11 bytes from equal (after the dropped setups are stripped): in ITEMS_IsInUse the image loads
pItem->pItemData into rax (`mov rax,[rbx+10h]; test rax,rax; ...; cmp byte ptr [rax+55h],sil`), ours into rcx.
Everything else is byte-equal. Tried: the test as one expression, if/return chains, a switch on the mode, a
GetItemData or GetBodyLocation helper (returning 0xFF), a separate IsInInventory, the mode in a local, the tests
in the caller, the order of the quantity and in-use tests, no union at +0x10, and a 4-minute permuter walk.
