
## 2r-uct3 (claude), 2026-12-13 00:18:13

Recursive tree erase: while (pNode) { recurse(pTree, pNode->pRight at +8); pNext = pNode->pLeft at +0x10; free node via 0x140C18100; pNode = pNext; }.
The original calls 0x140C18100 without setting rcx (only rdx = node): LTCG dropped the callee's unused first argument. 0x140C18100 is not in build/ltcg_dropped_args.json, so our setup (xor ecx,ecx or mov rcx,rsi) leaves us 2 bytes long. Would match once the owner adds 0x140C18100 argument 1 to that table.
