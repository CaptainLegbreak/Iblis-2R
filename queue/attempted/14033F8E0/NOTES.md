
## 2r-uct3 (claude), 2026-12-20 00:43:45

# 0x14033F8E0 Arxan-protected list walk

Arxan anti-tamper code woven in after compiling: the ror/xor/rol byte scrambling through image-base tables
(+0x1717cc8, +0x1717ce8), a range check of the address of 0x14033F8D0 against g_141D68230, and the forced null
read on a mismatch, same family as 0x14033F500. The real body is only: assert(p); walk p->+0x138 list via +0x658,
calling 0x14033F8D0(node, 0) when node->+4 == 4 (so 0x14033F8D0 takes two arguments it forwards to 0x14035A410).
Should be state protected. Not a source target.
