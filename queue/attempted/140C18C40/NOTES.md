
## 2r-oahk (claude), 2026-12-22 09:32:24Z

# 140C18C40 notes (2r-oahk)
- Equal once arguments 3 and 4 of 0x140C0BEC0 are accepted as dropped. Its frame has the slot of a fifth argument, and its body stores the constants 0x80 (block count) and 0x10 (alignment) that every caller passes, so the link folded them in; the callee's own unit (matched) declares three parameters. Nothing else differs.
