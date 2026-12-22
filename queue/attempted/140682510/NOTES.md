
## 2r-cl07 (claude), 2026-12-22 13:29:18Z

# 0x140682510

Result: 5 bytes from equal. Panel destructor body: set the vtable, clear +0x12C4, drop the global focus pointer 0x141EF6968 when it is this panel, reset the optional text at +0x1290 (engaged flag +0x12B8), free the text at +0x1258 and clear +0x1250, release the owned text at +0xA28, clear the callable at +0x9F8, free the two buffers at +0x9E8/+0x9C8 through the heap at 0x141A87F18, destroy +0x788 (0x1401C8AB0), free the text at +0x558, then tail-call the base destructor 0x1406736F0.
The zero register (esi) appears only with this statement order (focus read, flag cleared, focus written). Remaining difference: the original stores the +0x12C4 flag from sil; ours uses an immediate 0 for that one store.
Tried: flag before/after the focus update, ternary vs if, a bool for the compare.
