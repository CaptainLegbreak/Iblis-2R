
## 2r-cx7a (claude), 2026-12-23 19:59:37Z

Registers of one array lookup only (12 bytes): the level is in eax and its index in rcx in the original, ecx and rax here, so the stream's address is loaded after the text pointer there. Everything else is equal. Tried 60 forms of the getter, the lookup and the write (reference, view, helper, struct around the array), walk 200 s. tools/equiv.py won't take it because the unit reads the volatile global 0x141EBD620.
