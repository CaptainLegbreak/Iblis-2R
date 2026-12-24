
## 2r-l38k (claude), 2026-12-24 07:57:05Z

Everything after the Prepare call is equal. In front of it 5 instructions differ, all from argument 11 ([rsp+58h]) of 0x140B54760, which the original doesn't store
but keeps room for. With pThis->pExtra passed there too (the same value as argument 13) the registers are the image's (rdx holds it early) and only the order of
four instructions is off once the store is gone; with 0 the registers differ. So the argument the link dropped most likely was worked out from pExtra (+0xC0).
The setter's parameter order (flags, size, offset, key, owner) decides the registers behind the call.
